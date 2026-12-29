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
       TU_AGAIN, TU_MORE, TU_PAIR, TU_SOUND, TU_TAIL, TU_SHAPE, TU_SPACE, TU_DEEPER, TU_ENV, TU_LFO, TU_FX, TU_ARP, TU_MUTE,
       TU_SONG, TU_SAVE, TU_LIVE, TU_N,
       TU_RHYTHM, TU_HITS, TU_LEAN, TU_FILL, TU_KEEP, TU_END,     /* Groove's lesson: K1..K4, SEL, over */
       TU_WHICH, TU_MUCH, TU_THIS, TU_THAT, TU_FXKEEP, TU_FXEND,
       TU_SHAPED, TU_FAST, TU_HIGH, TU_LONG, TU_ARKEEP, TU_AREND,     /* FX's, ARP's: the same six */
       TU_SOFT, TU_FALL, TU_HOLD, TU_RING, TU_ENKEEP, TU_ENEND,
       TU_MOVED, TU_HARD, TU_QUICK, TU_FORM, TU_LFKEEP, TU_LFEND,     /* ENV's, LFO's */
       TU_IDEA, TU_LONGER, TU_NEW, TU_BEAT, TU_IDKEEP, TU_IDEND,   /* Melody's */
       TU_SONGS, TU_PLACE, TU_WAY, TU_JOIN, TU_SGKEEP, TU_SGEND,   /* Song's: another one, a part of it, another way, one more put in */
       TU_TENSE, TU_KINDS, TU_WHEN, TU_REST, TU_DROP, TU_LVEND,   /* Live's (SEL there is the drop) */
       TU_FURTHER, TU_TOOLS, TU_DPEND };                          /* the pages behind a page: SELECT, SEL's list */
enum { TU_NONE, TU_BTN, TU_KEY, TU_WHITE, TU_ENC, TU_HEAR };   /* TU_HEAR: nothing to press, it goes round once to be heard;
                                                     * with `of` it is a knob's: what was just turned to, the knob waits */
enum { TU_OFF, TU_ON, TU_FINALE };
#define TU_SKIP (1u << B_OCTDN | 1u << B_OCTUP | 1u << B_GLO | 1u << B_EDIT)
#define TU_PICKS 2                                   /* of a list so many clicks, each one heard before the next */
#define TU_PARTY_MS 1500u
#define TU_REST_MS 1000u                            /* inside a lesson: a tick, and the beat goes on */
#define TU_PAUSE_MS 2500u                           /* no more notes for so long: done? */
#define TU_BASSLINE 0x0449u                          /* the first bass: steps 1, 4, 7, 11, all of them the song's home */
#define TU_FINALE_MS 9000u
#define TU_SHOW_MS 8000u                            /* before the grid: one bar to hear and see, then quiet, so often */
#define TU_SHOWS 4u
typedef struct { uint8_t kind, id, hold, n, of; int8_t way; } tu_hint_t;   /* hold: HOME stays down; n of `of` are done; way: a knob
                                                     * with two ends, up (1) or down (-1) now, n where it stands */
static struct {
    uint8_t on, step, count, slot, gone;            /* gone: the first take is in the bin */
    uint8_t sub;                                    /* how far a module's lesson is, inside the big tutorial */
    uint8_t leg, keep;                              /* a knob's two ends (tu_sweep); the sound's own value meanwhile */
    uint32_t rest;                                  /* one part of it is done (plat_ms | 1) */
    uint32_t played;                                /* the last note recorded, or since when one listens (plat_ms | 1) */
    uint32_t block, kblock;                         /* pressed while locked: unseen until released */
    uint32_t party, nope;                           /* plat_ms | 1 */
    uint32_t slip;                                  /* HOME let go before the other key came (plat_ms | 1) */
    uint32_t show;                                  /* since when the bar is shown (plat_ms | 1) */
    uint8_t shown;                                  /* its beats heard so far */
    tu_hint_t h;
} tu;
/* the modules with a lesson: their step in the big tutorial, the lesson's own first and end, the module (its key is HOME
 * and that white key, counted from 1; ENV, LFO, ARP, FX: their own button), and how many of its knobs the big tutorial
 * shows: the others come in the module's own chapter, which then begins with them (tu_half) */
static const struct { uint8_t step, first, end, module, knobs; } tu_mods[] = {
    {TU_GROOVE, TU_RHYTHM, TU_END, 1, 4}, {TU_FX, TU_WHICH, TU_FXEND, 9, 4}, {TU_ARP, TU_SHAPED, TU_AREND, 8, 4},
    {TU_ENV, TU_SOFT, TU_ENEND, 6, 1}, {TU_LFO, TU_MOVED, TU_LFEND, 7, 2},
    {TU_MORE, TU_IDEA, TU_IDEND, 3, 1},             /* (Melody: only heard there, its chapter has all four) */
    {TU_SONG, TU_SONGS, TU_SGEND, 4, 1}, {TU_LIVE, TU_TENSE, TU_LVEND, 5, 1},
    {TU_N, TU_FURTHER, TU_DPEND, BKM_DEEP, 0}};      /* (no step of the big one: that has TU_DEEPER) */
enum { TU_NMODS = sizeof tu_mods / sizeof *tu_mods };
static uint16_t tu_known, tu_half;                    /* a bit each: that lesson has been given, given in part */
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

/* Melody's answer: HOME (no) is as good as SEL (yes), and both blink */
static int tu_either(void) { return tu_lesson() == TU_IDKEEP && ml_pending(); }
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
static int tu_bars(void) { return (int)(2400000u / clampi((int)proj.tempo_x10, 300, 3000)); }   /* a bar of four, in ms */
static tu_hint_t tu_say(int kind, int id, int hold, int n, int of)
{
    return (tu_hint_t){(uint8_t)kind, (uint8_t)id, (uint8_t)hold, (uint8_t)n, (uint8_t)of, 0};
}
#define TU_DONE tu_say(TU_NONE, 0, 0, 0, 0)
#define TU_TAP(b) tu_say(TU_BTN, b, 0, 0, 1)
#define TU_AT(k) tu_say(TU_KEY, k, 0, 0, 1)
#define TU_HOME(k) tu_say(TU_KEY, k, 1, 0, 1)
#define TU_LISTEN tu_say(TU_HEAR, 0, 0, 0, 0)
/* Nobody is hurried past what a knob does. It has two ends, and both are heard for a bar each before the next one comes:
 * up to the top, listen, down to the bottom, listen (tu.leg 0..3, 4 done). While one listens the knob waits. */
static int tu_part(void) { const int l = tu_lesson(); return l ? l : tu.step; }
static int tu_at(int *lo, int *hi)                   /* where the knob stands that is learnt now; a list: its place */
{
    const int step = tu_part(), fk = fx_kind(fx.v), strum = ar_kind(ar.v) == AR_STRUM;
    *lo = 0;
    *hi = 127;
    switch (step) {
    case TU_TEMPO: *lo = 80; *hi = 160; return proj.tempo_x10 / 10;   /* the turtle, the hare */
    case TU_SOUND: case TU_TAIL: case TU_SHAPE: case TU_SPACE: {
        const uint8_t *par = proj.trk[sel_trk()].par;
        const int p = bk_param(step - TU_SOUND);
        const tp_info_t *info = tp_info_par(p, par);
        *lo = step == TU_SOUND ? BK_DULL : info->lo;
        *hi = info->hi < 127 ? info->hi : 127;      /* (a release goes on for minutes after that) */
        return par[p];
    }
    case TU_HITS: *hi = BG_MORE - 1; return bg.set.more;
    case TU_LEAN: *hi = BG_SWING; return bg.set.swing;
    case TU_FILL: *hi = 3; return bg.set.fill;
    case TU_MUCH: *lo = 4; return fx.v[SL_MIX];
    case TU_THIS: case TU_THAT: {
        const int a = step == TU_THIS, j = a ? fx_kinds[fk].a : fx_kinds[fk].b;
        if (a && fx_kinds[fk].list) {
            *hi = fx_most(fk);
            return fx_place(fx_kinds[fk].list, fx.v[j]);
        }
        *hi = fk == FX_OWN && EFX[fx.v[SL_EF] % NEF].kind[!a] == EK_LIST ? 2 : a ? 127 : fx_kinds[fk].top;
        return fx.v[j];
    }
    case TU_FAST: *hi = strum ? 63 : AR_SPEEDS - 1; return strum ? 63 - ar.v[AV_SPEED] : ar_speed();
    case TU_HIGH: *lo = !strum; *hi = 4 - strum; return ar.v[strum ? AV_PAT : AV_RANGE];
    case TU_LONG: *lo = 8; return ar.v[AV_GATE];
    case TU_LONGER: case TU_NEW: case TU_BEAT:
        *lo = step == TU_LONGER ? ml_least() : 0;
        *hi = mel.kind ? ml_max(step - TU_IDEA) : 0;
        return ml_number(step - TU_IDEA);
    case TU_SOFT: case TU_FALL: case TU_HOLD: case TU_RING: case TU_HARD: case TU_QUICK: case TU_FORM: {
        const int k = step - (step < TU_MOVED ? TU_SOFT : TU_MOVED);
        *hi = mo_has(k) ? mo_top(k) : 0;
        *lo = step == TU_FALL ? MO_PLUCK : 0;
        return mo_at(k);
    }
    case TU_WHEN: case TU_REST: *hi = lv_top(step - TU_TENSE); return lv_at(step - TU_TENSE);
    default: *hi = 0; return 0;
    }
}
static int tu_heard(int ms)                          /* listened for so long: a stamp for the start, sixteenths of it till then */
{
    if (!tu.played)
        tu.played = plat_ms() | 1u;
    return clampi(tu_since(tu.played) * 16 / ms, 0, 16);
}
static int tu_ear(void)                              /* a bar, as long as an ear needs; a melody of two bars: both */
{
    if (tu_lesson() >= TU_SONGS && tu_lesson() <= TU_SGEND)   /* (two bars of a part, or of a song) */
        return 2 * tu_bars();
    if (tu_lesson() >= TU_IDEA && tu_lesson() <= TU_IDEND)                      /* (call and answer, the longest: half of it) */
        return clampi(tu_bars(), 1800, 4000) * clampi(mel.total, 2, 4);
    const int part = tu_part(), tune = (part >= TU_SOUND && part <= TU_SPACE) || part >= TU_WHICH;
    const int two = tune && !pat_none(sel_trk()) && tp_len(sel_tpat()) > 16;
    return clampi(tu_bars(), 1800, 4000) << two;
}
static tu_hint_t tu_sweep(int enc)
{
    int lo, hi;
    const int at = tu_at(&lo, &hi);
    if (hi <= lo)
        return TU_DONE;
    if ((!tu.leg && at >= hi) || (tu.leg == 2 && at <= lo))
        tu.leg++, tu.played = 0;
    if (tu.leg & 1) {
        const int n = tu_heard(tu_ear());
        if (n < 16) {
            tu_hint_t h = tu_say(TU_HEAR, enc, 0, tu.leg == 1 ? 16 : 0, 16);
            h.way = tu.leg == 1 ? 1 : -1;
            return h;
        }
        tu.leg++, tu.played = 0;
    }
    if (tu.leg >= 4)
        return TU_DONE;
    tu_hint_t h = tu_say(TU_ENC, enc, 0, clampi((at - lo) * 16 / (hi - lo), 0, 16), 16);
    h.way = tu.leg ? -1 : 1;
    return h;
}
/* one after the other out of a list, and each is heard for so long before the next click */
static tu_hint_t tu_pick(int enc, int most, int ms)
{
    if (tu.count && tu.played) {
        const int n = tu_heard(ms);
        if (n < 16)
            return tu_say(TU_HEAR, enc, 0, 16 * (clampi(tu.count, 1, most) - 1) + n, 16 * most);
        tu.played = 0;
    }
    return tu.count < most ? tu_say(TU_ENC, enc, 0, 16 * tu.count, 16 * most) : TU_DONE;
}
static int tu_picking(int step)                      /* (this step's knob is a list) */
{
    return step == TU_KIT || step == TU_CHORD || step == TU_RHYTHM || step == TU_WHICH || step == TU_SHAPED || step == TU_MOVED ||
           step == TU_IDEA || step == TU_SONGS || step == TU_WAY || step == TU_KINDS;
}
static int tu_waits(void) { return tu.h.kind == TU_HEAR && tu.h.of; }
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
    if (tu_since(tu.played) < 3 * tu_bars())         /* (three chords) */
        return TU_LISTEN;
    if (bh_pending())
        return bk.menu ? TU_TAP(B_HOME) : TU_TAP(B_SEL);
    return bk.menu == BK_DETAILS && bk.row ? tu_say(TU_ENC, EN_SELECT, 0, 0, 1) : TU_TAP(B_SEL);   /* (SEL opens the box, SEL picks its first) */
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
        return tu_since(tu.played) < clampi(ta_long(4, cur_pat(4)) + 1, 3, 9) * tu_bars() ? TU_LISTEN : TU_DONE;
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
    const int kind = fx_kind(fx.v);
    if (!playing() && home_filled(1u << BLACK_K[sel_trk()]))
        return TU_TAP(B_PLAY);                       /* (an empty track plays a few notes by itself: au_start) */
    if (step == TU_WHICH && (tu.count < TU_PICKS || tu.played))
        return tu_pick(EN_K1, TU_PICKS, tu_ear());
    if (!kind)
        return tu_say(TU_ENC, EN_K1, 0, 0, 1);
    if (step >= TU_FXEND)
        return TU_DONE;
    if (step == TU_FXKEEP)
        return fx_pending() ? TU_TAP(B_SEL) : TU_DONE;
    return step == TU_WHICH ? TU_DONE : tu_sweep(EN_K1 + step - TU_WHICH);
}
static tu_hint_t tu_next_arp(int step)
{
    if (!playing() && home_filled(1u << BLACK_K[sel_trk()]))
        return TU_TAP(B_PLAY);
    if (step == TU_SHAPED && (tu.count < TU_PICKS || tu.played))
        return tu_pick(EN_K1, TU_PICKS, tu_ear());
    if (!ar_kind(ar.v))
        return tu_say(TU_ENC, EN_K1, 0, 0, 1);
    if (step >= TU_AREND || !ar_has(step - TU_SHAPED < 4 ? step - TU_SHAPED : 0))
        return TU_DONE;
    if (step == TU_ARKEEP)
        return ar_pending() ? TU_TAP(B_SEL) : TU_DONE;
    return step == TU_SHAPED ? TU_DONE : tu_sweep(EN_K1 + step - TU_SHAPED);
}
static tu_hint_t tu_next_mo(int step)                /* ENV's and LFO's */
{
    const int lfo = step >= TU_MOVED, k = step - (lfo ? TU_MOVED : TU_SOFT);
    if (!playing() && home_filled(1u << BLACK_K[sel_trk()]))
        return TU_TAP(B_PLAY);
    if (step == TU_MOVED && (tu.count < TU_PICKS || tu.played))
        return tu_pick(EN_K1, TU_PICKS, tu_ear());
    if (lfo && !lf_kind(mo.v))
        return tu_say(TU_ENC, EN_K1, 0, 0, 1);
    if (k == 4)
        return mo_pending() ? TU_TAP(B_SEL) : TU_DONE;
    return k > 4 || step == TU_MOVED ? TU_DONE : tu_sweep(EN_K1 + k);
}
static int tu_song_place(void)                       /* the place that is shown: the third, or the last there is */
{
    return clampi(so_n() - 1, 0, 2);
}
static tu_hint_t tu_next_song(int step)
{
    if (!playing())
        return TU_TAP(B_PLAY);
    if (!so_loop())                                  /* (every track silenced: nothing to make a song of) */
        return TU_DONE;
    if (!tu_chapter() && step == TU_SONGS) {         /* the parts one after the other, once through */
        if (!so_n())
            return tu_say(TU_ENC, EN_K1, 0, 0, 1);
        return tu_heard(6 * tu_bars()) < 16 ? TU_LISTEN : TU_DONE;
    }
    if (step == TU_SONGS && (tu.count < TU_PICKS || tu.played))
        return tu_pick(EN_K1, TU_PICKS, tu_ear());
    if (!so_n())
        return tu_say(TU_ENC, EN_K1, 0, 0, 1);
    if (step == TU_PLACE || step == TU_JOIN) {       /* its key; the star held down, and that key with it. Then hear it */
        if (so.put)
            return tu_heard(tu_ear()) < 16 ? TU_LISTEN : TU_DONE;
        tu.played = 0;
        return step == TU_PLACE || so.held ? TU_AT(WHITE_K[8 + tu_song_place()]) : TU_AT(WHITE_K[SK_CLIMAX]);
    }
    if (step == TU_WAY) {
        so.touch = plat_ms() | 1u;                   /* (it stays the one, however long that takes) */
        so.edit = (uint8_t)clampi(so.edit, 0, so_n() - 1);
        return tu_pick(EN_K2, TU_PICKS, tu_ear());
    }
    return step == TU_SGKEEP && so_pending() ? TU_TAP(B_SEL) : TU_DONE;
}
static tu_hint_t tu_next_live(int step)              /* tighter and tighter, hear it, and let it fall */
{
    if (step >= TU_LVEND)
        return TU_DONE;
    if (!playing())
        return TU_TAP(B_PLAY);
    if (step == TU_DROP && lv.fell)                  /* (all by itself it is the end of the big tutorial) */
        return tu_chapter() && lv_boom() ? TU_LISTEN : TU_DONE;
    if (seq.lv_arm)
        return TU_LISTEN;
    if (step == TU_TENSE ? !tu.leg : seq.lv_tense < 40) {
        if (step == TU_TENSE && seq.lv_tense >= 96)
            tu.leg = 1, tu.played = 0;
        else {
            tu_hint_t h = tu_say(TU_ENC, EN_K1, 0, seq.lv_tense * 16 / 100, 16);
            h.way = 1;
            return h;
        }
    }
    if (step == TU_KINDS)
        return tu_pick(EN_K2, LV_KINDS - 1, tu_ear());
    if (step == TU_DROP)
        return TU_TAP(B_SEL);
    if (step != TU_TENSE && !tu.leg) {               /* how far ahead, how long a silence: the drop at the end lets it be heard */
        int lo, hi;
        const int at = tu_at(&lo, &hi);
        if (at < hi) {
            tu_hint_t h = tu_say(TU_ENC, EN_K1 + step - TU_TENSE, 0, at * 16 / hi, 16);
            h.way = 1;
            return h;
        }
        tu.leg = 1, tu.played = 0;
    }
    if (tu_heard(tu_bars()) < 16) {
        tu_hint_t h = tu_say(TU_HEAR, EN_K1 + step - TU_TENSE, 0, 16, 16);
        h.way = 1;
        return h;
    }
    return TU_DONE;
}
static tu_hint_t tu_next_ml(int step)                /* Melody's */
{
    if (!mel.kind)                                    /* (dropped: that is an answer too. In its chapter: another one) */
        return tu_chapter() && step < TU_IDKEEP ? tu_say(TU_ENC, EN_K1, 0, 0, 1) : TU_DONE;
    if (!playing())
        return TU_TAP(B_PLAY);
    if (step == TU_IDEA && !tu_chapter())            /* what was played and how it goes on, once through */
        return tu_heard(clampi(mel.total + 1, 2, 9) * tu_bars()) < 16 ? TU_LISTEN : TU_DONE;
    if (step == TU_IDEA)
        return tu_pick(EN_K1, TU_PICKS, tu_ear());
    return step == TU_IDKEEP ? TU_TAP(B_SEL) : step > TU_IDKEEP ? TU_DONE : tu_sweep(EN_K1 + step - TU_IDEA);
}
/* behind a page there is more: SELECT to the right twice, HOME is the way back. Nothing is changed by it. */
enum { TU_DEEP_CLICKS = 2 };
static tu_hint_t tu_deeper(void)
{
    const int at = dp_deep() ? dp.at + 1 : 0;
    if (sel_trk() != 4)
        return TU_HOME(BLACK_K[4]);
    if (at >= TU_DEEP_CLICKS)
        tu.count = 1;
    if (tu.count)
        return dp_deep() ? TU_TAP(B_HOME) : TU_DONE;
    if (!dp_deep() && (bk.module || bk.page != BK_SOUND))
        return TU_TAP(B_EDIT);
    return tu_say(TU_ENC, EN_SELECT, 0, 16 * at / TU_DEEP_CLICKS, 16);
}
static tu_hint_t tu_next_dp(int step)                /* one page more; then SEL opens what else there is, and that is it */
{
    if (step == TU_FURTHER)
        return dp.at || dp_count() < 2 ? TU_DONE : tu_say(TU_ENC, EN_SELECT, 0, 0, 1);
    return step == TU_TOOLS && !lst.open ? TU_TAP(B_SEL) : TU_DONE;
}
static tu_hint_t tu_next_lesson(void)
{
    if (tu_lesson() >= TU_FURTHER)
        return tu_next_dp(tu_lesson());
    if (tu_lesson() >= TU_TENSE)
        return tu_next_live(tu_lesson());
    if (tu_lesson() >= TU_SONGS)
        return tu_next_song(tu_lesson());
    if (tu_lesson() >= TU_IDEA)
        return tu_next_ml(tu_lesson());
    if (tu_lesson() >= TU_SOFT)
        return tu_next_mo(tu_lesson());
    if (tu_lesson() >= TU_SHAPED)
        return tu_next_arp(tu_lesson());
    if (tu_lesson() >= TU_WHICH)
        return tu_next_fx(tu_lesson());
    const int step = tu_lesson();
    if (!playing())
        return TU_TAP(B_PLAY);
    if (step == TU_RHYTHM && (tu.count < TU_PICKS || tu.played))
        return tu_pick(EN_K1, TU_PICKS, tu_ear());
    if (bg.set.rhythm < 0)                           /* (one's own beat: a ready one first) */
        return tu_say(TU_ENC, EN_K1, 0, 0, 1);
    if (step >= TU_END)
        return TU_DONE;
    if (step == TU_KEEP)
        return bg_pending() ? TU_TAP(B_SEL) : TU_DONE;
    return step == TU_RHYTHM ? TU_DONE : tu_sweep(EN_K1 + step - TU_RHYTHM);
}
static tu_hint_t tu_next(void)
{
    const int step = tu.step;
    if (tu_chapter())
        return tu_next_lesson();
    if (seq_writing() && step != TU_TUNE && step != TU_AGAIN && step != TU_PAIR)
        return TU_TAP(B_REC);
    if (!playing() && (step == TU_KIT || step == TU_TEMPO || step == TU_CHORD || step == TU_FOLLOW || (step >= TU_SOUND && step <= TU_SONG) || step == TU_LIVE))
        return TU_TAP(B_PLAY);                       /* (what these do can only be heard while it plays) */
    const int m = tu_mod();
    if (m >= 0) {                                    /* a module: its key, then its lesson */
        if (tu_mods[m].first + tu.sub >= tu_mods[m].end)
            return TU_DONE;
        if (step == TU_MORE && !tu_lesson()) {
            if (sel_trk() != 4)
                return TU_HOME(BLACK_K[4]);
            if (tu.sub || ml_read())                 /* (both undone, nothing there to answer; or it was left: on it goes) */
                return TU_DONE;
        }
        return tu_lesson() ? tu_next_lesson() : tu_mods[m].module > 5 ? TU_TAP(bk_buttons[tu_mods[m].module - 6])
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
    case TU_KIT: return tu_pick(EN_PRESET, 3, tu_ear());
    case TU_TEMPO:
        if (bk.module || bk.page != BK_OVERVIEW)
            return TU_TAP(B_HOME);
        return tu_sweep(EN_K1);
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
        /* the four chords there are go round once, then twice another four: what changed is heard from its first to its last */
        if (!tu.count && !tu.leg) {
            if (tu_heard(4 * tu_bars()) < 16)
                return TU_LISTEN;
            tu.leg = 1, tu.played = 0;
        }
        const tu_hint_t h = tu_pick(EN_K2, TU_PICKS, 9 * tu_bars() / 2);
        return h.kind == TU_NONE ? TU_TAP(B_SEL) : h;
    case TU_SOUND: case TU_TAIL: case TU_SHAPE: case TU_SPACE:   /* K1..K4 on the melody, each from low (tu_tick) */
        if (sel_trk() != 4)
            return TU_HOME(BLACK_K[4]);
        if (bk.module || bk.page != BK_SOUND)
            return TU_TAP(B_EDIT);
        return tu_sweep(EN_K1 + step - TU_SOUND);
    case TU_DEEPER: return tu_deeper();
    case TU_MUTE:                                    /* the drums off, and on again */
        if (tu.count == 2)
            return TU_DONE;
        if (tu.count && tu_heard(tu_ear()) < 16)    /* (a bar without them) */
            return TU_LISTEN;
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
                       (tu.step > TU_ENV && bk.module > 5 && !tu_lesson() && bk_pending()) || (tu.step > TU_MORE && ml_pending());
    case B_ENV: return tu.step > TU_ENV && tu.step < TU_SAVE;
    case B_LFO: return tu.step > TU_LFO && tu.step < TU_SAVE;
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
    case BK_PLAY: return tu.step > TU_DRUM && bk_free(sel_trk(), k);
    case BK_STEPS: return tu.step > TU_HAT && tu.step != TU_BASS;
    case BK_MUTES: return tu.step > TU_MUTE;
    case BK_DEGREES: return w >= 0;
    case BK_PARTS: return 0;
    case BK_HOME:
        if (b >= 0)
            return b < (tu.step > TU_TUNE ? NTRK : tu.step > TU_BASS ? 2 : 0);
        return (w == 0 && tu.step > TU_GROOVE) || (w == 1 && tu.step > TU_CHORD) || (w == 2 && tu.step > TU_MORE);
    default: return 0;
    }
}
static int tu_lit_key(int k) { return tu_free_key(k) && (bk_mode() != BK_PLAY || bk_fits(sel_trk(), k)); }   /* (and it goes with the chord) */
static int tu_free_enc(int i)
{
    if (tu_lesson()) {
        const int line = tu_line(tu_lesson()), k = i - EN_K1, m = bk.module;
        if (m == BKM_DEEP)
            return i == EN_SELECT;                   /* (on and back; what a knob does there is heard after it) */
        if (k > 0 && !tu_chapter() && k >= tu_mods[line].knobs)
            return 0;                                /* (its own chapter's) */
        return !k || (k > 0 && k <= tu_lesson() - tu_mods[line].first &&
                      (m == 3 ? mel.kind != ML_NONE : m == 5 || m == 4 ? m == 5 || so_n() : m == 9 ? fx_kind(fx.v) != FX_NONE : m == 8 ? ar_kind(ar.v) != AR_NONE :
                       m == 7 ? lf_kind(mo.v) != LF_NONE : m == 6 || bg.set.rhythm >= 0));
    }
    if (i == EN_PRESET)
        return tu.step > TU_KIT;
    if (i < EN_K1)
        return 0;
    if (bk.module)
        return bk.module == 3 ? tu.step > TU_MORE : bk.module == 6 ? tu.step > TU_ENV && i == EN_K1 : bk.module == 7 ? tu.step > TU_LFO && i <= EN_K2 :
               bk.module == 1 ? tu.step > TU_GROOVE : bk.module == 9 ? tu.step > TU_FX : bk.module == 8 ? tu.step > TU_ARP : bk.module == 2 && tu.step > TU_CHORD && i != EN_K4;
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
    if (tu_lesson() == TU_JOIN && k == WHITE_K[SK_CLIMAX])   /* (held, let go, once more) */
        return 1;
    if (tu.h.kind == TU_WHITE && !(ui.btn & HOME_BIT) && bk_mode() == BK_PLAY && bk_free(sel_trk(), k))
        return 1;
    return tu_free_key(k);
}
static int tu_enc_ok(int i)
{
    if (!tu.on)
        return 1;
    if (tu.on == TU_FINALE || (ui.btn & HOME_BIT) || tu_waits())
        return 0;
    return (tu.h.kind == TU_ENC && tu.h.id == i) || tu_free_enc(i);
}
static void tu_low(int step);
static void tu_enc_done(int i)
{
    if (tu.on != TU_ON || tu_party() || tu_rest())
        return;
    const int step = tu_part();
    if (step == TU_IDEA && !tu_chapter())
        tu.played = 0;                               /* (another answer: from the start) */
    if (tu_lesson() && bk.module != 6 && i == EN_K1 && !tu_picking(step) && !tu.leg)
        tu_low(step);                                /* (another one of them after all: this knob still starts low) */
    if (tu.h.kind == TU_ENC && tu.h.id == i && tu_picking(step)) {
        tu.count = (uint8_t)clampi(tu.count + 1, 0, 200);
        tu.played = plat_ms() | 1u;
    }
}
/* both ends heard: back to where it sounds good (the sound its own, a module what it begins with) */
static void tu_settle(void)
{
    const int step = tu_part(), k = tu_lesson() ? step - tu_mods[tu_line(step)].first : step - TU_SOUND;
    if (tu.leg >= 4) {
        if (step == TU_TEMPO)
            set_tempo_x10(1200);
        else if (!tu_lesson())
            set_tp(sel_trk(), bk_param(k), tu.keep);
        else if (bk.module == 3)
            ml_change(k, 0, 1);
        else if (bk.module == 9)
            fx_change(k, 0, 1);
        else if (bk.module == 8)
            ar_change(k, 0, 1);
        else if (bk.module > 5)
            mo_settle(k);
        else if (bk.module == 4)
            so_change(k, 0, 1);
        else
            bg_change(k, 1, step != TU_FILL);        /* (one fill now and then) */
    }
    tu.leg = tu.count = 0;
    tu.played = 0;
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
    tu_known = tu_half = 0;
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
    int line = 0;
    while (line < TU_NMODS - 1 && tu_mods[line].module != bk.module)
        line++;
    const int kind = lf_kind(mo.was), rest = tu_half >> line & 1u && (line == 3 || line == 7 || (line == 6 && so_had()) || (line == 4 && kind != LF_NONE && kind != LF_OWN));
    if (tu.on || tu_known >> line & 1u || 
        ui.held ||                                       /* (a step held: not now) */
        (line > 6 ? 0 : line == 6 ? so_had() && !rest : line == 5 ? !mel.kind : line == 4 ? kind != LF_NONE && !rest : line == 3 ? 0 : line == 2 ? ar_kind(ar.was) != AR_NONE : line ? fx_kind(fx.was) != FX_NONE : bg.was.rhythm >= 0))
        return;
    const uint32_t block = tu.block, kblock = tu.kblock;
    memset(&tu, 0, sizeof tu);
    tu.block = block;
    tu.kblock = kblock;
    tu.slot = NPROJ;
    tu.on = TU_ON;
    tu.step = tu_mods[line].first;
    if (rest) {                                      /* (the first of its knobs are known from the big tutorial) */
        tu.step += tu_mods[line].knobs;
        tu_low(tu.step);
    }
    tu_known |= (uint16_t)(1u << line);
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
    bk_exit();                                       /* (what is being tried in a pattern: out of it first) */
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
            if (was & HOME_BIT && !(b & HOME_BIT) && tu.h.hold && !bk.used)
                tu.slip = tu.nope = now;             /* let go too early: it has to stay down */
            if (b & HOME_BIT)
                tu.slip = 0;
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
    if (step >= TU_TENSE) {
        if (step == TU_KINDS && seq.lv_tense < 76 && playing())
            seq.lv_tense = 76, lv.learnt = 1;        /* (tight enough to hear how) */
        if (step == TU_WHEN)
            lv.ahead = 0;
        if (step == TU_REST)
            seq.lv_rest = 0;
        return;
    }
    if (step >= TU_SONGS) {
        so.put = 0;
        if (step == TU_WAY)                          /* (K2 is about the part just chosen) */
            so_work(seq.sg_at < so_n() ? seq.sg_at : 0, 0);
        return;
    }
    if (step >= TU_IDEA) {
        ml_low(step - TU_IDEA);
        return;
    }
    if (step >= TU_SOFT) {
        const int k = step - (step < TU_MOVED ? TU_SOFT : TU_MOVED);
        if (k < 4)
            mo_low(k);
        return;
    }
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
static void tu_look(void)                            /* what comes next */
{
    tu.h = tu_next();
    if (tu.played && tu.h.kind == TU_BTN && tu.h.id == B_PLAY)   /* (stopped: what there was to hear starts again with PLAY) */
        tu.played = plat_ms() | 1u;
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
    tu_look();
    if (tu.h.kind != TU_NONE)
        return;
    tu_settle();
    tu.party = plat_ms() | 1u;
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
        tu.count++, tu.played = 0;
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
    tu_look();
    if (tu.h.kind != TU_NONE)
        return;
    tu_settle();
    const int m = tu_mod();
    if (m >= 0 && tu_mods[m].first + tu.sub < tu_mods[m].end) {   /* a part of its lesson: the mushroom comes at the end */
        tu.sub = tu.sub + 1 == tu_mods[m].knobs ? 4 : tu.sub + 1;   /* (after the last knob shown here: SEL) */
        const int part = tu_mods[m].first + tu.sub;
        if (part < tu_mods[m].end) {
            tu.rest = plat_ms() | 1u;
            tu_low(part);
            return;
        }
    }
    if (m >= 0 && tu_mods[m].knobs < 4)
        tu_half |= (uint16_t)(1u << m);
    else if (m >= 0)
        tu_known |= (uint16_t)(1u << m);
    tu.sub = 0;
    tu.party = plat_ms() | 1u;                       /* a mushroom more */
    if (tu.step == TU_DRUM || (tu.step >= TU_HAT && tu.step != TU_CHORD && (tu.step < TU_SOUND || tu.step >= TU_DEEPER)))
        bk_page(BK_OVERVIEW);                        /* (the way back out of a page is no lesson; the bass goes on in Harmony) */
    if (++tu.step >= TU_SOUND && tu.step <= TU_SPACE) {   /* dull, short, plain, dry: so that turning it up is heard */
        static const uint8_t low[4] = {36, 16, 0, 0};
        const int k = tu.step - TU_SOUND, t = sel_trk(), p = bk_param(k);
        tu.keep = proj.trk[t].par[p];
        proj.trk[t].par[p] = (uint8_t)clampi(low[k], tp_info_par(p, proj.trk[t].par)->lo, 127);
        engine_set_all(t);                           /* (no step for undo) */
    }
    if (tu.step == TU_SAVE && (tu.slot = (uint8_t)tu_empty_slot()) >= NPROJ)
        tu.step = TU_LIVE;                           /* (no slot free: nothing to save over, so no such chapter) */
    if (tu.step >= TU_N) {                           /* (everything is back on the one: that is the party) */
        bk_page(BK_OVERVIEW);
        tu.on = TU_FINALE;
        if (!playing()) {                            /* the child's own song */
            seq.song_on = 0;
            engine_transport(3);
        }
    }
}
