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
#define LP_OTHER CS_DIR "/FREMD"
#define LP_NAME (sizeof LP_OTHER + 14u)
static uint8_t lp_card;                               /* the card in and read (lproj_mount) */
static char *s_cat(char *, const char *);
static char *num_s(uint32_t, char *);

static char *lp_path(char *p, const char *dir, int slot, int k)
{
    char *t = s_cat(p, dir);
    *t++ = '/';
    *t++ = 'S';
    *t++ = (char)('1' + slot);
    *t++ = 'K';
    *t++ = (char)('0' + k);
    *t = 0;
    return p;
}
static char *lp_name(char *p, int slot, int k, int stg)
{
    lp_path(p, LP_DIR, slot, k);
    if (stg)
        s_cat(p + sizeof LP_DIR + 4, ".NEW");
    return p;
}
/* A present but short or unknown header still occupies a flash slot.
 * Never call it empty and never write it to our PROJ directory. */
static int lp_owner(int slot)
{
    uint8_t h[8];
    const int n = plat_store_load(OBJ_PROJ(slot, 0), h, sizeof h);
    if (n == (int)sizeof h && project_header(h) && (!SHROOM_BAUKASTEN || get32(h) == PROJ_MAGIC))
        return 1;                                     /* (MYCEL: SHROOM's open project is foreign: archived) */
    return n > 0 ? -1 : 0;
}
#define lp_in_flash(slot) (lp_owner(slot) > 0)
/* Read a prefix or the full payload (with CRC). -1 missing, -2 damaged or unreadable. */
static int lp_file_load(const char *p, void *dst, uint32_t max)
{
    FIL f;
    uint8_t c[4];
    UINT got;
    int n = -2;
    if (!lp_card)
        return -1;
    FRESULT r = f_open(&f, p, FA_READ);
    if (r)
        return r == FR_NO_FILE || r == FR_NO_PATH ? -1 : -2;
    const uint32_t len = (uint32_t)f_size(&f);
    if (len >= 4u && len - 4u <= PLAT_STORE_MAX && f_read(&f, c, 4, &got) == FR_OK && got == 4u) {
        const uint32_t all = len - 4u, m = all < max ? all : max;
        if (f_read(&f, dst, m, &got) == FR_OK && got == m && (m < all || crc32_of(dst, m) == get32(c)))
            n = (int)m;
    }
    return f_close(&f) ? -2 : n;
}
/* object k into its file (len 0: no file; staged: a 4-byte file, "none") */
static int lp_file_save(const char *p, const uint8_t *src, uint32_t len, int stg)
{
    FIL f;
    uint8_t c[4];
    UINT put;
    int rc = -1;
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
#if SHROOM_BAUKASTEN
#define LP_OLD "/FM1/SHROOM"           /* copied once, never written; the factory sounds are read there */
#define LP_FROM(m, f) 1
#else
#define LP_OLD "/FM1/FM-1_16"
#define LP_FROM(m, f) ((m) == 0x384D4F4Cu && (f) <= 39)
#endif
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
/* Read K0 without its leading CRC. A short legacy file cannot be
 * imported, but a successful short read must not disable the entire card. */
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
    if (n < 12) {
        if (legacy)
            lp_notice = 3;  /* one notice per import, IMPORT.OK prevents repeats */
        return 0;
    }
    if (!project_header(io_buf + 4) || (legacy && !LP_FROM(get32(io_buf + 4), get32(io_buf + 8))))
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
            char *t = s_cat(p, i == -2 ? CS_DIR "/TAB/" : CS_DIR "/INST/");
            if (slot < 0)
                s_cat(t, "CUR");
            else
                num_s((unsigned)slot + 1, s_cat(t, "PROJ"));
        } else
            lp_name(p, slot, (i + 1) % PROJ_NOBJ, 0);
        if (backup)
            s_cat(s_cat(q, p), ".BAK");
        else
            s_cat(s_cat(q, LP_OLD), p + sizeof CS_DIR - 1);
        if (backup ? lp_transfer(p, q) : lp_transfer(q, p))
            return -1;
    }
    return 0;
}
static int lp_mkdir(const char *dir)
{
    const FRESULT r = f_mkdir(dir);
    return r && r != FR_EXIST;
}
static int lp_import(void)
{
    FIL marker;
    const FRESULT status = f_stat(LP_DONE, 0);
    if (status != FR_NO_FILE)
        return status != FR_OK;
    if (lp_mkdir(CS_DIR "/TAB") || lp_mkdir(CS_DIR "/INST"))
        return -1;
    if (lp_files(-1, 0, 0))
        return -1;
    char path[LP_NAME];
    for (int s = 0; s < NPROJ; s++) {
        uint32_t count;
        const int valid = lp_header(lp_path(path, LP_OLD "/PROJ", s, 0), &count, 1);
        if (valid < 0 || ((valid || lp_in_flash(s)) && lp_files(s, valid, 0)))
            return -1;
    }
    return f_open(&marker, LP_DONE, FA_WRITE | FA_CREATE_NEW) || f_close(&marker);
}

/* the open project copied to the card too, after each save (2026-12-15: it lived in the flash alone, so an install of
 * the standard build and back, which erases the other build's data, lost it; the card kept an older copy). Not while a
 * card sample streams or the song plays (lproj_tick): the card's bus is theirs. Verify before reclaiming flash */
static uint8_t lp_due;                                /* slot + 1 saved and not yet copied; 0 none */
static int lp_copy(int slot, const char *dir)
{
    char p[LP_NAME];
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
    const int trace = getenv("SHROOM_COPY_TRACE") != NULL;
    const clock_t start = clock();
    if (trace)
        printf("copy-start %u\n", (unsigned)plat_ms());
#endif
    for (int i = 0; i < PROJ_NOBJ; i++) {
        const int k = (i + 1) % PROJ_NOBJ;   /* commit K0 last */
        int n = plat_store_load(OBJ_PROJ(slot, k), io_buf, PLAT_STORE_MAX);
        if (n < 0) {
            if (!k || plat_store_size(OBJ_PROJ(slot, k)) > 0)
                return -1;
            n = 0;
        }
        const uint32_t c = crc32_of(io_buf, (uint32_t)n);
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
        if (trace)
            printf("copy-object %d %d\n", k, n);
        if (getenv("SHROOM_COPY_FAIL"))
            return -1;
        /* Valid disk CRC, wrong payload in the second slot's final object. */
        if (slot == 1 && !k && n && getenv("SHROOM_VERIFY_FAIL"))
            io_buf[0] ^= 1;
#endif
        if (lp_file_save(lp_path(p, dir, slot, k), io_buf, (uint32_t)n, 0))
            return -1;
        if (n && (lp_file_load(p, io_buf, PLAT_STORE_MAX) != n || crc32_of(io_buf, (uint32_t)n) != c))
            return -1;
    }
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
    if (trace)
        printf("copy-cpu-us %.0f\n", (double)(clock() - start) * 1e6 / CLOCKS_PER_SEC);
#endif
    return 0;
}
static int lp_drop(int slot)
{
    lp_forget(slot);
    for (int k = PROJ_NOBJ - 1; k >= 0; k--)          /* (the settings last: till then the slot is the flash's) */
        if (loom_store_save(OBJ_PROJ(slot, k), io_buf, 0))
            return -1;
    return 0;
}
/* A foreign project's internal slot may alias our next one. Reserve a fresh
 * directory per switch, including after an interrupted backup. All slots
 * must have a verified copy outside PROJ before dropping even the first one. */
static int lp_foreign(int mask)
{
    char dir[LP_NAME];
    if (lp_mkdir(LP_OTHER))
        return -1;
    char *number = s_cat(dir, LP_OTHER "/");
    for (unsigned i = 1; ; i++) {
        num_s(i, number);
        FRESULT r = f_mkdir(dir);
        if (!r)
            break;
        if (r != FR_EXIST || i == 9999)
            return -1;
    }
    for (int s = 0; s < NPROJ; s++)
        if ((mask >> s & 1) && lp_copy(s, dir))
            return -1;
    for (int s = 0; s < NPROJ; s++)
        if ((mask >> s & 1) && lp_drop(s))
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
        ui_say("CARD", lp_notice == 1 ? "IMPORT FAILED" : lp_notice == 3 ? "OLD SLOT SKIPPED" : "NEWER IN .BAK");
        lp_notice = 0;
    }
    if (!lp_due || busy || store_held || !lp_card || (lp_attempts && plat_ms() - lp_retry < 500u))
        return;
    if (lp_in_flash(lp_due - 1) && lp_copy(lp_due - 1, LP_DIR)) {
        lp_retry = plat_ms();
        if (++lp_attempts < 3)
            return;
        ui_say("CARD", "COPY FAILED");
    }
    lp_due = 0;
}
/* the slot from the card to the flash (its files stay: lp_copy writes them all again) */
static int lp_in(int slot)
{
    lp_forget(slot);
    for (int i = 0; i < PROJ_NOBJ; i++) {             /* (the stream first, the settings last) */
        const int sk = (i + 1) % PROJ_NOBJ;
        char p[LP_NAME];
        int n = lp_file_load(lp_name(p, slot, sk, 0), io_buf, PLAT_STORE_MAX);
        if (n == -2 || (sk <= 1 && n <= 0))
            return -1;
        if (n < 0)
            n = 0;
        if (SHROOM_BAUKASTEN && !sk && n >= 8 && project_header(io_buf))
            put32(io_buf, PROJ_MAGIC);                /* (a copy of SHROOM's, or a restored one: MYCEL's from here) */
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
        if (r != keep && lp_in_flash(r) && (lp_copy(r, LP_DIR) || lp_drop(r)))
            rc = -1;
    return rc;
}
/* Only a missing slot is empty. Failed reads and incomplete transfers
 * must leave project_load without an autosave target. */
static int lproj_open(int slot)
{
    if (!lp_card)
        return 0;
    if (lp_settle(slot))
        return -1;
    if (lp_in_flash(slot))
        return 0;
    char p[LP_NAME];
    int n = lp_file_load(lp_name(p, slot, 0, 0), io_buf, 8);
    if (n == -1)
        return 0;
    return n == 8 && project_header(io_buf) ? lp_in(slot) : -1;
}
/* project_save's: the slot about to be saved, the others out first (room in the pool) */
static int lproj_saving(int slot)
{
    if (lp_card)
        return lp_settle(slot);
    return lp_owner(slot) < 0;
}
/* the first bytes of slot's settings, wherever they are */
static int lproj_head(int slot, void *dst, uint32_t n)
{
    if (lp_in_flash(slot))
        return plat_store_load(OBJ_PROJ(slot, 0), dst, n);
    char p[LP_NAME];
    return lp_file_load(lp_name(p, slot, 0, 0), dst, n);
}
static int lproj_clear(int slot)                      /* no file of the slot's on the card (nor an error looking) */
{
    char p[LP_NAME];
    FILINFO fi;
    if (!lp_card)
        return 0;
    for (int k = 0; k < PROJ_NOBJ; k++) {
        const FRESULT r = f_stat(lp_name(p, slot, k, 0), &fi);
        if (r != FR_NO_FILE && r != FR_NO_PATH)
            return 0;
    }
    return 1;
}
int project_away(int slot)                            /* a project out of reach: the card out, the slot not in the flash */
{
    return !lp_card && slot != proj_slot && !lp_in_flash(slot);
}

/* staged restore objects made current (stg 1), or dropped (stg 0) */
static int lp_staged(int commit)
{
    char p[LP_NAME], q[LP_NAME];
    FILINFO fi;
    for (int s = 0; s < NPROJ; s++)
        for (int k = 0; k < PROJ_NOBJ; k++) {
            lp_name(p, s, k, 1);
            FRESULT r = f_stat(p, &fi);
            if (r != FR_OK) {
                if (!commit && r != FR_NO_FILE)
                    return -1;
                continue;
            }
            if (commit) {
                lp_name(q, s, k, 0);
                f_unlink(q);
                if (fi.fsize > 4u)
                    f_rename(p, q);
            }
            if (f_unlink(p) && !commit)
                return -1;
        }
    return 0;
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
    if (lp_mkdir(LP_DIR) || lp_import())
        goto failed;
    lp_card = 1;
    int mask = 0;
    for (int s = 0; s < NPROJ; s++) {
        const int owner = lp_owner(s);
        any |= owner > 0;
        if (owner < 0)
            mask |= 1 << s;
    }
    /* A committed restore clears ALL internal slots. Discard leftovers
     * before archiving foreign slots: after lp_drop even a reboot could
     * otherwise mistake an interrupted restore for a committed one. */
    if (lp_staged(!any && !mask) || (mask && lp_foreign(mask)))
        goto failed;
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
            if (!lp_notice)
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
    char p[LP_NAME];
    return lp_file_save(lp_name(p, s, k, 1), (const uint8_t *)src, len, 1) ? -1 : 1;
}
#else
int project_away(int slot)
{
    (void)slot;
    return 0;
}
#endif
