// SPDX-License-Identifier: MPL-2.0
/* MYCEL's song and Live, in the sequencer (included by seq.c): both leave the loop as it is and only say what of it is
 * heard, sixteenth by sixteenth, through the overlay mutes sb_mute / sb_kit.
 * Song: the loop by turns as a quiet part (some of it silent) and whole, so many bars each; a roll or a riser may lead back.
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
    const int top = lv_kinds[s->lv_kind % LV_KINDS].filter, x = s->lv_tense;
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
    s->sg_part = s->sg_jump = s->sg_left = 0;
    s->lv_tense = s->lv_arm = s->lv_tail = 0;
}
/* the bars of the song: which part, how many of it to come, this one counted */
static void bk_song_count(seq_t *s, int line, int drop)
{
    const int jump = s->sg_jump, part = jump == SG_FULL ? 0 : 1, late = s->in_bar != 0;
    if (!s->sg_soft || s->sg_hold || drop) {
        s->sg_part = 0;
        s->sg_left = s->sg_full;
        s->sg_jump = 0;
    } else if (!s->step_tick || (jump && (jump != SG_LEAD || line))) {
        s->sg_part = (uint8_t)part;
        s->sg_left = (uint8_t)(!part ? s->sg_full + late : jump == SG_LEAD && s->step_tick ? 1 : s->sg_soft + late);
        s->sg_jump = 0;                 /* (in the middle of a bar: its rest comes on top) */
    } else if (line && s->sg_left > 1)
        s->sg_left--;
    else if (line) {
        s->sg_part ^= 1u;
        s->sg_left = s->sg_part ? s->sg_soft : s->sg_full;
    }
}
static void bk_song_tick(seq_t *s, int line, const seq_sink_t *o)
{
    const uint32_t bar = bar_now(s), at = s->in_bar;
    const unsigned kits = bk_kits(s), was = s->sb_mute;
    unsigned mute = 0, kit = 0, fx = 0;
    int drop = 0;
    if (line && s->lv_arm && !--s->lv_arm) {
        drop = s->lv_tense != 0;
        s->lv_tense = 0;
        s->lv_drops++;
        s->lv_tail = (uint8_t)bar;
        bk_live_filter(s, o);           /* (all of it on this very sixteenth) */
    }
    bk_song_count(s, line, drop);
    if (s->sg_part) {
        const uint32_t rise = s->sg_soft > 1 ? 2 : 1;
        mute = s->sg_mute;
        kit = s->sg_kit;
        if (s->sg_left == 1 && s->sg_lead & 1u && kits & ~s->mute) {   /* (the drums come back with the roll alone) */
            mute &= ~kits;
            kit = 0;
            fx = 1u << PX_BUILD;
        }
        if (s->sg_left <= rise && s->sg_lead & 2u) {
            s->rise_kind = 1;
            s->rise_at = (uint16_t)((rise - s->sg_left) * bar + at);
            s->rise_len = (uint16_t)(rise * bar);
        }
    } else if (s->sg_soft && s->sg_lead & 2u && s->sg_left == s->sg_full && at < 8) {
        s->rise_kind = 2;
        s->rise_at = (uint16_t)at;
        s->rise_len = 8;
    }
    if (s->lv_tense) {
        const int k = s->lv_kind % LV_KINDS, x = s->lv_tense;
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
    } else if (s->lv_tail) {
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
    for (int t = 0; t < NTRK && drop; t++)
        if (kits & ~s->mute & ~mute & 1u << t) {            /* it lands: the kick, and the open hat as a cymbal */
            fill_hit(s, t, 0, 127, o);
            emit_drum(s, t, 3, 127, 0, TAG_FILL, six_q8(s) * 4u, o);
            break;
        }
}
