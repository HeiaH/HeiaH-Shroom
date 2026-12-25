// SPDX-License-Identifier: MPL-2.0
/* MYCEL's song and Live, in the sequencer (included by seq.c): both leave the loop as it is and only say what of it is
 * heard, sixteenth by sixteenth, through the overlay mutes sb_mute / sb_kit.
 * Song: the loop as a row of parts (seq.h sg_part_t), one after the other and round again, or to the end.
 * Live: a knob's tension (a filter, noise, a roll, a stutter, instruments gone), and the drop that ends it on a bar line. */
static const struct {
    uint8_t filter;                   /* the mix filter at the top: over 64 the lows go, under it the highs */
    uint8_t noise;                    /* how loud the riser gets, 0..100 */
    uint8_t roll, hang, stutter;      /* from this tension on: the snare rolls, beats repeat, eighths do; 0 never */
    uint8_t kick, drums, bass;        /* from here on without them */
} lv_kinds[LV_KINDS] = {
    {112, 100, 55, 0, 0, 80, 0, 0},   /* rising: thin and full of wind */
    {14, 0, 0, 0, 0, 0, 0, 0},        /* diving: under water */
    {78, 45, 8, 0, 0, 0, 0, 0},       /* the roll */
    {84, 30, 0, 12, 50, 0, 0, 0},     /* stuck: a beat, then an eighth, again and again */
    {72, 70, 0, 0, 0, 8, 35, 65},     /* one after the other goes away */
};
static unsigned bk_kits(const seq_t *s)
{
    unsigned m = 0;
    for (int t = 0; t < NTRK; t++)
        m |= (unsigned)!!is_drum(s, t) << t;
    return m;
}
/* the mix's filter goes with the knob, block by block; back to the project's own when the tension is gone */
static void bk_live_filter(seq_t *s, const seq_sink_t *o)
{
    const sg_part_t *p = &s->sg[s->sg_try ? SG_PARTS : s->sg_at % SG_PARTS];
    const int own = !s->lv_tense && s->sg_tense, x = own ? s->sg_tense : s->lv_tense;
    const int top = lv_kinds[(own ? (p->x & SX_TIGHT) + LV_KINDS - 1 : s->lv_kind) % LV_KINDS].filter;
    const uint8_t want = (uint8_t)(x ? 64 + (top - 64) * x / 100 : 0);
    if (want == s->lv_filter)
        return;
    s->lv_filter = want;
    if (o->lock)
        o->lock(o->ctx, MODT_MST, BK_MFILT, want ? want : LOCK_NONE);
}
static void bk_song_stop(seq_t *s)
{
    s->sb_mute = s->sb_kit = 0;
    s->bk_fx = 0;
    s->sg_at = s->sg_jump = s->sg_left = s->sg_tense = s->sg_tail = 0;
    s->lv_tense = s->lv_arm = s->lv_tail = 0;
}
static int sg_bars(const sg_part_t *p) { return p->bars ? p->bars : 1; }
/* the last bar of a part that ends the song is over */
static int bk_song_over(const seq_t *s)
{
    return s->sg_n && s->sg_at == s->sg_n - 1 && s->sg_left == 1 && s->sg[s->sg_at].x & SX_END && !s->sg_hold && !s->sg_stay &&
           !s->sg_try && !s->sg_jump && !s->rec && !s->lv_arm;
}
/* the bars of the song: which part, how many of it to come, this one counted */
static void bk_song_count(seq_t *s, int line, int drop)
{
    const int n = s->sg_n, jump = s->sg_jump;
    if (line)
        s->sg_tail = 0;
    if (!n) {
        s->sg_at = s->sg_jump = s->sg_left = 0;
        return;
    }
    if (s->sg_at >= n)
        s->sg_at = 0;
    if (s->sg_hold || drop) {           /* after it: the next part that is the whole loop, from its start */
        for (int i = 0, k = s->sg_at; i < n; i++, k = (k + 1) % n)
            if (!s->sg[k].mute[0] && !s->sg[k].kit[0] && !(s->sg[k].x & SX_TIGHT)) {
                s->sg_at = (uint8_t)k;
                break;
            }
        s->sg_left = (uint8_t)sg_bars(&s->sg[s->sg_at]);
        s->sg_jump = 0;
    } else if (!s->step_tick) {
        s->sg_at = s->sg_from < n ? s->sg_from : 0;
        s->sg_left = (uint8_t)sg_bars(&s->sg[s->sg_at]);
        s->sg_jump = 0;
    } else if (jump && (!(jump & SG_LAST) || line)) {
        const int k = ((jump & (SG_LAST - 1)) - 1) % n, bars = sg_bars(&s->sg[k]), bar = (int)bar_now(s);
        /* the chords go on meanwhile: so many bars that the part after it begins with the first of them */
        const int round = s->sg_round && s->sg_round < bars ? s->sg_round : bars;
        int left = jump & SG_LAST ? 1 : bars - (int)(s->step_tick / (uint32_t)bar) % round;
        if (left * bar - (int)s->in_bar < bar)
            left += round;                  /* (hardly any of it left: once more) */
        s->sg_at = (uint8_t)k;
        s->sg_left = (uint8_t)left;
        s->sg_jump = 0;
    } else if (line && s->sg_left > 1)
        s->sg_left--;
    else if (line) {
        if (!s->sg_stay) {
            s->sg_tail = (s->sg[s->sg_at].lead & SG_RISE) != 0;
            s->sg_at = (uint8_t)((s->sg_at + 1) % n);
        }
        s->sg_left = (uint8_t)sg_bars(&s->sg[s->sg_at]);
    }
}
static void bk_land(seq_t *s, unsigned kits, const seq_sink_t *o)   /* the kick, and the open hat as a cymbal */
{
    for (int t = 0; t < NTRK; t++)
        if (kits & 1u << t) {
            fill_hit(s, t, 0, 127, o);
            emit_drum(s, t, 3, 127, 0, TAG_FILL, six_q8(s) * 4u, o);
            break;
        }
}
static void bk_song_tick(seq_t *s, int line, const seq_sink_t *o)
{
    const uint32_t bar = bar_now(s), at = s->in_bar;
    const unsigned kits = bk_kits(s), was = s->sb_mute;
    unsigned mute = 0, kit = 0, fx = 0;
    int drop = 0, land = 0, hats = 0, tight = -1, x = 0;
    if (line && s->lv_arm && !--s->lv_arm) {
        drop = s->lv_tense != 0;
        s->lv_tense = 0;
        s->lv_drops++;
        s->lv_tail = (uint8_t)bar;
    }
    bk_song_count(s, line, drop);
    if (s->sg_try || (s->sg_n && !s->sg_hold && !drop)) {
        const sg_part_t *p = &s->sg[s->sg_try ? SG_PARTS : s->sg_at];
        const uint32_t bars = (uint32_t)sg_bars(p), all = bars * bar;
        const uint32_t left = s->sg_try ? bars - s->step_tick / bar % bars : s->sg_left;
        const uint32_t gone = left * bar - at < all ? all - (left * bar - at) : 0u;    /* sixteenths of it */
        const int half = bars > 1 && gone * 2u >= all;
        mute = p->mute[half];
        kit = p->kit[half];
        if (left == 1 && p->lead & SG_ROLL && kits & ~s->mute) {   /* (the drums come back with the roll alone) */
            mute &= ~kits;
            kit = 0;
            fx = 1u << PX_BUILD;
        }
        if (left <= (bars > 1 ? 2u : 1u) && p->lead & SG_RISE) {
            const uint32_t rise = bars > 1 ? 2 : 1;
            s->rise_kind = 1;
            s->rise_at = (uint16_t)((rise - left) * bar + at);
            s->rise_len = (uint16_t)(rise * bar);
        } else if (s->sg_tail && at < 8) {
            s->rise_kind = 2;
            s->rise_at = (uint16_t)at;
            s->rise_len = 8;
        }
        if (p->x & SX_TIGHT) {
            tight = (p->x & SX_TIGHT) - 1;
            x = (int)(10u + 90u * (gone + 1u) / all);
        }
        if (p->x & SX_FLOOR)
            fx |= 1u << PX_FLOOR;
        land = p->x & SX_LAND && !gone && (line || !s->step_tick);
        hats = p->x & SX_HATS && at % 4 == 2;
        if (left == 1 && p->lead & SG_REST && bar - at <= 4u) {     /* a breath */
            mute = 0xFF;
            fx = 0;
            s->rise_kind = 0;
            land = hats = 0;
        }
    }
    const int was_tight = s->sg_tense != 0;
    s->sg_tense = (uint8_t)(x > 100 ? 100 : x);
    if (s->lv_tense) {
        tight = s->lv_kind;
        x = s->lv_tense;
    }
    if (land && s->step_tick)
        s->lv_tail = (uint8_t)bar;
    if (drop || (was_tight && !x))
        bk_live_filter(s, o);           /* (all of it on this very sixteenth) */
    if (x && mute != 0xFF) {
        const int k = tight % LV_KINDS;
        const unsigned bass = s->hm.band.bass ? 1u << (s->hm.band.bass - 1) : 2u;
#define LV_FROM(what) (lv_kinds[k].what && x >= lv_kinds[k].what)
        if (LV_FROM(roll))
            fx |= 1u << PX_BUILD;
        if (LV_FROM(stutter))
            fx |= 1u << PX_STUTTER | 1u << (PX_MEL + PX_STUTTER);
        else if (LV_FROM(hang))
            fx |= 1u << PX_REPEAT | 1u << (PX_MEL + PX_REPEAT);
        if (LV_FROM(kick))
            kit |= 1u;
        if (LV_FROM(drums))
            mute |= kits;
        if (LV_FROM(bass))
            mute |= bass;
#undef LV_FROM
        if (lv_kinds[k].noise) {
            s->rise_kind = 1;
            s->rise_at = (uint16_t)(x * lv_kinds[k].noise / 100);
            s->rise_len = 100;
        }
        if (s->lv_arm == 1 && bar - at <= 4u * s->lv_rest) {   /* a breath before it lands */
            mute = 0xFF;
            fx = 0;
            s->rise_kind = 0;
        }
    } else if (s->lv_tail && mute != 0xFF) {
        s->rise_kind = 2;
        s->rise_at = (uint16_t)(bar - s->lv_tail);
        s->rise_len = (uint16_t)bar;
        s->lv_tail--;
    }
    s->sb_mute = (uint8_t)mute;
    s->sb_kit = (uint8_t)kit;
    /* a chord or a bass that was silent comes in now, not with the next chord */
    if (was & ~mute & ((s->hm.out ? 1u << (s->hm.out - 1) : 0u) | (s->hm.band.bass ? 1u << (s->hm.band.bass - 1) : 0u)))
        s->hm.again = 1;
    if (fx != s->bk_fx) {
        s->bk_fx = fx;
        punch_update(s, o);
    }
    const unsigned heard = kits & ~s->mute & ~mute;
    if (drop || (land && s->step_tick))
        bk_land(s, heard, o);
    else if (hats)
        for (int t = 0; t < NTRK; t++)
            if (heard & 1u << t) {
                emit_drum(s, t, 3, 96, 0, TAG_FILL, six_q8(s) * 2u, o);
                break;
            }
}
