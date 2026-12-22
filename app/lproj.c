/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Charles Vestal */
/* The card build's projects (2026-12-07): the open project in the flash's pool, the others on the card, so a project
 * can take its whole slot (six stream objects) while the pool stays small. On the card, CS_DIR/PROJ/SnKk is slot n's
 * object k: the payload's CRC-32 (zlib's), then the payload; an object the project does not have has no file.
 *
 * Opening another project moves the one in the flash out (its files written and read back, then its copies erased,
 * the settings last) and the new one in (its stream objects first, the settings last: a slot is in the flash when its
 * settings are). Saving into another slot moves the open one out first. With the card out, a project only on the card
 * is out of reach (project_away): not opened, not saved over; one saved meanwhile stays in the flash until the card is
 * back (lproj_mount). A restore stages the projects as SnKk.NEW (app_backup_put) and makes them current in
 * app_backup_restored; a restore refused or cut off leaves them, dropped at the next mount (a committed restore leaves
 * no project in the flash: then they are made current). A backup with the card out leaves the projects on it out (each
 * one whole), and a restore of it leaves those as they are. Included by project.c (its io_buf, its object caches). */
#if LOOM_CARD
#define LP_DIR CS_DIR "/PROJ"
#define LP_NAME (sizeof LP_DIR + 10u)
static uint8_t lp_card;                               /* the card in and read (lproj_mount) */

static void lp_name(char *p, int slot, int k, int stg)    /* LP_DIR/S1K0, or LP_DIR/S1K0.NEW (staged) */
{
    static const char d[] = LP_DIR "/S";
    uint32_t i = 0;
    for (; d[i]; i++)
        p[i] = d[i];
    p[i++] = (char)('1' + slot);
    p[i++] = 'K';
    p[i++] = (char)('0' + k);
    if (stg) {
        p[i++] = '.', p[i++] = 'N', p[i++] = 'E', p[i++] = 'W';
    }
    p[i] = 0;
}
static int lp_in_flash(int slot)                      /* the slot's settings in the flash (its other objects with them) */
{
    uint8_t h[8];
    return plat_store_head(OBJ_PROJ(slot, 0), h, sizeof h) == (int)sizeof h && project_header(h);
}
/* object k of the slot's files: up to max bytes of its payload (all of it checked against its CRC), its length; -1 none */
static int lp_file_load(int slot, int k, void *dst, uint32_t max, int stg)
{
    char p[LP_NAME];
    FIL f;
    uint8_t c[4];
    UINT got;
    int n = -1;
    if (!lp_card)
        return -1;
    lp_name(p, slot, k, stg);
    if (f_open(&f, p, FA_READ) != FR_OK)
        return -1;
    const uint32_t len = (uint32_t)f_size(&f);
    if (len >= 4u && len - 4u <= PLAT_STORE_MAX && f_read(&f, c, 4, &got) == FR_OK && got == 4u) {
        const uint32_t all = len - 4u, m = all < max ? all : max;
        if (f_read(&f, dst, m, &got) == FR_OK && got == m && (m < all || crc32_of(dst, m) == get32(c)))
            n = (int)m;
    }
    f_close(&f);
    return n;
}
/* object k into its file (len 0: no file; staged: a 4-byte file, "none") */
static int lp_file_save(int slot, int k, const uint8_t *src, uint32_t len, int stg)
{
    char p[LP_NAME];
    FIL f;
    uint8_t c[4];
    UINT put;
    int rc = -1;
    lp_name(p, slot, k, stg);
    if (!len && !stg) {
        const FRESULT r = f_unlink(p);
        return r == FR_OK || r == FR_NO_FILE ? 0 : -1;
    }
    if (f_open(&f, p, FA_WRITE | FA_CREATE_ALWAYS) != FR_OK)
        return -1;
    put32(c, crc32_of(src, len));
    if (f_write(&f, c, 4, &put) == FR_OK && put == 4u && (!len || (f_write(&f, src, len, &put) == FR_OK && put == len)))
        rc = 0;
    if (f_close(&f) != FR_OK)
        rc = -1;
    return rc;
}
static void lp_forget(int slot)                       /* what project.c knew of the slot's flash copies: stale */
{
    for (int k = 0; k < PROJ_NOBJ; k++)
        stored_known[OBJ_PROJ(slot, k)] = 0;
    slot_known = 0;
}
/* Only these files cross the boundary. All other card state is generated locally.
 * Read back every byte after close, even for long sample/instrument tables. */
#define LP_OLD "/FM1/FM-1_16"
#define LP_DONE CS_DIR "/IMPORT.OK"
static uint8_t lp_notice;
static int lp_transfer(const char *src, const char *dst)
{
    FIL a, b;
    FRESULT r = f_open(&a, src, FA_READ);
    if (r != FR_OK)
        return r != FR_NO_FILE && r != FR_NO_PATH;
    int bad = 0;
    for (int verify = 0; !bad && verify <= 1; verify++) {
        if (f_lseek(&a, 0) || f_open(&b, dst, verify ? FA_READ : FA_WRITE | FA_CREATE_ALWAYS)) {
            bad = 1;
            break;
        }
        const UINT block = PLAT_STORE_MAX / 2;
        if (verify && f_size(&a) != f_size(&b))
            bad = 1;
        while (!bad && !f_eof(&a)) {
            UINT n, k;
            bad = f_read(&a, io_buf, block, &n) || !n ||
                (verify ? f_read(&b, io_buf + block, n, &k) : f_write(&b, io_buf, n, &k)) ||
                n != k || (verify && memcmp(io_buf, io_buf + block, n));
        }
        bad |= f_close(&b) != FR_OK;
    }
    bad |= f_close(&a) != FR_OK;
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
    /* Fault injection only on the file-backed simulator. */
    const char *cut = getenv("SHROOM_CUT_AFTER");
    static int copied;
    if (cut && ++copied == atoi(cut)) {
        plat_sd_stop();
        return 1;
    }
#endif
    return bad;
}
/* Read K0 without its leading CRC. Only a genuinely absent file counts as empty. */
static int lp_header(const char *path, uint32_t *count, int legacy)
{
    FIL f;
    UINT n;
    FRESULT r = f_open(&f, path, FA_READ);
    if (r == FR_NO_PATH || r == FR_NO_FILE)
        return 0;
    if (r)
        return -1;
    const int bad = f_read(&f, io_buf, COUNT_AT + 8, &n);
    if (f_close(&f) || bad)
        return -1;
    if (n < 12)   /* a torn commit in our own tree can be retried from flash */
        return legacy ? -1 : 0;
    if (!project_header(io_buf + 4) || (legacy && (get32(io_buf + 4) != 0x384D4F4Cu || get32(io_buf + 8) > 39)))
        return 0;
    *count = n >= COUNT_AT + 8 ? get32(io_buf + COUNT_AT + 4) : 0;
    return 1;
}
/* slot -1: current tables. Otherwise tables then stream then K0. A backup
 * is made from the new root and gets a .BAK suffix, never in the LOOM tree. */
static int lp_files(int slot, int objects, int backup)
{
    char p[LP_NAME], q[LP_NAME + 4];
    for (int i = -2; i < (objects ? PROJ_NOBJ : 0); i++) {
        if (i < 0) {
            const char *d = i == -2 ? CS_DIR "/TAB/" : CS_DIR "/INST/";
            int n = 0;
            while (*d)
                p[n++] = *d++;
            if (slot < 0)
                memcpy(p + n, "CUR", 4);
            else {
                memcpy(p + n, "PROJ1", 6);
                p[n + 4] += (char)slot;
            }
        } else
            lp_name(p, slot, (i + 1) % PROJ_NOBJ, 0);
        if (backup) {
            int k = 0;
            for (; p[k]; k++)
                q[k] = p[k];
            memcpy(q + k, ".BAK", 5);
            if (lp_transfer(p, q))
                return -1;
        } else {
            memcpy(q, LP_OLD, sizeof LP_OLD - 1);
            const char *tail = p + sizeof CS_DIR - 1;
            char *t = q + sizeof LP_OLD - 1;
            while ((*t++ = *tail++)) {}
            if (lp_transfer(q, p))
                return -1;
        }
    }
    return 0;
}
static int lp_import(void)
{
    FIL marker;
    const FRESULT status = f_stat(LP_DONE, 0);
    if (status != FR_NO_FILE)
        return status != FR_OK;
    const FRESULT tab = f_mkdir(CS_DIR "/TAB"), inst = f_mkdir(CS_DIR "/INST");
    if ((tab && tab != FR_EXIST) || (inst && inst != FR_EXIST))
        return -1;
    if (lp_files(-1, 0, 0))
        return -1;
    char path[] = LP_OLD "/PROJ/S1K0";
    for (int s = 0; s < NPROJ; s++) {
        uint32_t count;
        path[sizeof path - 4] = (char)('1' + s);
        const int valid = lp_header(path, &count, 1);
        if (valid < 0 || ((valid || lp_in_flash(s)) && lp_files(s, valid, 0)))
            return -1;
    }
    return f_open(&marker, LP_DONE, FA_WRITE | FA_CREATE_NEW) || f_close(&marker);
}

/* the open project copied to the card too, after each save (2026-12-15: it lived in the flash alone, so an install of
 * the standard build and back, which erases the other build's data, lost it; the card kept an older copy). Not while a
 * card sample streams or the song plays (lproj_tick): the card's bus is theirs. The copy is checked as lp_out's */
static uint8_t lp_due;                                /* slot + 1 saved and not yet copied; 0 none */
static int lp_copy(int slot)
{
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
    const int trace = getenv("SHROOM_COPY_TRACE") != NULL;
    const clock_t start = clock();
    if (trace)
        printf("copy-start %u\n", (unsigned)plat_ms());
#endif
    for (int i = 0; i < PROJ_NOBJ; i++) {
        const int k = (i + 1) % PROJ_NOBJ;   /* commit K0 last */
        int n = plat_store_load(OBJ_PROJ(slot, k), io_buf, PLAT_STORE_MAX);
        if (n < 0)
            n = 0;
        const uint32_t c = crc32_of(io_buf, (uint32_t)n);
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
        if (trace)
            printf("copy-object %d %d\n", k, n);
        if (getenv("SHROOM_COPY_FAIL"))
            return -1;
#endif
        if (lp_file_save(slot, k, io_buf, (uint32_t)n, 0))
            return -1;
        if (n && (lp_file_load(slot, k, io_buf, PLAT_STORE_MAX, 0) != n || crc32_of(io_buf, (uint32_t)n) != c))
            return -1;
    }
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
    if (trace)
        printf("copy-cpu-us %.0f\n", (double)(clock() - start) * 1e6 / CLOCKS_PER_SEC);
#endif
    return 0;
}
static int lp_out(int slot)
{
    if (lp_copy(slot))
        return -1;
    lp_forget(slot);
    for (int k = PROJ_NOBJ - 1; k >= 0; k--)          /* (the settings last: till then the slot is the flash's) */
        if (loom_store_save(OBJ_PROJ(slot, k), io_buf, 0))
            return -1;
    return 0;
}
static uint8_t lp_attempts;
static uint32_t lp_retry;
static void lproj_saved(int slot)
{
    lp_due = (uint8_t)(slot + 1);
    lp_attempts = 0;
}
void lproj_tick(int busy)
{
    if (lp_notice) {
        ui_say("CARD", lp_notice == 1 ? "IMPORT FAILED" : "NEWER IN .BAK");
        lp_notice = 0;
    }
    if (!lp_due || busy || store_held || !lp_card || (lp_attempts && plat_ms() - lp_retry < 500u))
        return;
    if (lp_in_flash(lp_due - 1) && lp_copy(lp_due - 1)) {
        lp_retry = plat_ms();
        if (++lp_attempts < 3)
            return;
        ui_say("CARD", "COPY FAILED");
    }
    lp_due = 0;
}
/* the slot from the card to the flash (its files stay: lp_out writes them all again) */
static int lp_in(int slot)
{
    lp_forget(slot);
    for (int i = 0; i < PROJ_NOBJ; i++) {             /* (the stream first, the settings last) */
        const int sk = (i + 1) % PROJ_NOBJ;
        int n = lp_file_load(slot, sk, io_buf, PLAT_STORE_MAX, 0);
        if (n < 0)
            n = 0;
        if (loom_store_save(OBJ_PROJ(slot, sk), io_buf, (uint32_t)n))
            return -1;
    }
    return 0;
}
/* every slot in the flash but keep to the card (the card in); 0: keep alone is there */
static int lp_settle(int keep)
{
    int rc = 0;
    if (!lp_card)
        return -1;
    for (int r = 0; r < NPROJ; r++)
        if (r != keep && lp_in_flash(r) && lp_out(r))
            rc = -1;
    return rc;
}
/* project_load's: the slot into the flash, the others out; -1 the slot is not there to open */
static int lproj_open(int slot)
{
    if (!lp_card)
        return lp_in_flash(slot) ? 0 : -1;
    lp_settle(slot);
    if (lp_in_flash(slot))
        return 0;
    if (lp_file_load(slot, 0, io_buf, 8, 0) != 8 || !project_header(io_buf))
        return -1;                                    /* (an empty slot: the defaults) */
    return lp_in(slot);
}
/* project_save's: the slot about to be saved, the others out first (room in the pool) */
static void lproj_saving(int slot)
{
    if (lp_card)
        lp_settle(slot);
}
/* the first bytes of slot's settings, wherever they are */
static int lproj_head(int slot, void *dst, uint32_t n)
{
    if (lp_in_flash(slot))
        return plat_store_load(OBJ_PROJ(slot, 0), dst, n);
    return lp_file_load(slot, 0, dst, n, 0);
}
int project_away(int slot)                            /* a project out of reach: the card out, the slot not in the flash */
{
    return !lp_card && slot != proj_slot && !lp_in_flash(slot);
}

/* staged restore objects made current (stg 1), or dropped (stg 0) */
static void lp_staged(int commit)
{
    char p[LP_NAME], q[LP_NAME];
    FILINFO fi;
    for (int s = 0; s < NPROJ; s++)
        for (int k = 0; k < PROJ_NOBJ; k++) {
            lp_name(p, s, k, 1);
            if (f_stat(p, &fi) != FR_OK)
                continue;
            if (commit) {
                lp_name(q, s, k, 0);
                f_unlink(q);
                if (fi.fsize > 4u)
                    f_rename(p, q);
            }
            f_unlink(p);
        }
}
void lproj_gone(void)
{
    lp_due = lp_card = 0;
    slot_known = 0;
}
/* the card read (app_ui_init): a restore's staged projects settled, then any project the flash holds but the open one
 * moved to the card */
int lproj_mount(void)
{
    int any = 0, own = 0;
    lproj_gone();
    cs_mkdirs();
    const FRESULT dir = f_mkdir(LP_DIR);
    if ((dir && dir != FR_EXIST) || lp_import())
        goto failed;
    lp_card = 1;
    for (int s = 0; s < NPROJ; s++)
        any |= lp_in_flash(s);
    lp_staged(!any);
    for (int s = 0; s < NPROJ; s++) {
        uint32_t disk = 0;
        char p[LP_NAME];
        lp_name(p, s, 0, 0);
        int valid = lp_header(p, &disk, 0);
        if (valid < 0)
            goto failed;
        own |= valid;
        /* A restored slot may be older than every slot on this card. Count
         * forward from the newest save even when the internal one stays open. */
        if (disk > count_max)
            count_max = disk;
        if (!lp_in_flash(s))
            continue;
        const uint32_t flash = slot_count(s);
        if (disk > flash) {
            if (lp_files(s, 1, 1))
                goto failed;
            lp_notice = 2;
        } else if (s == proj_slot && (!valid || flash > disk))
            lproj_saved(s);
    }
    lp_settle(proj_slot);
    return !any && own;
failed:
    lproj_gone();
    lp_notice = 1;
    return -1;
}

/* backup and restore (fm1-base backup.c, APP_BACKUP_ELSEWHERE): a project not in the flash is its files */
static int lp_obj(uint32_t obj, int *slot, int *k)
{
    if (obj < OBJ_PROJ0 || obj >= OBJ_PROJ0 + NPROJ * PROJ_NOBJ)
        return 0;
    *slot = (int)((obj - OBJ_PROJ0) / PROJ_NOBJ);
    *k = (int)((obj - OBJ_PROJ0) % PROJ_NOBJ);
    return 1;
}
int app_backup_get(uint32_t obj, uint32_t *len, uint32_t *crc)
{
    static uint8_t out;                               /* the slot's project left out, all its objects (a bit a slot) */
    int s, k;
    char p[LP_NAME];
    FIL f;
    uint8_t c[4];
    UINT got;
    if (!lp_obj(obj, &s, &k))
        return 0;
    if (!k) {                                         /* (the card out: the project perhaps on it) */
        const uint32_t was = s ? out : 0u;
        out = (uint8_t)(was | (uint32_t)(!lp_card && !lp_in_flash(s)) << s);
        if (out && !was)
            ui_say("NO CARD", "partial backup");
    }
    if (out >> s & 1u)
        return -1;
    if (lp_in_flash(s))
        return 0;
    if (!lp_card)
        return -2;                                    /* (pulled out meanwhile) */
    *len = 0;
    *crc = 0;                                         /* (zlib's CRC-32 of nothing) */
    lp_name(p, s, k, 0);
    if (f_open(&f, p, FA_READ) != FR_OK)
        return 1;
    const uint32_t n = (uint32_t)f_size(&f);
    int rc = 1;
    if (n < 4u || n - 4u > PLAT_STORE_MAX || f_read(&f, c, 4, &got) != FR_OK || got != 4u)
        rc = -2;
    else
        *len = n - 4u, *crc = get32(c);
    f_close(&f);
    return rc;
}
int app_backup_read(uint32_t obj, uint32_t off, void *dst, uint32_t n)
{
    int s, k;
    char p[LP_NAME];
    FIL f;
    UINT got;
    int rc = -1;
    if (!lp_obj(obj, &s, &k))
        return -1;
    lp_name(p, s, k, 0);
    if (f_open(&f, p, FA_READ) != FR_OK)
        return -1;
    if (f_lseek(&f, 4u + off) == FR_OK && f_read(&f, dst, n, &got) == FR_OK && got == n)
        rc = 0;
    f_close(&f);
    return rc;
}
int app_backup_put(uint32_t obj, const void *src, uint32_t len)
{
    int s, k;
    if (!lp_card || !lp_obj(obj, &s, &k))
        return 0;
    return lp_file_save(s, k, (const uint8_t *)src, len, 1) ? -1 : 1;
}
#else
int project_away(int slot)
{
    (void)slot;
    return 0;
}
#endif
