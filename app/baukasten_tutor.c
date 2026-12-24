// SPDX-License-Identifier: MPL-2.0
/* MYCEL's start: a tutorial without a single word to read. The screen shows the FM-1 itself and the one control to use
 * next; on the panel that control blinks, what is already learnt glows, everything else is dark and does nothing.
 *
 * Nothing is scripted by time or by a list of presses. Each chapter looks at the instrument's real state and says which
 * control comes next (tu_next), so whatever a child does with what is unlocked, the way back is always shown.
 *
 * It plays in a project of its own that has no slot: saved projects are neither open nor written. Every power-on starts
 * at the first mushroom. OCT- OCT+ GLO EDIT together open the last project with everything unlocked. (Pressed once the
 * picture is there: fm1-base takes OCT- OCT+ held AT power-on as its hardware calibration.)
 *
 * A module has a short chapter of its own, in the same signs, the first time it is opened after a power-on (tu_open):
 * its knobs one after the other, then SEL. That one runs in the open project, nothing in it changes before SEL, and
 * HOME is the way out at any time.
 *
 * The same lesson is one step of the big tutorial: HOME and the module's key, then the lesson inside (tu_lesson), one
 * mushroom for all of it. Whoever had it there is not told again. To hang in another module: its TU_ step in the order
 * below, its own steps after TU_N, a line in tu_mods, and its part in tu_next_lesson, tu_low and tu_middle_lesson. */
enum { TU_DRUM, TU_KICK, TU_SNARE, TU_HAT, TU_KIT, TU_TEMPO, TU_BASS, TU_GROOVE, TU_CHORD, TU_FOLLOW, TU_TUNE,
       TU_AGAIN, TU_PAIR, TU_SOUND, TU_TAIL, TU_SHAPE, TU_SPACE, TU_FX, TU_ARP, TU_MUTE, TU_SAVE, TU_N,
       TU_RHYTHM, TU_HITS, TU_LEAN, TU_FILL, TU_KEEP, TU_END,     /* Groove's lesson: K1..K4, SEL, over */
       TU_WHICH, TU_MUCH, TU_THIS, TU_THAT, TU_FXKEEP, TU_FXEND,
       TU_SHAPED, TU_FAST, TU_HIGH, TU_LONG, TU_ARKEEP, TU_AREND };   /* FX's, ARP's: the same six */
enum { TU_NONE, TU_BTN, TU_KEY, TU_WHITE, TU_ENC, TU_HEAR };   /* TU_HEAR: nothing to press, it goes round once to be heard */
enum { TU_OFF, TU_ON, TU_FINALE };
#define TU_SKIP (1u << B_OCTDN | 1u << B_OCTUP | 1u << B_GLO | 1u << B_EDIT)
#define TU_TURNS 4                                  /* a knob is tried out after so many clicks */
#define TU_PARTY_MS 1500u
#define TU_REST_MS 1000u                            /* inside a lesson: a tick, and the beat goes on */
#define TU_PAUSE_MS 2500u                           /* no more notes for so long: done? */
#define TU_BASSLINE 0x0449u                          /* the first bass: steps 1, 4, 7, 11, all of them the song's home */
#define TU_FINALE_MS 9000u
#define TU_SHOW_MS 8000u                            /* before the grid: one bar to hear and see, then quiet, so often */
#define TU_SHOWS 4u
typedef struct { uint8_t kind, id, hold, n, of; } tu_hint_t;   /* hold: HOME stays down; n of `of` are done */
static struct {
    uint8_t on, step, count, slot, gone;            /* gone: the first take is in the bin */
    uint8_t sub;                                    /* how far a module's lesson is, inside the big tutorial */
    uint32_t rest;                                  /* one part of it is done (plat_ms | 1) */
    uint32_t played;                                /* the last note recorded, or since when one listens (plat_ms | 1) */
    uint32_t block, kblock;                         /* pressed while locked: unseen until released */
    uint32_t party, nope;                           /* plat_ms | 1 */
    uint32_t show;                                  /* since when the bar is shown (plat_ms | 1) */
    uint8_t shown;                                  /* its beats heard so far */
    tu_hint_t h;
} tu;
/* the modules with a lesson: their step in the big tutorial, the lesson's own first and end, the module (its key is HOME
 * and that white key, counted from 1; FX, ARP: their own button) */
static const struct { uint8_t step, first, end, module; } tu_mods[] = {{TU_GROOVE, TU_RHYTHM, TU_END, 1}, {TU_FX, TU_WHICH, TU_FXEND, 9},
                                                                     {TU_ARP, TU_SHAPED, TU_AREND, 8}};
enum { TU_NMODS = sizeof tu_mods / sizeof *tu_mods };
static uint8_t tu_known;                             /* a bit each: that lesson has been given */
static int tu_chapter(void) { return tu.on == TU_ON && tu.step >= TU_RHYTHM; }   /* on its own */
static int tu_mod(void)                              /* the module the big tutorial is at, or -1 */
{
    for (int i = 0; i < TU_NMODS && tu.on == TU_ON; i++)
        if (tu.step == tu_mods[i].step)
            return i;
    return -1;
}
static int tu_lesson(void)                           /* the lesson's step, on its own or inside: 0 none */
{
    const int m = tu_mod();
    return tu_chapter() ? tu.step : m >= 0 && bk.module == tu_mods[m].module ? tu_mods[m].first + tu.sub : 0;
}

static int tu_line(int step)                         /* whose lesson a step is of: its line in tu_mods */
{
    int i = 0;
    while (i < TU_NMODS - 1 && step > tu_mods[i].end)
        i++;
    return i;
}

/* ms since a stamp (plat_ms | 1: never 0, but up to 1 ms ahead, and the input runs many times a millisecond) */
static int tu_since(uint32_t stamp) { const int32_t d = (int32_t)(plat_ms() - stamp); return d > 0 ? d : 0; }
static int tu_rest(void) { return tu.rest && tu_since(tu.rest) < (int)TU_REST_MS; }
static int tu_party(void) { return tu.party && tu_since(tu.party) < (int)TU_PARTY_MS; }
static tu_hint_t tu_say(int kind, int id, int hold, int n, int of)
{
    return (tu_hint_t){(uint8_t)kind, (uint8_t)id, (uint8_t)hold, (uint8_t)n, (uint8_t)of};
}
#define TU_DONE tu_say(TU_NONE, 0, 0, 0, 0)
#define TU_TAP(b) tu_say(TU_BTN, b, 0, 0, 1)
#define TU_AT(k) tu_say(TU_KEY, k, 0, 0, 1)
#define TU_HOME(k) tu_say(TU_KEY, k, 1, 0, 1)
#define TU_LISTEN tu_say(TU_HEAR, 0, 0, 0, 0)
static int tu_loan_btn(void) { return bk.module ? B_HOME : bk.page == BK_MIX ? B_GLO : bk.page == BK_GRID ? B_SEQ : B_HOME; }
static int tu_empty_slot(void)                       /* certainly empty: not one it only cannot read */
{
    for (int s = 0; s < NPROJ; s++)
        if (project_slot_empty(s))
            return s;
    return NPROJ;
}
/* one sound of the kit on these steps: open the grid, borrow the keys, pick the sound, set what is missing */
static tu_hint_t tu_beat(int sound, unsigned steps)
{
    if (sel_trk())
        return TU_HOME(BLACK_K[0]);
    if (bk.module)
        return TU_TAP(B_HOME);
    if (bk.page != BK_GRID)
        return tu_say(TU_BTN, B_SEQ, 0, 0, 2);
    if (!bk.loan)
        return tu_say(TU_BTN, B_SEQ, 0, 1, 2);
    if (ui.dsound != sound)
        return TU_AT(BLACK_K[sound]);
    for (int i = 0; i < 16; i++)
        if (steps >> i & 1u && !kit_has(ui_step(tpat(0), i), sound + 1))
            return TU_AT(WHITE_K[i]);
    return TU_DONE;
}
static int tu_bars(void) { return (int)(2400000u / clampi((int)proj.tempo_x10, 300, 3000)); }   /* a bar of four, in ms */
/* the bass on its four steps: sixteen steps are one bar that comes round again, seen and heard before anything is played */
static tu_hint_t tu_line_in(void)
{
    if (sel_trk() != 1)
        return TU_HOME(BLACK_K[1]);
    if (bk.module)
        return TU_TAP(B_HOME);
    if (!playing())
        return TU_TAP(B_PLAY);
    if (bk.page != BK_GRID)
        return tu_say(TU_BTN, B_SEQ, 0, 0, 2);
    if (!bk.loan)
        return tu_say(TU_BTN, B_SEQ, 0, 1, 2);
    for (int i = 0; i < 16; i++)
        if (TU_BASSLINE >> i & 1u && step_empty(ui_step(tpat(1), i)))
            return TU_AT(WHITE_K[i]);
    if (!tu.played)
        tu.played = plat_ms() | 1u;
    return tu_since(tu.played) < tu_bars() ? TU_LISTEN : TU_DONE;
}
/* the bass went along with the chords all by itself: hear it, let it stay, let it go along again: SEL's first box in Harmony (tu.count: so many times) */
static tu_hint_t tu_follow(void)
{
    if (tu.count >= 2)
        return TU_DONE;
    if (bk.module != 2)
        return TU_HOME(WHITE_K[1]);
    if (!tu.played)
        tu.played = plat_ms() | 1u;
    if (tu_since(tu.played) < 2 * tu_bars())         /* (two chords) */
        return TU_LISTEN;
    if (bh_pending())
        return bk.menu ? TU_TAP(B_HOME) : TU_TAP(B_SEL);
    return bk.menu != BK_DETAILS || bk.row ? tu_say(TU_ENC, EN_SELECT, 0, 0, 1) : TU_TAP(B_SEL);
}
/* record on a track, as much as one likes: once it is quiet for a moment, REC offers the end */
static tu_hint_t tu_take(int trk)
{
    if (sel_trk() != trk)
        return seq_writing() ? TU_TAP(B_REC) : TU_HOME(BLACK_K[trk]);
    if (seq_writing() && bk.loan)                    /* (the keys lent out: they play nothing to record) */
        return TU_TAP(tu_loan_btn());
    if (!seq_writing())
        return tu.count ? TU_DONE : bk.loan && bk.module ? TU_TAP(B_HOME) : TU_TAP(B_REC);
    return tu.count && !ui.keys && tu_since(tu.played) > (int)TU_PAUSE_MS ? TU_TAP(B_REC) : tu_say(TU_WHITE, 0, 0, tu.count, 0);
}
/* a second melody beside the first, then both by turns: the grid's K1, a click, and a click more */
static tu_hint_t tu_two(void)
{
    if (sel_trk() != 4 || seq_writing())
        return tu_take(4);
    if (bk.module)
        return TU_TAP(B_HOME);
    if (bk_pair(4)) {                                /* (once the first, once the second) */
        if (!playing())
            return TU_TAP(B_PLAY);
        if (!tu.played)
            tu.played = plat_ms() | 1u;
        return tu_since(tu.played) < 3 * tu_bars() ? TU_LISTEN : TU_DONE;
    }
    if (bk_pat_at(4) == 1) {
        if (cur_pat(4) != 1)                         /* (it comes with the next bar) */
            return TU_LISTEN;
        if (!tu.count)
            return tu_take(4);
    }
    if (bk.page != BK_GRID || bk.loan)
        return TU_TAP(B_SEQ);
    return tu_say(TU_ENC, EN_K1, 0, 0, 1);
}
static tu_hint_t tu_next_fx(int step)
{
    const int kind = fx_kind(fx.v), n = 2;
    if (!playing() && home_filled(1u << BLACK_K[sel_trk()]))
        return TU_TAP(B_PLAY);                       /* (an empty track plays a few notes by itself: au_start) */
    if (!kind)
        return tu_say(TU_ENC, EN_K1, 0, step == TU_WHICH ? tu.count : 0, n);
    if (step >= TU_FXEND)
        return TU_DONE;
    if (step == TU_FXKEEP)
        return fx_pending() ? TU_TAP(B_SEL) : TU_DONE;
    return tu.count < n ? tu_say(TU_ENC, EN_K1 + step - TU_WHICH, 0, tu.count, n) : TU_DONE;
}
static tu_hint_t tu_next_arp(int step)               /* (short: two clicks each, and one hears it) */
{
    const int n = step == TU_LONG ? 3 : 2;
    if (!playing() && home_filled(1u << BLACK_K[sel_trk()]))
        return TU_TAP(B_PLAY);
    if (!ar_kind(ar.v))
        return tu_say(TU_ENC, EN_K1, 0, step == TU_SHAPED ? tu.count : 0, 2);
    if (step >= TU_AREND || !ar_has(step - TU_SHAPED < 4 ? step - TU_SHAPED : 0))
        return TU_DONE;
    if (step == TU_ARKEEP)
        return ar_pending() ? TU_TAP(B_SEL) : TU_DONE;
    return tu.count < n ? tu_say(TU_ENC, EN_K1 + step - TU_SHAPED, 0, tu.count, n) : TU_DONE;
}
static tu_hint_t tu_next_lesson(void)
{
    if (tu_lesson() >= TU_SHAPED)
        return tu_next_arp(tu_lesson());
    if (tu_lesson() >= TU_WHICH)
        return tu_next_fx(tu_lesson());
    const int step = tu_lesson(), n = step == TU_LEAN ? 3 : 2;
    if (!playing())
        return TU_TAP(B_PLAY);
    if (bg.set.rhythm < 0)                           /* (one's own beat: a ready one first) */
        return tu_say(TU_ENC, EN_K1, 0, 0, n);
    if (step >= TU_END)
        return TU_DONE;
    if (step == TU_KEEP)
        return bg_pending() ? TU_TAP(B_SEL) : TU_DONE;
    return tu.count < n ? tu_say(TU_ENC, EN_K1 + step - TU_RHYTHM, 0, tu.count, n) : TU_DONE;
}
static tu_hint_t tu_next(void)
{
    const int step = tu.step;
    if (tu_chapter())
        return tu_next_lesson();
    if (seq_writing() && step != TU_TUNE && step != TU_AGAIN && step != TU_PAIR)
        return TU_TAP(B_REC);
    if (!playing() && (step == TU_TEMPO || step == TU_CHORD || step == TU_FOLLOW || (step >= TU_SOUND && step <= TU_MUTE)))
        return TU_TAP(B_PLAY);                       /* (what these do can only be heard while it plays) */
    const int m = tu_mod();
    if (m >= 0) {                                    /* a module: its key, then its lesson */
        if (tu_mods[m].first + tu.sub >= tu_mods[m].end)
            return TU_DONE;
        return tu_lesson() ? tu_next_lesson() : tu_mods[m].module > 7 ? TU_TAP(tu_mods[m].module == 9 ? B_FX : B_ARP)
                                              : TU_HOME(WHITE_K[tu_mods[m].module - 1]);
    }
    switch (step) {
    case TU_DRUM: return tu.count < 3 ? TU_AT(BLACK_K[tu.count]) : TU_DONE;
    case TU_KICK: {                                  /* one, hear it go round, then the others while it plays */
        const tu_hint_t one = tu_beat(0, 0x0001);
        return one.kind != TU_NONE ? one : playing() ? tu_beat(0, 0x1111) : TU_TAP(B_PLAY);
    }
    case TU_SNARE: return tu_beat(1, 0x1010);
    case TU_HAT: return tu_beat(2, 0x4444);
    case TU_KIT: return tu.count < 3 ? tu_say(TU_ENC, EN_PRESET, 0, tu.count, 3) : TU_DONE;
    case TU_TEMPO:
        if (bk.module || bk.page != BK_OVERVIEW)
            return TU_TAP(B_HOME);
        return tu.count < TU_TURNS ? tu_say(TU_ENC, EN_K1, 0, tu.count, TU_TURNS) : TU_DONE;
    case TU_BASS: return tu_line_in();
    case TU_FOLLOW: return tu_follow();
    case TU_PAIR: return tu_two();
    case TU_AGAIN:                                   /* what was just played into the bin, then another one */
        if (tu.gone)
            return tu_take(4);
        if (!undo.valid || undo.redo)
            return TU_DONE;
        return tu_say(TU_BTN, B_REC, 1, 0, 1);
    case TU_TUNE: return tu_take(4);
    case TU_CHORD:
        if (proj.local[cur_scene()].degrees && !(bk.module == 2 && bh_pending()))
            return TU_DONE;
        if (bk.module != 2)
            return TU_HOME(WHITE_K[1]);
        return tu.count < 3 ? tu_say(TU_ENC, EN_K2, 0, tu.count, 3) : TU_TAP(B_SEL);
    case TU_SOUND: case TU_TAIL: case TU_SHAPE: case TU_SPACE:   /* K1..K4 on the melody, each from low (tu_tick) */
        if (sel_trk() != 4)
            return TU_HOME(BLACK_K[4]);
        if (bk.module || bk.page != BK_SOUND)
            return TU_TAP(B_EDIT);
        return tu.count < TU_TURNS ? tu_say(TU_ENC, EN_K1 + step - TU_SOUND, 0, tu.count, TU_TURNS) : TU_DONE;
    case TU_MUTE:                                    /* the drums off, and on again */
        if (tu.count == 2)
            return TU_DONE;
        if (bk.module || bk.page != BK_MIX)
            return tu_say(TU_BTN, B_GLO, 0, 0, 2);
        return bk.loan ? TU_AT(BLACK_K[0]) : tu_say(TU_BTN, B_GLO, 0, 1, 2);
    default:                                         /* TU_SAVE: an empty slot only, never over another project */
        if (tu.slot >= NPROJ || (proj_slot < NPROJ && !ui.dirty))
            return TU_DONE;
        if (playing())
            return TU_TAP(B_PLAY);
        if (bk.module)                               /* (chords being tried out: SAVE waits for them) */
            return TU_TAP(B_HOME);
        if ( bk.page != BK_PROJECT)
            return TU_TAP(B_SAVE);
        if (bk.menu != BK_SLOT || bk.place != tu.slot)
            return TU_AT(WHITE_K[tu.slot]);
        return bk.row != 1 ? tu_say(TU_ENC, EN_SELECT, 0, 0, 1) : TU_TAP(B_SEL);
    }
}

/* ---- what is unlocked: a chapter's control stays after it */
static int tu_free_btn(int b)
{
    if (tu_chapter())
        return b == B_HOME || b == B_PLAY;
    switch (b) {
    case B_SEQ: return tu.step > TU_KICK && tu.step < TU_SAVE && tu.step != TU_PAIR;   /* (there it would take K1's page away) */
    case B_PLAY: return tu.step > TU_KICK;
    case B_HOME: return tu.step > TU_BASS && tu.step < TU_SAVE;
    case B_REC: return tu.step > TU_AGAIN && tu.step < TU_SAVE;   /* (REC alone would record over what is to be undone) */
    case B_SEL: return (tu.step > TU_CHORD && bk.module == 2 && bh_pending()) || (tu.step > TU_GROOVE && bg_pending()) ||
                       (tu.step > TU_FX && (fx_pending() || ar_pending()));
    case B_FX: return tu.step > TU_FX && tu.step < TU_SAVE;
    case B_ARP: return tu.step > TU_ARP && tu.step < TU_SAVE;
    case B_OCTDN: case B_OCTUP: return tu.step > TU_TUNE;
    case B_EDIT: return tu.step > TU_SOUND && tu.step < TU_SAVE;
    case B_GLO: return tu.step > TU_MUTE && tu.step < TU_SAVE;
    default: return 0;
    }
}
static int tu_free_key(int k)
{
    const int b = ordinal(BLACK_K, 11, k), w = ordinal(WHITE_K, 16, k);
    if (tu_chapter())                                /* (the drums over it) */
        return bk_mode() == BK_PLAY;
    switch (bk_mode()) {
    case BK_PLAY: return tu.step > TU_DRUM && bk_fits(sel_trk(), k);
    case BK_STEPS: return tu.step > TU_HAT && tu.step != TU_BASS;
    case BK_MUTES: return tu.step > TU_MUTE;
    case BK_DEGREES: return w >= 0;
    case BK_HOME:
        if (b >= 0)
            return b < (tu.step > TU_TUNE ? NTRK : tu.step > TU_BASS ? 2 : 0);
        return (w == 0 && tu.step > TU_GROOVE) || (w == 1 && tu.step > TU_CHORD);
    default: return 0;
    }
}
static int tu_free_enc(int i)
{
    if (tu_lesson())
        return i == EN_K1 || (i > EN_K1 && i - EN_K1 <= tu_lesson() - tu_mods[tu_line(tu_lesson())].first &&
                              (bk.module == 9 ? fx_kind(fx.v) != FX_NONE : bk.module == 8 ? ar_kind(ar.v) != AR_NONE : bg.set.rhythm >= 0));
    if (i == EN_PRESET)
        return tu.step > TU_KIT;
    if (i < EN_K1)
        return 0;
    if (bk.module)
        return bk.module == 1 ? tu.step > TU_GROOVE : bk.module == 9 ? tu.step > TU_FX : bk.module == 8 ? tu.step > TU_ARP : bk.module == 2 && tu.step > TU_CHORD && i != EN_K4;
    if (bk.page == BK_SOUND)
        return i - EN_K1 <= tu.step - TU_SOUND;
    if (bk.page == BK_GRID)
        return i == EN_K1 && tu.step > TU_PAIR;
    return bk.page == BK_OVERVIEW && i == EN_K1 && tu.step > TU_TEMPO;
}
static int tu_btn_ok(int b)
{
    if (tu.on == TU_FINALE)
        return 0;
    if (ui.btn & HOME_BIT)                           /* HOME down: its keys, and once learnt one step back, forth */
        return (tu.h.kind == TU_BTN && tu.h.hold && tu.h.id == b) ||
               (tu.step > TU_AGAIN && tu.step < TU_SAVE && undo.valid && b == (undo.redo ? B_PLAY : B_REC));
    if (b == B_HOME)
        return tu.h.hold || (tu.h.kind == TU_BTN && tu.h.id == b) || tu_free_btn(b);
    if (b == B_REC && seq_writing() && tu.count)     /* (done whenever one says so) */
        return 1;
    return (tu.h.kind == TU_BTN && tu.h.id == b && !tu.h.hold) || tu_free_btn(b);
}
static int tu_key_ok(int k)
{
    if (tu.on == TU_FINALE)
        return 0;
    if (tu.h.kind == TU_KEY && tu.h.id == k && tu.h.hold == !!(ui.btn & HOME_BIT))
        return 1;
    if (tu.h.kind == TU_WHITE && !(ui.btn & HOME_BIT) && bk_mode() == BK_PLAY && bk_fits(sel_trk(), k))
        return 1;
    return tu_free_key(k);
}
static int tu_enc_ok(int i)
{
    if (!tu.on)
        return 1;
    if (tu.on == TU_FINALE || (ui.btn & HOME_BIT))
        return 0;
    return (tu.h.kind == TU_ENC && tu.h.id == i) || tu_free_enc(i);
}
static void tu_low(int step);
static void tu_enc_done(int i, int e)
{
    const int n = e < 0 ? -e : e;
    if (tu.on == TU_ON && tu_lesson() && i == EN_K1 && !tu.count)
        tu_low(tu_lesson());                         /* (K1 a click too far: the next knob still starts where it is heard) */
    if (tu.on != TU_ON || tu.h.kind != TU_ENC || tu_party() || tu_rest())
        return;
    if (tu.h.id == i && tu.step != TU_PAIR && tu.step != TU_FOLLOW)   /* (these two look at what it did) */
        tu.count = (uint8_t)clampi(tu.count + n, 0, 200);
}

/* ---- start, end, the way past it */
static void tu_let_go(void)
{
    for (int k = 0; k < NKEYS; k++)
        if (ui.keys >> k & 1u)
            bk_key(k, 0);
    ui.keys = 0;
    engine_transport(0);
    engine_panic();
    rec_off();
}
static void tu_reset(void) { memset(&tu, 0, sizeof tu); }
static void tu_start(void)                           /* the last project was opened as ever; set it aside, unwritten */
{
    memset(&tu, 0, sizeof tu);
    tu_known = 0;
    engine_transport(0);
    engine_panic();
    project_defaults();
    proj_slot = PROJ_NOSLOT;
    after_load();
    ui.dirty = 0;
    ui.msg_until = 0;
    tu.on = TU_ON;
    tu.slot = NPROJ;
    bk_page(BK_OVERVIEW);
    seq.rec_target = proj.trk_sel;
    tu.h = tu_next();
}
static void tu_open(void)                            /* a module is open, and what plays is none of its own yet */
{
    const int line = bk.module == 9 ? 1 : bk.module == 8 ? 2 : 0;
    if (tu.on || tu_known >> line & 1u || 
        (line == 2 ? ar_kind(ar.was) != AR_NONE : line ? fx_kind(fx.was) != FX_NONE : bg.was.rhythm >= 0))
        return;
    const uint32_t block = tu.block, kblock = tu.kblock;
    memset(&tu, 0, sizeof tu);
    tu.block = block;
    tu.kblock = kblock;
    tu.slot = NPROJ;
    tu.on = TU_ON;
    tu.step = tu_mods[line].first;
    tu_known |= (uint8_t)(1u << line);
    tu.h = tu_next();
}
static void tu_leave(void)
{
    tu.on = TU_OFF;
    ui.msg_until = 0;
    ui_redraw();
}
static void tu_skip(void)                            /* everything unlocked, on the project that opens at power-on */
{
    tu_let_go();
    project_load(project_last_slot());
    after_load();
#if LOOM_CARD
    if (proj_slot < NPROJ)
        lcard_project(proj_slot);
#endif
    ui.dirty = 0;
    memset(bk.last, 0, sizeof bk.last);
    if (sel_trk() >= NTRK)
        proj.trk_sel = 0;
    bk.focus = 4;
    bk_page(BK_START);
    seq.rec_target = proj.trk_sel;
    tu_leave();
}

/* ---- the input: what is locked never reaches bk_input */
static void tu_filter(uint32_t *buttons, uint32_t *keys)
{
    const uint32_t b = *buttons, k = *keys, now = plat_ms() | 1u;
    tu.block &= b;
    tu.kblock &= k;
    if (tu.on) {
        if ((b & TU_SKIP) == TU_SKIP) {
            if (tu_chapter())
                tu_leave();
            else
                tu_skip();
            tu.block = b;
            tu.kblock = k;
        } else {
            const uint32_t nb = b & ~tu.block & ~ui.btn, nk = k & ~tu.kblock & ~ui.keys, was = ui.btn;
            /* HOME first, as bk_input takes it: what goes down in the same pass is already HOME's */
            if (nb & HOME_BIT && !tu_btn_ok(B_HOME))
                tu.block |= HOME_BIT, tu.nope = now;
            ui.btn = (was & ~HOME_BIT) | (b & ~tu.block & HOME_BIT);
            for (int i = 0; i < NB; i++)
                if (i != B_HOME && nb >> i & 1u && !tu_btn_ok(i))
                    tu.block |= 1u << i, tu.nope = now;
            for (int i = 0; i < NKEYS; i++)
                if (nk >> i & 1u && !tu_key_ok(i))
                    tu.kblock |= 1u << i, tu.nope = now;
            ui.btn = was;
            if (tu_chapter() && b & HOME_BIT && ((nb & ~HOME_BIT) | nk))
                bk.used = 1;                         /* (HOME with something else: not the way out) */
            if (was & HOME_BIT && !(b & HOME_BIT) && tu.h.hold)
                tu.nope = now;                       /* let go too early: it has to stay down */
            if (tu.on == TU_FINALE && (nb || nk) && tu_since(tu.party) > 1200)
                tu_leave();
        }
    }
    *buttons = b & ~tu.block;
    *keys = k & ~tu.kblock;
}
static void tu_pressed(uint32_t keys)   /* what got through, just handled */
{
    const tu_hint_t h = tu.h;
    if (tu.on != TU_ON || tu_party())
        return;
    if (tu.step == TU_DRUM && h.kind == TU_KEY && keys >> h.id & 1u)
        tu.count++;
    if ((tu.step == TU_PAIR || tu.step == TU_AGAIN || tu.step == TU_TUNE) && keys && seq_writing() && bk_mode() == BK_PLAY) {
        tu.count = (uint8_t)clampi(tu.count + __builtin_popcount(keys), 0, 200);
        tu.played = plat_ms() | 1u;
    }
}
static int tu_said(const char *a)                    /* the message begins so */
{
    for (const char *b = ui.msg[0]; *a; a++, b++)
        if (*a != *b)
            return 0;
    return 1;
}
/* The bar the first SEQ leads to, played while it is shown: where in it we are (0..15), -1 while it rests */
static int tu_show_at(uint32_t now)
{
    const int32_t t = (int32_t)(now - tu.show);
    if (!tu.show || t < 0 || (uint32_t)t >= TU_SHOWS * TU_SHOW_MS || (uint32_t)t % TU_SHOW_MS >= 2000u)
        return -1;
    return (int)((uint32_t)t % TU_SHOW_MS / 125u);
}
static void tu_show(void)
{
    if (tu.on != TU_ON || tu.step != TU_KICK || tu.h.kind != TU_BTN || tu.h.id != B_SEQ || tu.h.n || playing()) {
        tu.show = 0;
        return;
    }
    if (!tu.show)
        tu.show = plat_ms() | 1u, tu.shown = 0;
    const int at = tu_show_at(plat_ms());
    if (at < 0)
        return;
    const unsigned beat = (plat_ms() - tu.show) / TU_SHOW_MS * 4u + (unsigned)at / 4u;
    if (beat < tu.shown)
        return;
    tu.shown = (uint8_t)(beat + 1u);
    engine_key(0, 1, 1, 110);
    engine_key(0, 1, 0, 0);
}
/* A knob's step starts where turning it up is heard: few hits, no swing, no fill. (Tried out like any turn: not written.) */
static void tu_low(int step)
{
    if (step > TU_SHAPED) {
        const int strum = ar_kind(ar.v) == AR_STRUM;
        if (!ar_kind(ar.v) || step > TU_LONG)
            return;
        if (step == TU_FAST)
            ar.v[AV_SPEED] = strum ? 63 : ar_speeds[0];
        if (step == TU_HIGH)
            ar.v[strum ? AV_PAT : AV_RANGE] = !strum;
        if (step == TU_LONG && !strum)
            ar.v[AV_GATE] = 12;
        ar.draft = 1;
        ar_send(ar.v);
        return;
    }
    if (step > TU_WHICH) {
        const int kind = fx_kind(fx.v);
        if (!kind || step > TU_THAT)
            return;
        if (step == TU_MUCH)
            fx.v[SL_MIX] = 20;
        else {
            if (fx.v[SL_MIX] < 70)
                fx.v[SL_MIX] = 70;                   /* (enough of it to hear the other two) */
            if (kind != FX_OWN)
                fx.v[step == TU_THIS ? fx_kinds[kind].a : fx_kinds[kind].b] = step == TU_THIS ? fx_kinds[kind].lo_a : fx_kinds[kind].lo_b;
        }
        fx.draft = 1;
        fx_send(fx.v);
        return;
    }
    if (step == TU_HITS)
        bg.set.more = 0;
    else if (step == TU_LEAN) {
        bg.set.swing = 0;
        if (bg.set.more < 3)
            bg.set.more = 3;                         /* (the hits between the eighths are the ones that lean) */
    } else if (step == TU_FILL)
        bg.set.fill = 0;
    else
        return;
    bg.draft = 1;
    bg_publish(0);
}
static void tu_tick_chapter(void)
{
    bk.pinned = bk.menu = 0;
    if (bk.module != tu_mods[tu_line(tu.step)].module || ui.ask || (ui.msg_no && bk_saying())) {   /* out by HOME, or something to answer or be told */
        const uint32_t until = ui.msg_until;
        tu_leave();
        ui.msg_until = until;
        return;
    }
    if (tu_party()) {
        tu.h = TU_DONE;
        return;
    }
    tu.party = 0;
    if (tu.step == tu_mods[tu_line(tu.step)].end) {  /* it is theirs now: the module's own page */
        tu_leave();
        return;
    }
    tu.h = tu_next();
    if (tu.h.kind != TU_NONE)
        return;
    tu.party = plat_ms() | 1u;
    tu.count = 0;
    tu_low(++tu.step);
}
static void tu_tick(void)
{
    if (tu.on == TU_FINALE && tu_since(tu.party) > (int)TU_FINALE_MS)
        tu_leave();
    if (tu.on != TU_ON)
        return;
    if (tu_chapter()) {
        tu_tick_chapter();
        return;
    }
    bk.pinned = 0;                                   /* (HOME's card shows more than is unlocked) */
    if (ui.ask)
        ask_end(0);
    if (tu.step == TU_FOLLOW && bh_along() == (tu.count & 1) && tu.count < 2)
        tu.count++, tu.played = plat_ms() | 1u;
    if (tu.step != TU_SAVE && tu.step != TU_FOLLOW)
        bk.menu = 0;
    if (tu.step == TU_MUTE && ((tu.count == 0 && seq.mute & 1u) || (tu.count == 1 && !(seq.mute & 1u))))
        tu.count++;
    if (tu.step == TU_AGAIN && !tu.gone && undo.valid && undo.redo)
        tu.gone = 1, tu.count = 0;
    if (tu_party()) {
        tu.h = TU_DONE;
        return;
    }
    tu.party = 0;
    if (tu_rest()) {
        tu.h = TU_DONE;
        return;
    }
    tu.rest = 0;
    if (tu.step == TU_SAVE && ui.msg_no && (int32_t)(ui.msg_until - plat_ms()) > 0 &&
        (tu_said("NOT SAVED") || tu_said("CARD NEEDED"))) {
        const uint32_t until = ui.msg_until;         /* no use asking again: everything unlocked, and it says why */
        tu_leave();
        ui.msg_until = until;
        return;
    }
    tu.h = tu_next();
    if (tu.h.kind != TU_NONE)
        return;
    const int m = tu_mod();
    if (m >= 0 && tu_mods[m].first + tu.sub < tu_mods[m].end) {   /* a part of its lesson: the mushroom comes at the end */
        const int part = tu_mods[m].first + ++tu.sub;
        tu.count = 0;
        if (part < tu_mods[m].end) {
            tu.rest = plat_ms() | 1u;
            tu_low(part);
            return;
        }
    }
    if (m >= 0)
        tu_known |= (uint8_t)(1u << m);
    tu.sub = 0;
    tu.party = plat_ms() | 1u;                       /* a mushroom more */
    tu.count = 0;
    tu.played = 0;
    if (tu.step == TU_DRUM || (tu.step >= TU_HAT && tu.step != TU_CHORD && (tu.step < TU_SOUND || tu.step >= TU_SPACE)))
        bk_page(BK_OVERVIEW);                        /* (the way back out of a page is no lesson; the bass goes on in Harmony) */
    if (++tu.step >= TU_SOUND && tu.step <= TU_SPACE) {   /* dull, short, plain, dry: so that turning it up is heard */
        static const uint8_t low[4][2] = {{TP_CUT, 36}, {TP_R, 16}, {TP_E1, 0}, {TP_SEND2, 0}};
        proj.trk[4].par[low[tu.step - TU_SOUND][0]] = low[tu.step - TU_SOUND][1];
        engine_set_all(4);                           /* (no step for undo) */
    }
    if (tu.step == TU_SAVE && (tu.slot = (uint8_t)tu_empty_slot()) >= NPROJ)
        tu.step = TU_N;                              /* (no slot free: nothing to save over, so no such chapter) */
    if (tu.step >= TU_N) {
        bk_page(BK_OVERVIEW);
        tu.on = TU_FINALE;
        if (!playing()) {                            /* the child's own song */
            seq.song_on = 0;
            engine_transport(3);
        }
    }
}
