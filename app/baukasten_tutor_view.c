// SPDX-License-Identifier: MPL-2.0
/* The tutorial's screen (baukasten_tutor.c). No words: the only letters are those printed on the FM-1's own buttons and
 * knobs, drawn as they look there. Top: a mushroom for each thing learnt. Middle: the control, big, and a hand that shows
 * what to do. Bottom: the whole FM-1 with that control lit where it really is. */
enum { TU_MAP_Y = 128, TU_MID = 80 };

/* ---- what it is for: small pictures at the left */
static void tu_picture(int step, int x, int y)
{
    const int hop = step == TU_SAVE && tu_down() ? 3 : 0;   /* (still: only what to press moves) */
    switch (step) {
    case TU_DRUM: case TU_KICK: case TU_SNARE: case TU_HAT:
        sg_kit(step == TU_SNARE ? 1 : step == TU_HAT ? 2 : step == TU_DRUM ? clampi(tu.count, 0, 2) : 0, x, y - hop, 2, BK_INK);
        break;
    case TU_KIT:                                     /* another drum, and another */
        sg_kit((int)(tu_ph / 5u) % 3, x, y - 14, 2, cap_ink[(tu_ph / 5u) % 4u]);
        sg_kit((int)(tu_ph / 5u + 1) % 3, x, y + 16, 2, cap_ink[(tu_ph / 5u + 1) % 4u]);
        break;
    case TU_BASS:                                    /* low: one big one */
        tu_shroom(x, y + 20 - hop, 22, TU_PINK, TU_CREAM);
        break;
    case TU_PAIR:                                    /* two pages, the one that is meant */
        for (int i = 0; i < 2; i++) {
            const int on = bk_pair(4) || i == (tu.count || cur_pat(4) == 1);
            cv_round(x - 24 + 26 * i, y - 14, 22, 34, 2, on ? TU_PINK : BK_EDGE);
            for (int j = 0; j <= i; j++)
                tu_oval(x - 13 + 26 * i + 8 * j - 4 * i, y + 3, 3, 3, 0, on ? BK_BLACK : BK_MID);
        }
        break;
    case TU_AGAIN:                                   /* into the bin with it */
        tu_shroom(x, y - 16 + (int)(tu_ph % 8u) * 3, 9, TU_PINK, TU_CREAM);
        cv_rect(x - 13, y + 8, 27, 24, BK_BG);
        for (int i = 0; i < 20; i++)
            cv_rect(x - 12 + i / 7, y + 10 + i, 25 - i / 7 * 2, 1, i % 20 > 17 || i < 2 ? BK_INK : BK_MID);
        for (int i = 0; i < 3; i++)
            cv_rect(x - 6 + 6 * i, y + 14, 2, 12, BK_BG);
        cv_rect(x - 15, y + 7, 31, 3, BK_INK);
        break;
    case TU_MORE:                                    /* mine, and how it goes on */
        ml_icon(x, y, 4, tu_ph & 8u ? TU_PINK : TU_PINK_DIM, BK_INK);
        break;
    case TU_GROOVE:                                  /* a beat, ready made: it runs */
        for (int r = 0; r < 3; r++)
            for (int i = 0; i < 4; i++) {
                static const uint8_t on[3] = {5, 15, 10};
                const int lit = i == (int)(tu_ph / 4u);
                cv_round(x - 22 + 12 * i, y - 14 + 12 * r, 10, 10, 2, !(on[r] >> i & 1) ? BK_WELL : lit ? BK_INK : TU_PINK);
            }
        break;
    case TU_ENV:                                     /* the same note, all at once and little by little */
        mo_hill(x - 25, y - 16, 56, 36, (const uint8_t[4]){(uint8_t)(4 + (int)(tu_ph < 8u ? tu_ph : 15u - tu_ph) * 14), 60, 80, 70}, 0);
        break;
    case TU_LFO: {                                   /* it moves by itself */
        static const int8_t at[8] = {0, 8, 11, 8, 0, -8, -11, -8};
        lf_glyph(1 + (int)(tu_now / 1600u % LF_LOUD), x, y + at[tu_ph / 2u], 2, TU_PINK);
        cv_rect(x - 26, y - 24, 53, 3, BK_MID);
        cv_rect(x - 26, y + 22, 53, 3, BK_MID);
        break;
    }
    case TU_SONG:                                    /* low, high, low, high */
        for (int i = 0; i < 4; i++) {
            const int h = i & 1 ? 44 : 16, on = i == (int)(tu_ph / 4u);
            cv_round(x - 27 + 14 * i, y + 26 - h, 12, h, 2, on ? BK_LIGHT : TU_PINK);
        }
        break;
    case TU_LIVE:                                    /* down onto the one */
        sg_drop(x, y + (tu_ph < 8u ? -12 + (int)tu_ph * 2 : 4), 4, tu_ph < 8u ? BK_MID : TU_PINK);
        break;
    case TU_ARP:                                     /* one key, and its notes run */
        ar_glyph(1 + (int)(tu_now / 800u % (AR_N - 1)), x, y, 3, cap_ink[tu_now / 800u & 3u]);
        break;
    case TU_FX:                                      /* one after the other: what a sound can become */
        fx_glyph(1 + (int)(tu_now / 800u % (FX_N - 1)), x, y, 3, cap_ink[tu_now / 800u & 3u]);
        break;
    case TU_CHORD:                                   /* three at once */
        for (int i = 0; i < 3; i++) {                /* (Harmony's sign, as on its key) */
            const int a = i < 2 ? x - 13 + 26 * i : x, b = y + (i < 2 ? 17 : -5);
            tu_oval(a, b, 11, 11, 0, TU_PINK);
            tu_oval(a, b, 5, 5, 0, BK_BG);
        }
        break;
    case TU_TUNE:                                    /* one after the other, up */
        for (int i = 0; i < 3; i++)
            tu_shroom(x - 15 + 15 * i, y + 20 - 11 * i - ((int)(tu_ph / 3u) % 3 == i ? 5 : 0), 7, TU_PINK, TU_CREAM);
        break;
    case TU_SOUND:                                   /* the sound's own hill, as open as it is */
        for (int i = 0, edge = 8 + proj.trk[sel_trk()].par[TP_CUT] * 66 / 127; i < 88; i++) {
            const int tall = i < edge ? 52 : 52 - 4 * (i - edge);
            if (tall > 0)
                cv_rect(6 + i, 104 - tall, 1, tall, i < edge ? cap_ink[0] : RGB(60,110,150));
        }
        break;
    case TU_TAIL:                                    /* struck, and how long it rings on */
        for (int i = 0, len = 6 + proj.trk[sel_trk()].par[TP_R] * 74 / 127; i < 88; i++) {
            const int tall = i < 8 ? 8 + 6 * i : 52 - 52 * (i - 8) / len;
            if (tall > 0)
                cv_rect(6 + i, 104 - tall, 1, tall, cap_ink[1]);
        }
        break;
    case TU_SHAPE:                                   /* the wave: round and soft, then jagged */
        for (int i = 0, q = proj.trk[sel_trk()].par[TP_E1] / 8, was = 0; i < 88; i++) {
            const int j = i % 44 - 22, a = j < 0 ? j + 22 : j;   /* a hill of 22, a dale of 22 */
            const int soft = 20 * 4 * a * (22 - a) / (22 * 22), edge = 26 * a / 22, h = (soft * (16 - q) + edge * q) / 16;
            const int at = 78 + (j < 0 ? -h : h), top = i && was < at ? was : at, end = i && was > at ? was : at;
            cv_rect(6 + i, top - 2, 1, end - top + 5, cap_ink[2]);
            was = at;
        }
        break;
    case TU_SPACE:                                   /* the same mushroom in a bigger and bigger cave */
        for (int i = 0, q = proj.trk[sel_trk()].par[TP_SEND2]; i < 3; i++) {
            const int r = 16 + 6 * i + q * (8 + 4 * i) / 127;
            for (int a = -r; a <= r; a++) {
                const int hgt = (int)f_sqrt1((float)(r * r - a * a) + 1.0f);
                if (hgt < 78)
                    cv_rect(49 + a, 104 - hgt, 1, 3, i * 40 <= q ? cap_ink[3] : TU_OFFC);
            }
        }
        tu_shroom(49, 106, 9, TU_PINK, TU_CREAM);
        break;
    case TU_TEMPO:
        tu_turtle(x - 2, y + 24);
        tu_hare(x, y - 8 - (playing() && !(seq.bar16 & 2u) ? 5 : 0));   /* it hops in time */
        break;
    case TU_MUTE:
        sg_kit(0, x, y - (tu.count ? 0 : 16), 2, tu.count ? BK_INK : BK_MID);   /* what comes next: silent, or heard again */
        if (!tu.count)
            sg_silent(x, y + 19, 2, BK_INK);
        else
            for (int i = 0; i < 2 && tu_down(); i++) {
                cv_linef(x - 16 - 5 * i, y - 7 - 3 * i, x - 16 - 5 * i, y + 7 + 3 * i, BK_INK, 2.0f);
                cv_linef(x + 16 + 5 * i, y - 7 - 3 * i, x + 16 + 5 * i, y + 7 + 3 * i, BK_INK, 2.0f);
            }
        break;
    default:                                         /* a mushroom into its box */
        tu_shroom(x, y - 4 + hop * 2, 10, TU_PINK, TU_CREAM);
        cv_rect(x - 18, y + 6, 4, 20, BK_INK);
        cv_rect(x + 15, y + 6, 4, 20, BK_INK);
        cv_rect(x - 18, y + 24, 37, 4, BK_INK);
        sg_arrow(x + 34, y + 12, 2, BK_INK);
    }
}

/* the pages one behind the other, the one that is open in front; the dashes as they are under the header, and what its knobs are */
static void tu_pages(int x, int y)
{
    const int at = dp_deep() ? dp.at + 1 : 0;
    for (int i = 3; i >= 0; i--) {
        cv_round(x - 24 + 7 * i, y - 22 - 5 * i, 44, 38, 3, LS_BED);
        cv_round(x - 23 + 7 * i, y - 21 - 5 * i, 42, 36, 3, i ? BK_EDGE : TU_PINK);
    }
    if (at) {
        knob_t k[4];
        dp_knobs(k);
        for (int i = 0; i < 4; i++)
            if (k[i].name && k[i].name[0] && k[i].name[0] != '-')
                cv_round(x - 19 + 9 * i, y + 8 - 24 * clampi(k[i].num, 0, k[i].max) / (k[i].max > 0 ? k[i].max : 1), 7, 5, 1, BK_BLACK);
    } else
        sg_role(sg_role_of(sel_trk()), x - 2, y - 3, 24, BK_BLACK, TU_PINK);
    for (int i = 0; i < 5; i++)
        cv_rect(x - 24 + 13 * i, y + 22, 10, 4, i == at ? TU_PINK : LS_LIP);
}
static int tu_turns(const tu_hint_t *h) { return h->kind == TU_ENC || (h->kind == TU_HEAR && h->of); }   /* a knob, turned or heard */
static void tu_word(int x, int y, const char *s) { text_c(x, y, &FONT_XS, s, BK_LIGHT); }
/* ---- Groove's chapter */
static void tu_beat_now(int x, int y, uint16_t c)    /* the bar that plays, 92 x 74: what a knob adds or moves is seen in it */
{
    const bg_set_t *s = &bg.set;
    int now;
    const int fill = bg_bar_shown(&now), from = bg_fills[s->rhythm < 0 ? 1 : bg_styles[s->rhythm].fill].at;
    unsigned used = 0;
    if (s->rhythm >= 0)
        for (int k = 0; k < BG_LAYERS; k++)
            if (bg_styles[s->rhythm].layer[k].hits)
                used |= 1u << bg_styles[s->rhythm].layer[k].sound;
    const int rows = clampi(__builtin_popcount(used), 1, 6), high = 66 / rows;
    round_box(x, y, 92, 74, 2, BK_WELL);
    for (int i = 0; i < 16; i++) {
        const step_t st = bg_step(s, i, fill, bg_pat());
        const int late = i & 1 ? s->swing / 16 : 0, extra = fill && i >= from;
        const unsigned m = kit_mask(&st);
        const int cx = x + 6 + 5 * i + late;
        if (i == now)
            cv_rect(cx - 1, y + 3, 5, 68, BK_EDGE);
        if (extra)                                   /* the fill: four voices of its own */
            for (int r = 0, d = 0; d < NDRUM; d++) {
                if (m >> d & 1u && r < 4)
                    cv_rect(cx, y + 8 + 16 * r++, 4, 12, cap_ink[3]);
            }
        else {
            unsigned u = used;
            for (int r = 0; r < 6 && u; r++, u &= u - 1)
                if (m >> __builtin_ctz(u) & 1u)
                    cv_rect(cx, y + 5 + high * r, 4, high - 3, i == now ? BK_LIGHT : c);
        }
    }
}
static void tu_beside(void)                          /* right of a module's picture: done, or the knob, or the button */
{
    const tu_hint_t *h = &tu.h;
    if (tu_rest())
        sg_tick(162, 86, 26, TU_GREEN);
    else if (tu_turns(h))
        tu_knob(146, 87, h);
    else {
        tu_button(146, 72, h->id, tu_down());
        tu_poke(146, 96);
        if (h->id != B_PLAY)
            sg_tick(212, 84, 14, TU_GREEN);
    }
}
/* ---- ENV's and LFO's: the knob's sign as on its tile, and below it what it does to the note */
static void tu_middle_mo(void)
{
    const int step = tu_lesson() - tu_rest(), lfo = mo_lfo(), k = step - (lfo ? TU_MOVED : TU_SOFT), kind = lf_kind(mo.v);
    const uint16_t c = cap_ink[clampi(k, 0, 4) & 3];
    if (lfo)
        lf_row(kind, 37);
    if (lfo && (!k || !kind))
        lf_glyph(kind, 50, 88, 4, kind ? TU_PINK : TU_OFFC);
    else if (lfo) {
        if (k < 4)
            mo_sign(k, 50, 64, c);
        lf_wave(4, k < 4 ? 79 : 53, 94, k < 4 ? 46 : 72, c);
    } else {
        if (k < 4)
            mo_sign(k, 50, 40, c);
        mo_env(4, k < 4 ? 55 : 41, 94, k < 4 ? 70 : 84);
    }
    tu_beside();
}
/* ---- FX's: the effects there are, what the chosen one does, the knob */
static void tu_middle_fx(void)
{
    const tu_hint_t *h = &tu.h;
    const int down = tu_down(), kind = fx_kind(fx.v), step = tu_lesson() - tu_rest();
    fx_row(kind, 37);
    if (h->kind == TU_BTN && h->id == B_PLAY) {
        fx_glyph(FX_SWIRL, 50, 86, 4, TU_PINK);
        tu_button(146, 72, h->id, down);
        tu_poke(146, 96);
        return;
    }
    if (step == TU_WHICH || !kind)
        fx_glyph(kind, 50, 88, 4, kind ? TU_PINK : TU_OFFC);
    else
        fx_wave(4, 53, 94, 72, cap_ink[step < TU_FXKEEP ? step - TU_WHICH : 0]);
    tu_beside();
}
static void tu_middle_arp(void)                      /* ARP's, the same */
{
    const tu_hint_t *h = &tu.h;
    const int down = tu_down(), kind = ar_kind(ar.v), step = tu_lesson() - tu_rest();
    ar_row(kind, 37);
    if (h->kind == TU_BTN && h->id == B_PLAY) {
        ar_glyph(AR_UP, 50, 86, 4, TU_PINK);
        tu_button(146, 72, h->id, down);
        tu_poke(146, 96);
        return;
    }
    if (step == TU_SHAPED || !kind)
        ar_glyph(kind, 50, 88, 4, kind ? TU_PINK : TU_OFFC);
    else
        ar_wave(4, 53, 94, 72, cap_ink[step < TU_ARKEEP ? step - TU_SHAPED : 0]);
    tu_beside();
}
static void tu_middle_song(void)
{
    const tu_hint_t *h = &tu.h;
    const int step = tu_lesson() - tu_rest(), joins = step == TU_JOIN && !tu_rest() && h->kind == TU_KEY;
    if (h->kind == TU_HEAR && !h->of && !tu_rest()) {    /* the parts go by, and it is in one of them */
        so_sky(4, 30, 232, 94, 1);
        return;
    }
    if (h->kind == TU_KEY && !tu_rest()) {
        if (joins) {                                 /* the star, held down, and where it goes */
            round_box(8, 36 + (so.held ? 4 : 0), 56, 74, 5, so.held ? TU_PINK : LS_KEY);
            so_glyph(SK_CLIMAX, 36, 72 + (so.held ? 4 : 0), 3, so.held ? LS_HOLE : BK_LIGHT);
            if (so.held)
                for (int i = 0; i < 9; i++)
                    cv_rect(70 + i, 64 + i, 1, 19 - 2 * i, BK_LIGHT);
            so_sky(84, 36, 152, 74, 0);
            text_c(36, 111, &FONT_XS, "HOLD", so.held ? BK_INK : LS_QUIET);
        } else
            so_sky(4, 30, 232, 78, 1);
        const int n = so_n(), at = tu_song_place();
        if (!joins || so.held) {                     /* (that one) */
            int all = 0, from = 0, x = joins ? 87 : 7, w = joins ? 146 : 226;
            for (int i = 0; i < n; i++)
                all += so_bars(so.v.p[i]), from += i < at ? so_bars(so.v.p[i]) : 0;
            if (all && tu_down())
                cv_rect(x + w * from / all, joins ? 104 : 102, w * so_bars(so.v.p[at]) / all, 4, BK_LIGHT);
        }
        tu_word(212, 112, "PRESS");
        return;
    }
    if (step == TU_WAY) {                            /* who plays in it */
        so_sign(1, 50, 52, cap_ink[1]);
        so_sky(4, 76, 94, 48, 0);
    } else
        so_sky(4, 34, 94, 88, 0);
    tu_beside();
}
static void tu_middle_live(void)
{
    const tu_hint_t *h = &tu.h;
    const int k = tu_lesson() - tu_rest() - TU_TENSE;
    lv_row(37);
    if (h->kind == TU_HEAR && !h->of && !tu_rest()) {    /* on its way */
        lv_big(50, 74);
        return;
    }
    if (k > 1 && k < 4) {
        lv_sign(k, 50, 61, cap_ink[k]);
        lv_slope(4, 76, 94, 48);
    } else
        lv_slope(4, 53, 94, 72);
    if (h->kind == TU_BTN && h->id == B_SEL && !tu_rest()) {   /* let it fall */
        tu_button(146, 72, h->id, tu_down());
        tu_poke(146, 96);
        sg_drop(208, 84, 3, TU_GREEN);
    } else
        tu_beside();
}
static void tu_middle_lesson(void)
{
    const tu_hint_t *h = &tu.h;
    if (tu_lesson() >= TU_FURTHER) {
        tu_pages(38, 76);
        if (h->kind == TU_BTN) {                     /* what SEL opens: a list */
            tu_button(128, 58, h->id, tu_down());
            tu_poke(128, 82);
            for (int i = 0; i < 3; i++) {
                cv_round(186, 52 + 18 * i, 9, 9, 4, i == 1 ? TU_PINK : BK_MID);
                cv_rect(200, 55 + 18 * i, 30, 4, i == 1 ? TU_PINK : BK_MID);
            }
        } else if (tu_turns(h)) {
            tu_knob(146, TU_MID - 6, h);
            text_c(210, 28, &FONT_XS, "SELECT", BK_INK);
        }
        return;
    }
    if (tu_lesson() >= TU_SONGS) {
        if (tu_lesson() >= TU_TENSE)
            tu_middle_live();
        else
            tu_middle_song();
        return;
    }
    if (tu_lesson() >= TU_IDEA) {
        tu_middle_ml();
        return;
    }
    if (tu_lesson() >= TU_SOFT) {
        tu_middle_mo();
        return;
    }
    if (tu_lesson() >= TU_SHAPED) {
        tu_middle_arp();
        return;
    }
    if (tu_lesson() >= TU_WHICH) {
        tu_middle_fx();
        return;
    }
    const int down = tu_down(), step = tu_lesson() - tu_rest();   /* (while it rests: what has just been done) */
    if (h->kind == TU_BTN && h->id == B_PLAY) {      /* let it run: then every turn is heard */
        bg_glyph(bg.set.rhythm < 0 ? BG_N : bg.set.rhythm, 50, 78, 4, TU_PINK);
        tu_button(146, 58, h->id, down);
        tu_poke(146, 82);
        tu_word(182, 105, "PRESS");
        return;
    }
    if (tu_turns(h) && h->id == EN_K1) {             /* the rhythms there are, the one that plays, and it again, big */
        const int own = bg.was.rhythm == BG_OWN, n = BG_N + own, w = 240 / n;
        for (int i = 0; i < n; i++) {
            const int id = i - own, on = id == bg.set.rhythm, x = w * i + w / 2;
            if (on)
                round_box(x - 12, 28, 25, 19, 2, TU_PINK);
            bg_glyph(id < 0 ? BG_N : id, x, 37, 1, on ? BK_BLACK : BK_MID);
        }
        bg_glyph(bg.set.rhythm < 0 ? BG_N : bg.set.rhythm, 50, 86, 4, TU_PINK);
        tu_knob(146, 87, h);
        return;
    }
    const int knob = tu_turns(h) && !tu_rest() && h->id > EN_K1 && h->id <= EN_K4;
    if (knob)                                        /* the sign on its tile, moving along */
        bg_sign(h->id - EN_K1, 51, 38, cap_ink[h->id - EN_K1]);
    tu_beat_now(5, knob ? 51 : 41, step == TU_HITS ? cap_ink[1] : step == TU_LEAN ? cap_ink[2] : TU_PINK);
    if (tu_rest()) {                                 /* that was it: hear it */
        sg_tick(162, 78, 26, TU_GREEN);
        return;
    }
    if (tu_turns(h)) {
        tu_knob(146, TU_MID - 2, h);
        return;
    }
    tu_button(146, 58, h->id, down);                 /* SEL: it is mine */
    tu_poke(146, 82);
    sg_tick(212, 70, 14, TU_GREEN);
}

/* the eight chords by their colours, and the bass under them: it goes up and down with them, or stays where it is */
static void tu_along(int x, int y, int w, int h)
{
    int n = 8;
    while (n > 1 && !bh_at(n - 1))
        n--;
    const int along = bh_along(), now = bk_slot(), wide = w / n, low = h - 20;
    round_box(x, y, w, h, 2, BK_WELL);
    for (int i = 0; i < n; i++) {
        const int d = (int)bh_at(i), cx = x + wide * i + wide / 2;
        if (!d)
            continue;
        int by = ((bh_chord(d) & 15) + 12 - bh.edit.root % 12) % 12;
        by = !along ? 0 : by >= 6 ? by - 12 : by;
        cv_round(cx - wide / 2 + 1, y + 4, wide - 2, i == now ? 14 : 9, 3, bk_degree[d]);
        cv_round(cx - wide * 3 / 8, y + 14 + low / 2 - by * (low - 14) / 12, wide * 3 / 4, 9, 3, i == now ? BK_LIGHT : TU_PINK);
    }
}
/* the two melodies, a page each; the one that sounds is lit */
static void tu_page(int p, int x, int y, int w, int h, int lit)
{
    const tpat_t *tp = &pats.pat[4][p];
    int lo = 127, hi = 0;
    for (int i = 0; i < 16; i++) {
        const int n = ui_step(tp, i)->note[0];
        if (n)
            lo = n < lo ? n : lo, hi = n > hi ? n : hi;
    }
    round_box(x, y, w, h, 3, lit ? TU_PINK : BK_EDGE);
    round_box(x + 3, y + 3, w - 6, h - 6, 2, BK_WELL);
    for (int j = 0; j <= p; j++)
        tu_oval(x + 12 + 9 * j, y + 11, 3, 3, 0, lit ? TU_PINK : BK_MID);
    for (int i = 0; i < 16; i++) {
        const int n = ui_step(tp, i)->note[0], cx = x + 7 + (w - 14) * i / 16;
        if (n)
            cv_round(cx, hi > lo ? y + h - 13 - (h - 32) * (n - lo) / (hi - lo) : y + h / 2 + 2, (w - 14) / 16 + 1, 7, 2,
                     lit && playing() && (eng_step[4] & 15) == i ? BK_LIGHT : lit ? TU_PINK : BK_MID);
    }
}
/* ---- the middle */
static void tu_band(int x, int y, int w, int h, int ry, uint16_t c)   /* a drum's shell: w each way, h high, round below */
{
    cv_rect(x - w, y, 2 * w + 1, h, c);
    tu_oval(x, y + h, w, ry, 0, c);
}
static void tu_bigdrum(int x, int y, int kind, int loud)       /* the drum itself, big, struck when the hand presses */
{
    const int hit = loud && tu_down(), ring = (int)(tu_ph & 3u);
    const uint16_t gold = RGB(255,200,70), steel = LS_LINE, skin = hit ? BK_LIGHT : TU_CREAM;
    for (int i = 0; i < 2 && hit; i++)               /* it sounds */
        for (int k = -1; k < 2; k += 2) {
            const int a = x + k * (56 + 11 * i + 3 * ring), r = 12 + 7 * i;
            cv_linef(a, y - r, a + k * 5, y, BK_INK, 3.0f);
            cv_linef(a + k * 5, y, a, y + r, BK_INK, 3.0f);
        }
    if (kind == 0) {                                 /* kick: from the front, on its two feet */
        cv_linef(x - 24, y + 24, x - 40, y + 40, steel, 4.0f);
        cv_linef(x + 24, y + 24, x + 40, y + 40, steel, 4.0f);
        tu_oval(x, y, 40, 40, 0, TU_PINK);
        tu_oval(x, y, 33, 33, 0, skin);
        tu_shroom(x, y + 15, 17, TU_PINK, RGB(214,170,130));
    } else if (kind == 1) {                          /* snare: a flat drum, two sticks */
        const int up = hit ? 0 : 12;
        tu_band(x, y + 4, 38, 24, 9, cap_ink[0]);
        tu_band(x, y + 25, 38, 4, 9, steel);
        tu_oval(x, y + 4, 38, 11, 0, steel);
        tu_oval(x, y + 4, 34, 8, 0, skin);
        cv_linef(x - 46, y - 30 - up / 2, x - 7, y + 3 - up, gold, 5.0f);
        cv_linef(x + 46, y - 30, x + 7, y + 3, gold, 5.0f);
        tu_oval(x - 7, y + 3 - up, 4, 4, 0, gold);
        tu_oval(x + 7, y + 3, 4, 4, 0, gold);
    } else {                                         /* hats: two cymbals on a stand */
        const int gap = hit ? 3 : 10;
        cv_rect(x - 1, y - 34, 4, 70, steel);
        cv_linef(x, y + 26, x - 20, y + 40, steel, 4.0f);
        cv_linef(x, y + 26, x + 21, y + 40, steel, 4.0f);
        tu_oval(x, y + 3, 42, 6, 0, RGB(200,150,40));
        tu_oval(x, y - gap, 42, 6, 0, gold);
        tu_oval(x, y - gap - 4, 13, 7, 1, gold);
    }
}
/* the thread mushrooms grow from: from the picture down to that key, light running along it */
static void tu_thread(int k)
{
    const int tx = 12 + tu_key_x(k) * 27 / 4, ty = TU_MAP_Y + (ordinal(WHITE_K, 16, k) >= 0 ? 80 : 62);
    const int sx = tx < 120 ? 98 : 142, sy = 111;
    const int bx = tx, by = sy + 8;                  /* (out sideways, then straight down onto it) */
    int px = sx, py = sy;
    for (int i = 1; i <= 16; i++) {
        const int j = 16 - i, x = (j * j * sx + 2 * i * j * bx + i * i * tx) / 256, y = (j * j * sy + 2 * i * j * by + i * i * ty) / 256;
        cv_linef(px, py, x, y, BK_BG, 6.0f);
        cv_linef(px, py, x, y, i == (int)tu_ph + 1 || i == (int)tu_ph ? BK_INK : TU_PINK, 3.0f);
        px = x, py = y;
    }
}
static void tu_grid(void)                            /* three drums, sixteen boxes: fill the ones that blink */
{
    static const uint16_t want[] = {0x1111, 0x1010, 0x4444};
    const int bass = tu.step == TU_BASS;             /* (its line takes the hats' place under the drums) */
    const int now = tu.step == TU_KICK ? 0 : tu.step == TU_SNARE ? 1 : 2, at = playing() ? eng_step[bass] & 15 : -1;
    for (int r = 0; r < 3; r++) {
        const int y = 27 + 33 * r, mine = r == now;
        ls_tape(0, y, 240, 29, mine ? LS_BED : LS_TAPE);   /* a tape of its own for each drum */
        ls_feed(33, y + 3, 204);
        ls_feed(33, y + 24, 204);
        round_box(0, y, 31, 29, 2, mine ? TU_PINK : LS_RAIL);
        const uint16_t sign = mine ? LS_HOLE : r > now ? LS_LIP : BK_LIGHT;
        if (bass && mine)
            sg_role(ROLE_BASS, 15, y + 14, 24, sign, TU_PINK);
        else
            sg_kit(r, 15, y + 14 - (mine && ui.dsound != r && tu_down() ? 1 : 0), 2, sign);
        for (int i = 0; i < 16; i++) {
            const int x = 34 + 12 * i + i / 4 * 4, set = bass && mine ? !step_empty(ui_step(tpat(1), i)) : kit_has(ui_step(tpat(0), i), r + 1);
            const int ask = mine && !set && (bass ? TU_BASSLINE : want[r]) >> i & 1u, next = ask && tu.h.kind == TU_KEY && tu.h.id == WHITE_K[i];
            const uint16_t ink = mine ? TU_PINK : BK_LIGHT;
            if (i == at)                             /* where it reads */
                cv_rect(x - 1, y + 1, 13, 26, BK_LIGHT);
            if (set) {
                cv_round(x, y + 9, 11, 11, 1, i == at ? LS_HOLE : ink);
                if (i == at)
                    cv_rect(x + 2, y + 11, 7, 7, ink);
            } else if (next && tu_down())
                cv_round(x, y + 9, 11, 11, 1, BK_LIGHT);
            else {
                cv_round(x, y + 9, 11, 11, 1, ask ? ink : LS_LIP);
                cv_rect(x + (ask ? 2 : 1), y + (ask ? 11 : 10), ask ? 7 : 9, ask ? 7 : 9, LS_HOLE);
            }
        }
    }
}
/* which colour the keys have that fit now: the running chord's, as on its place on the tape; so they go along with it */
static uint16_t tu_chord_ink(void)
{
    const int t = sel_trk(), bars = ta_long(t, cur_pat(t));
    if (bars < 2 || !playing() || seq.rec_wait)
        return TU_PINK;
    return bk_degree[ta_degree(ta_chords(), clampi(eng_step[t] * bars / tp_len(tpat(t)), 0, bars - 1))];
}
static void tu_notes(int n)                  /* any white key: a mushroom for every note played */
{
    static const uint8_t any[] = {3, 0, 4, 1};       /* here, there: whichever you like, so all of them light */
    const int hop = any[(tu_ph / 4u) % 4u];
    const int bars = ta_long(sel_trk(), cur_pat(sel_trk()));
    const int low = bars > 1 ? 4 : 0;
    if (low) {                                       /* so many bars for the melody, one a chord, and where in them we are */
        const hm_block_t b = ta_chords();
        const int w = 146 / bars, per = tp_len(tpat(sel_trk())) / bars, at = playing() && !seq.rec_wait ? eng_step[sel_trk()] : -1;
        for (int i = 0; i < bars; i++) {
            const int x = 60 + w * i, now = at >= 0 && at / per == i;
            cv_rect(x, now ? 25 : 27, w - 2, now ? 10 : 6, bk_degree[ta_degree(b, i)]);
            if (now)
                cv_rect(x + (w - 5) * (at % per) / per, 25, 3, 10, BK_INK);
        }
    }
    for (int i = 0; i < 4 && playing(); i++)         /* the bar, for the click: ONE, two, three, four */
        sg_beat(76 + 36 * i, 41 + low, i, (seq.bar16 / 4 & 3) == i, i ? 5 : low ? 6 : 8);
    round_box(58, 71, 178, 47, 12, TU_TRAY);
    for (int i = 0; i < 6; i++)
        round_box(65 + 28 * i, 75, 24, 39, 11, tu_down() ? BK_LIGHT : tu_chord_ink());
    for (int i = 0; i < n && i < 7; i++)
        tu_shroom(74 + 24 * i, 67, 8, TU_PINK, TU_CREAM);
    if (seq_writing())
        tu_oval(224, 36, 7, 7, 0, tu_ph & 4u ? BK_RED : RGB(132,33,41));
    tu_hand(77 + 28 * (hop + 1), 90 + (tu_down() ? 0 : 8));
}
/* HOME stays down, and only then the other hand comes. Two pictures, never both at once: first HOME alone, the finger that
 * stays on it and a tape that runs on as long; once it is down, all of it lilac, HOME kept at the left, plus the one to press.
 * Let go too early, the finger is off, the tape torn, a cross: and from the start. */
static int tu_slipped(void) { return tu.slip && tu.h.hold && !(ui.btn & HOME_BIT) && tu_since(tu.slip) < 1500; }
static void tu_hold(const tu_hint_t *h)
{
    if (!(ui.btn & HOME_BIT)) {
        const int off = tu_slipped(), t = (int)(tu_now / 100u % 30u), on = !off && t >= 5, n = off ? 4 : on ? (t - 4) / 2 : 0;
        const int dx = !off && tu.nope && tu_since(tu.nope) < 500 ? (tu_ph & 1u ? 4 : -4) : 0;   /* (the other key alone: HOME first) */
        for (int i = 0; i < 12; i++) {               /* so long, and longer */
            const int x = 62 + 10 * i;
            cv_rect(x, 28, 8, 7, i < n ? off ? BK_NO : TU_PINK : LS_RAIL);
        }
        if (on)
            round_box(120 - 48 + dx, 38, 96, 68, 9, TU_PINK);
        tu_button(120 + dx, 66, B_HOME, on);
        if (off) {
            sg_cross(204, 66, 17, BK_NO);
            tu_hand(120, 100);
        } else {
            tu_hand(120 + dx, 90 + (on ? 0 : 12));
            text_c(190, 101, &FONT_B, "HOLD", on ? BK_INK : TU_OFFC);
        }
        return;
    }
    cv_rect(0, 24, 240, TU_MAP_Y - 24, LS_BED);
    round_box(5, 38, 96, 68, 9, TU_PINK);
    tu_button(53, 66, B_HOME, 1);
    tu_hand(53, 90);
    cv_rect(107, 64, 18, 5, BK_LIGHT);
    cv_rect(113, 57, 6, 19, BK_LIGHT);
    if (h->kind == TU_KEY) {
        if (tu.step == TU_CHORD)                     /* (the sign that is on this key ever after) */
            sg_role(SG_HARMONY, 116, 94, 15, BK_LIGHT, LS_BED);
        else if (tu.step == TU_GROOVE)
            bg_icon(116, 94, BK_LIGHT);
        else if (tu.step == TU_MORE)
            ml_icon(116, 94, 1, TU_PINK, BK_LIGHT);
        else if (tu.step == TU_SONG)
            sg_song(116, 94, BK_LIGHT);
        else if (tu.step == TU_LIVE)
            sg_drop(116, 94, 1, BK_LIGHT);
        tu_keys(181, h->id, 50, 1, tu_down());
        return;
    }
    tu_button(181, 66, h->id, tu_down());
    tu_hand(181, 90 + (tu_down() ? 0 : 9));
}
static void tu_row(unsigned set, int at)             /* one drum's bar: a light runs over it, and where it meets a mushroom it sounds */
{
    const int hit = at >= 0 && set >> at & 1u && at % 4 == 0;
    ls_tape(0, 28, 240, 29, LS_BED);
    ls_feed(33, 31, 204);
    ls_feed(33, 52, 204);
    round_box(0, 28, 31, 29, 2, TU_PINK);
    sg_kit(0, 15, 42 - (hit ? 2 : 0), 2, LS_HOLE);
    for (int i = 0; i < 16; i++) {
        const int x = 34 + 12 * i + i / 4 * 4, on = i == at, mine = set >> i & 1u;
        if (on)
            cv_rect(x - 1, 29, 13, 27, BK_LIGHT);
        if (mine)
            cv_round(x, 37, 11, 11, 1, on ? LS_HOLE : TU_PINK);
        else
            ls_hole(x, 37, 11, 11, on ? LS_HOLE : LS_LIP);
        if (on && mine)
            cv_rect(x + 2, 39, 7, 7, TU_PINK);
    }
}
/* into the grid: above what it is for, below the button */
static void tu_first(const tu_hint_t *h, int down)
{
    if (h->id == B_PLAY) {                           /* the first mushroom sits: let it go round */
        tu_row(kit_has(ui_step(tpat(0), 0), 1) ? 1u : 0u, -1);
        for (int i = 0; i < 24; i++)
            cv_rect(40, 80 + i, i < 12 ? 2 * i + 1 : 2 * (24 - i), 1, BK_GREEN);
        tu_button(130, 83, B_PLAY, down);
        return;
    }
    tu_row(0x1111, tu_show_at(tu_now));
    tu_button(72, 83, h->id, !h->n && down);
    tu_button(168, 83, h->id, h->n && down);
    if (h->n)
        sg_tick(72, 95, 16, TU_GREEN);
}
static int tu_is_first(const tu_hint_t *h)
{
    return !tu_party() && tu.step == TU_KICK && h->kind == TU_BTN && (h->id == B_SEQ || h->id == B_PLAY);
}
static void tu_middle(void)
{
    const tu_hint_t *h = &tu.h;
    if (tu_lesson() && !tu.h.hold) {
        tu_middle_lesson();
        return;
    }
    const int down = tu_down(), grid = tu.step == TU_KICK || tu.step == TU_SNARE || tu.step == TU_HAT || tu.step == TU_BASS;
    if (grid && (h->kind == TU_KEY || h->kind == TU_HEAR) && !h->hold) {
        tu_grid();
        return;
    }
    if (h->kind == TU_KEY && !h->hold) {             /* what the key does, big; the hand is on the key itself, below */
        if (tu.step == TU_MUTE) {                    /* what the next press makes of it: silent, then heard again */
            tu_bigdrum(120, 76, 0, tu.count);
            if (!tu.count)
                sg_silent(202, 72, 3, BK_LIGHT);
        } else if (tu.step == TU_SAVE) {
            sg_box(120, 112, 34, BK_INK);
            tu_shroom(120, down ? 104 : 84, 24, TU_PINK, TU_CREAM);
            sg_arrow(178, 88, 2, BK_INK);                 /* (as on its card) */
        } else
            tu_bigdrum(120, 76, clampi(tu.count, 0, 2), 1);
        if (tu.step != TU_SAVE)
            tu_word(212, 113, "PRESS");
        return;
    }
    if (tu_is_first(h)) {
        tu_first(h, down);
        return;
    }
    if (tu.step == TU_FOLLOW && bk.module == 2) {
        if (h->kind == TU_HEAR) {
            tu_along(4, 30, 232, 84);
            return;
        }
        tu_along(4, 41, 92, 74);
        if (tu_turns(h)) {
            tu_knob(146, 86, h);
            text_c(210, 28, &FONT_XS, "SELECT", BK_INK);
            return;
        }
        tu_button(146, 72, h->id, down);
        tu_poke(146, 96);
        sg_bass_too(207, 79, bh_along(), BK_INK, BK_BG);          /* what SEL makes of it: the sign on its card */
        return;
    }
    if (tu.step == TU_PAIR && (h->kind == TU_ENC || h->kind == TU_HEAR)) {
        const int two = bk_pair(4), at = cur_pat(4);
        if (h->kind == TU_HEAR) {
            for (int i = 0; i < 2; i++)
                tu_page(i, 2 + 120 * i, 32, 116, 82, i == at);
            return;
        }
        for (int i = 0; i < 2; i++)                  /* lit: what the click leads to */
            tu_page(i, 4, 32 + 43 * i, 92, 40, two || at == 1 ? 1 : i == 1 && down);
        tu_knob(146, 86, h);
        return;
    }
    if (seq_writing() && tu.count && h->kind == TU_BTN) {   /* enough? so many notes, and REC ends it */
        for (int i = 0; i < tu.count && i < 8; i++)
            tu_shroom(16 + 28 * i, 46, 9, TU_PINK, TU_CREAM);
        sg_tick(44, 86, 18, TU_GREEN);
        tu_button(130, 80, B_REC, down);
        tu_poke(130, 104);
        return;
    }
    if (tu.step == TU_CHORD && h->kind == TU_HEAR) {   /* a progression, whole: which chord is it now */
        tu_along(4, 30, 232, 84);
        return;
    }
    if (tu.step == TU_MUTE && h->kind == TU_HEAR) {  /* a bar without */
        tu_bigdrum(120, 76, 0, 0);
        sg_silent(202, 72, 3, BK_LIGHT);
        return;
    }
    if (h->hold && ui.btn & HOME_BIT) {              /* (it is down: only the other one counts now) */
        tu_hold(h);
        return;
    }
    if (tu.step == TU_DEEPER && !h->hold)
        tu_pages(38, TU_MID - 4);
    else
        tu_picture(tu.step == TU_AGAIN && tu.gone ? TU_TUNE : tu.step, 29, TU_MID - 4);
    if (tu.step == TU_CHORD && bk.module == 2 && !h->hold) {   /* the eight chords by their colours, the one that sounds */
        for (int i = 0, at = bk_slot(); i < 8; i++)
            round_box(8 + 29 * i, i == at ? 26 : 28, 24, i == at ? 17 : 13, 4, bk_degree[clampi((int)bh_at(i), 0, 8)]);
        if (tu_turns(h))
            tu_knob(146, 86, h);
        else {
            tu_button(146, 76, h->id, down);
            tu_poke(146, 100);
            sg_tick(212, 84, 14, TU_GREEN);
        }
        return;
    }
    if (h->hold) {
        tu_hold(h);
        return;
    }
    switch (h->kind) {
    case TU_BTN:
        if (h->of > 1) {                             /* twice: the first is done, now the second */
            tu_button(98, 58, h->id, !h->n && down);
            tu_button(192, 58, h->id, h->n && down);
            if (h->n)
                sg_tick(98, 70, 16, TU_GREEN);
            tu_poke(h->n ? 192 : 98, 82);
            tu_word(h->n ? 160 : 130, 105, "PRESS");
            break;
        }
        tu_button(146, 58, h->id, down);
        tu_poke(146, 82);
        tu_word(182, 105, "PRESS");
        break;
    case TU_ENC: case TU_HEAR:
        if (!h->of)
            break;
        tu_knob(146, TU_MID - 6, h);
        if (h->id < EN_K1)                           /* (its name as printed over it) */
            text_c(210, 28, &FONT_XS, h->id == EN_SELECT ? "SELECT" : "PRESETS", BK_INK);
        break;
    case TU_WHITE: tu_notes(h->n); break;
    }
}
static void tu_reward(void)                          /* one more mushroom */
{
    const int32_t since = (int32_t)(tu_now - tu.party);
    const unsigned t = since > 0 ? (unsigned)since : 0;
    const int r = clampi((int)t / 14, 4, 36), up = t > 700u ? (int)(t / 120u & 1u) * 4 : 0;
    static const int8_t ray[8][2] = {{0,-10},{7,-7},{10,0},{7,7},{0,10},{-7,7},{-10,0},{-7,-7}};
    for (int i = 0; i < 8; i++) {
        const int d = clampi((int)t / 12, 0, 62) + 6 * (i & 1);
        tu_oval(120 + ray[i][0] * d * 14 / 100, 74 + ray[i][1] * d * 7 / 100, 4, 4, 0, cap_ink[i & 3]);
    }
    tu_shroom(120, 116 - up, r, TU_PINK, TU_CREAM);
}

/* ---- the FM-1, small: 240 x 110, everything where it is */
static uint16_t tu_shade(int lit, int freed, int target)
{
    return target ? (tu_ph & 3u) < 2u ? BK_LIGHT : TU_PINK : lit ? BK_LIGHT : freed ? TU_FREE : TU_OFFC;
}
static void tu_ring(int cx, int cy, int rx, int ry)
{
    const int g = 3 + (int)(tu_ph & 3u) * 2 + (tu.nope && tu_since(tu.nope) < 500 ? 5 : 0);
    cv_frame(cx - rx - g, cy - ry - g, 2 * (rx + g), 2 * (ry + g), (rx < ry ? rx : ry) + g, BK_LIGHT, TU_BODY);
    round_box(cx - rx - g + 2, cy - ry - g + 2, 2 * (rx + g) - 4, 2 * (ry + g) - 4, (rx < ry ? rx : ry) + g - 2, TU_BODY);
}
static void tu_map(void)
{
    const tu_hint_t *h = &tu.h;
    const int held = (ui.btn & HOME_BIT) != 0, y0 = TU_MAP_Y, wait = h->hold && !held;   /* (first HOME, the other one after it) */
    round_box(0, y0, 240, 111, 11, TU_BODY);
    round_box(72, y0 + 7, 57, 41, 6, BK_BLACK);
    tu_shroom(100, y0 + 38, 11, TU_PINK_DIM, TU_OFFC);
    round_box(8, y0 + 57, 224, 48, 7, TU_TRAY);
    for (int pass = 0; pass < 2; pass++) {           /* the target last: its ring lies over its neighbours */
        for (int i = 0; i < 8; i++) {                /* MASTER, SELECT, PRESETS, ALGORITHM, K1..K4 */
            static const int8_t enc[] = {-1, EN_SELECT, EN_PRESET, EN_ALGO, EN_K1, EN_K2, EN_K3, EN_K4};
            const int x = i < 4 ? 25 + 27 * (i & 1) : 146 + 25 * (i - 4), y = y0 + (i < 4 ? 14 + 18 * (i >> 1) : 14);
            const int target = h->kind == TU_ENC && enc[i] == h->id;
            if (target != pass)
                continue;
            if (target)
                tu_ring(x, y, 7, 7);
            tu_oval(x, y, 7, 7, 0, i > 3 ? cap_ink[i - 4] : target ? tu_shade(0, 0, 1) : TU_OFFC);
            cv_rect(x, y - 6, 1, 5, i > 3 || target ? BK_BLACK : TU_FREE);
        }
        for (int b = 0; b < NB; b++) {
            const int oct = b >= B_OCTDN, col = b % 6;
            const int x = oct ? b == B_OCTDN ? 27 : 51 : 146 + 15 * col, y = y0 + (oct ? 49 : b < 6 ? 33 : 44);
            const int target = (h->kind == TU_BTN && h->id == b && !wait) || (b == B_HOME && tu_either()) || (h->hold && b == B_HOME);
            if (target != pass)
                continue;
            if (target)
                tu_ring(x, y, oct ? 10 : 7, 4);
            round_box(x - (oct ? 10 : 6), y - 4, oct ? 20 : 13, 8, 2,
                      target && b == B_HOME && held ? BK_LIGHT : tu_shade(ui.btn >> b & 1u, !h->hold && tu_free_btn(b), target));
        }
        for (int k = 0; k < NKEYS; k++) {
            const int w = ordinal(WHITE_K, 16, k) >= 0, x = 12 + tu_key_x(k) * 27 / 4;
            const int target = (h->kind == TU_KEY && h->id == k && !wait) || (h->kind == TU_WHITE && bk_fits(sel_trk(), k));
            if ((target && h->kind == TU_KEY) != pass)
                continue;
            if (target && h->kind == TU_KEY)
                tu_ring(x, y0 + (w ? 90 : 68), 5, w ? 11 : 7);
            uint16_t c = tu_shade(ui.keys >> k & 1u, !h->hold && tu_lit_key(k), target);
            if (target && c == TU_PINK && h->kind == TU_WHITE)
                c = tu_chord_ink();
            if (c == TU_FREE && !sel_drum() && bk_mode() == BK_PLAY && bk_fits(sel_trk(), k) == 2)
                c = BK_LIGHT;                       /* home */
            round_box(x - 5, y0 + (w ? 79 : 61), 11, w ? 22 : 14, 5, c);
        }
    }
    if (h->kind == TU_KEY && !h->hold)
        tu_poke(12 + tu_key_x(h->id) * 27 / 4, y0 + (ordinal(WHITE_K, 16, h->id) >= 0 ? 88 : 68));   /* (the middle is the grid) */
}
static void tu_garden(void)                          /* what is learnt, along the thread they grow from */
{
    const int from = tu_chapter() ? tu_mods[tu_line(tu.step)].first : 0;
    const int n = from ? tu_mods[tu_line(tu.step)].end - from : TU_N;
    cv_rect(0, 4, 240, 20, LS_PANEL);                /* a tape as well: a hole for each thing to learn, and what grows from it */
    cv_rect(0, 23, 240, 1, LS_RAIL);
    for (int i = 0; i < n; i++) {
        const int x = 120 + (2 * i + 1 - n) * 236 / (2 * n), now = i + from == tu.step && !tu_party();
        if (i + from < tu.step && (from || i != TU_SAVE || tu.slot < NPROJ))   /* (no room to save: no mushroom for it) */
            tu_shroom(x, 22, 6, TU_PINK, TU_CREAM);
        else
            cv_round(x - (now && tu_down() ? 4 : 2), now && tu_down() ? 9 : 12, now && tu_down() ? 9 : 5, now && tu_down() ? 10 : 6, 1, now ? BK_INK : LS_LIP);
    }
}
static void tu_end(void)                             /* done: one big tick, and all of them dance to the child's own song */
{
    const int beat = (int)tu_dance;
    for (int i = 0; i < 14; i++) {
        const int row = i / 5, x = 28 + 46 * (i % 5) + (row == 2 ? 23 : 0);
        const int up = (i + beat) & 1 ? 12 : 0;
        if (i > 5 && i < 9)
            continue;                                /* (the tick's place) */
        tu_shroom(x, 78 + 72 * row - up, 16 + i % 3 * 3, i % 4 ? cap_ink[i & 3] : TU_PINK, TU_CREAM);
    }
    cv_rect(0, 224, 240, 2, TU_PINK_DIM);
    tu_oval(120, 122, 50, 50, 0, BK_BG);
    tu_oval(120, 122, 45, 45, 0, TU_GREEN);
    sg_tick(120, 122, 27, BK_INK);
}
static void tu_draw(void)
{
    const uint32_t now = plat_ms(), all = (1u << NKEYS) - 1u;
    if (ui.frame % (240 / CV_ROWS) == 0) {
        tu_now = now;
        mo_watch();
        tu_dance = playing() ? eng_step[0] / 2 & 1 : now / 400u & 1u;
    }
    tu_ph = tu_now / 100u & 15u;
    /* the lights: the next control blinks, what is unlocked glows, the rest is dark */
    const tu_hint_t *h = &tu.h;
    const int blink = now % 600u < 380u, held = (ui.btn & HOME_BIT) != 0, wait = h->hold && !held;
    const int stay = now % 2000u < 1700u;            /* (HOME to hold: on and on, not the blink of a tap) */
    uint32_t btn = ui.btn, key = ui.keys, dbtn = 0, dkey = 0, mkey = 0, tb = 0, tk = 0;
    if (tu.on == TU_FINALE) {
        key = btn = 0;                               /* everything glows, nothing moves: all of it is open now, */
        dkey = all;                                  /* and nothing here asks to be pressed */
        dbtn = (1u << NB) - 1u;
    } else {
        for (int b = 0; b < NB; b++)
            if (tu_free_btn(b))
                dbtn |= 1u << b;
        for (int k = 0; k < NKEYS; k++)
            if (tu_lit_key(k)) {
                dkey |= 1u << k;
                if (!sel_drum() && bk_mode() == BK_PLAY && bk_fits(sel_trk(), k) == 2)
                    mkey |= 1u << k;                 /* where the key is at home: a little brighter */
            }
        if (bk_mode() == BK_STEPS && !pat_none(sel_trk()))   /* the steps that are set, as on the grid page */
            for (int i = 0; i < 16; i++) {
                const step_t *st = ui_step(sel_tpat(), step_shown(i));
                if (sel_drum() ? kit_has(st, sel_dsound() + 1) : !step_empty(st))
                    mkey |= 1u << WHITE_K[i];
            }
        if (h->hold)                                 /* only the two that belong together: HOME shines on, the other blinks */
            dbtn = dkey = mkey = 0;
        if (wait) {                                  /* HOME alone: the other one lights up once it is down */
        } else if (h->kind == TU_BTN)
            tb = 1u << h->id | (tu_either() ? HOME_BIT : 0u);
        else if (h->kind == TU_KEY)
            tk = 1u << h->id;
        else if (h->kind == TU_WHITE)
            for (int k = 0; k < NKEYS; k++)
                tk |= (uint32_t)!!bk_fits(sel_trk(), k) << k;
        if (seq.rec)
            btn |= 1u << B_REC;
        if (wait && stay)
            btn |= HOME_BIT;
        if (blink)
            btn |= tb, key |= tk;
        else
            btn &= ~(tb & ~ui.btn), dbtn &= ~tb, dkey &= ~tk, mkey &= h->kind == TU_WHITE ? ~0u : ~tk;
    }
    if (btn & 1u << B_PLAY || dbtn & 1u << B_PLAY) {  /* PLAY: green, never red */
        const int on = btn >> B_PLAY & 1u;
        btn = (btn & ~(1u << B_PLAY)) | (on ? LED_PLAY_GREEN : 0u);
        dbtn = (dbtn & ~(1u << B_PLAY)) | (on ? 0u : LED_PLAY_GREEN);
    }
    mkey &= ~key;
    plat_lights(btn, key, dbtn & ~btn, dkey & ~key & ~mkey, proj.rsv[9] >> 6 == 1 ? 2 : 1);
    plat_lights_mid(0, mkey);
    bk_stage();
    /* one quarter of the screen a frame: it moves all the time, and the sound comes first */
    const int y = (int)(ui.frame % (240 / CV_ROWS)) * CV_ROWS;
    uint32_t sig = hash_pair(0x54555430u + tu_ph + (h->hold ? tu_now / 100u % 30u << 4 : 0u), tu.step | tu.count << 8 | (uint32_t)tu.on << 16 | (uint32_t)held << 20);
    sig = hash_u(sig, h->kind | h->id << 8 | h->hold << 16 | h->n << 20 | (uint32_t)tu_party() << 28);
    sig = hash_u(sig, ui.keys + (uint32_t)tu_slipped());
    sig = hash_u(sig, ui.btn);
    sig = hash_u(sig, tu.on == TU_FINALE ? tu_dance : (uint32_t)eng_step[0] | (uint32_t)seq.bar16 << 16 | (uint32_t)(tu_show_at(tu_now) + 1) << 24);
    if (tu_party())
        sig = hash_u(sig, tu_now);
    sig = hash_u(sig, (uint32_t)bk_second | (uint32_t)h->of << 16 | (uint32_t)(h->way + 1) << 24 | (uint32_t)tu.leg << 26);
    if (tu.step == TU_CHORD)
        sig = hash_u(sig, (uint32_t)bk_slot());
    if (bk.module == 3)
        sig = hash_u(sig, ml_sig() + ml_live());
    if (tu_lesson() >= TU_WHICH || (tu.step >= TU_ENV && tu.step <= TU_ARP))
        sig = hash_u(sig + (uint32_t)tu.sub + 32u * (uint32_t)tu_rest() + tu_now / 800u * 64u,
                     hash_u(fx_sig(), so_sig() + lv_sig() + (bk.module == 4 ? so_live() : bk.module == 5 ? lv_live() : 0u) + ar_sig() + (dp_deep() ? dp.at + 1u : 0u) + (bk.module == 6 || bk.module == 7 ? mo_sig() + mo_live() : 0u)));
    else if (tu_lesson())
        sig = hash_u(sig + (uint32_t)tu.sub + 32u * (uint32_t)tu_rest(), (uint32_t)(uint8_t)bg.set.rhythm | bg.set.more << 8 | bg.set.fill << 12 | (uint32_t)(uint8_t)bg.set.swing << 16);
    if (ui.sig[y / CV_ROWS] == sig)
        return;
    ui.sig[y / CV_ROWS] = sig;
    strip_begin(240, y, BK_BG);
    if (tu.on == TU_FINALE)
        tu_end();
    else {
        if (y < 30)
            tu_garden();
        if (y < TU_MAP_Y) {
            if (tu_party())
                tu_reward();
            else
                tu_middle();
        }
        if (y + CV_ROWS > TU_MAP_Y)
            tu_map();
        if (tu_is_first(h))                          /* (the hand reaches over the small FM-1) */
            tu_poke(h->id == B_PLAY ? 130 : h->n ? 168 : 72, 107);
        if (y + CV_ROWS > 100 && !tu_party() && h->kind == TU_KEY && !h->hold && tu.step != TU_KICK && tu.step != TU_SNARE && tu.step != TU_HAT)
            tu_thread(h->id);
        if (held)
            sg_frame(4);
    }
    cv_blit(0, y);
}
