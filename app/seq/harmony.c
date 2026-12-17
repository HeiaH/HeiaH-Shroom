// SPDX-License-Identifier: MPL-2.0
/* Included by seq.c. One chord per grid event, no allocations or retuning of
 * voices belonging to the sequencer. The conductor underneath keeps running. */
enum { H_M, H_m, H_M7, H_m7, H_7, H_half, H_flat9, H_M9, H_m9, H_9, H_sus, H_power, H_13 };
const char *const hm_suffix[] = {"","m","maj7","m7","7","m7b5","7b9","maj9","m9","9","sus4","5","13"};
/* Four conductor voices. Keep 3 and 7 for extended chords, omit the fifth. */
static const uint8_t hm_shape[][4] = {
    {0,4,7},{0,3,7},{0,4,7,11},{0,3,7,10},{0,4,7,10},{0,3,6,10},
    {0,4,10,13},{0,4,11,14},{0,3,10,14},{0,4,10,14},{0,5,7},{0,7},{0,4,10,21}
};
#define HC(n,q) ((n) | (H_##q << 4))
const hm_move_t hm_moves[HM_MOVES] = {
    {"Jazz","ii V I",0,0,3,{HC(2,m7),HC(7,7),HC(0,M7)}},
    {"Jazz","Turn",0,0,4,{HC(0,M7),HC(9,7),HC(2,m7),HC(7,7)}},
    {"Jazz","ii V i",0,1,3,{HC(2,half),HC(7,flat9),HC(0,m9)}},
    {"Soul","Down",1,0,4,{HC(5,M9),HC(4,m7),HC(2,m9),HC(0,M9)}},
    {"Soul","Back",1,0,3,{HC(5,m7),HC(10,7),HC(0,M9)}},
    {"R&B","Slow",2,0,4,{HC(9,m9),HC(5,M7),HC(0,M7),HC(7,7)}},
    {"R&B","Loop",2,0,4,{HC(2,m9),HC(7,7),HC(4,m7),HC(9,7)}},
    {"Blues","12",3,0,12,{HC(0,7),HC(0,7),HC(0,7),HC(0,7),HC(5,7),HC(5,7),HC(0,7),HC(0,7),HC(7,7),HC(5,7),HC(0,7),HC(7,7)}},
    {"Blues","IV",3,0,4,{HC(0,7),HC(5,7),HC(0,7),HC(0,7)}},
    {"Rock","Mixo",4,0,3,{HC(0,M),HC(10,M),HC(5,M)}},
    {"Rock","Power",4,1,4,{HC(0,power),HC(3,power),HC(5,power),HC(10,power)}},
    {"Pop","Axis",5,0,4,{HC(0,M),HC(7,M),HC(9,m),HC(5,M)}},
    {"Pop","Four",5,0,4,{HC(9,m),HC(5,M),HC(0,M),HC(7,M)}},
    {"EDM","Lift",6,1,4,{HC(0,m),HC(5,M),HC(3,M),HC(10,M)}},
    {"EDM","Fest",6,1,4,{HC(0,m),HC(8,M),HC(3,M),HC(10,M)}},
    {"Film","Wide",7,1,4,{HC(0,m),HC(8,M),HC(3,M),HC(5,m)}},
    {"Film","Dark",7,1,4,{HC(0,m),HC(10,M),HC(8,M),HC(7,flat9)}},
    {"Gospel","Pass",8,0,4,{HC(2,m7),HC(7,7),HC(4,m7),HC(9,7)}},
    {"Gospel","Amen",8,0,3,{HC(5,M7),HC(5,m7),HC(0,M9)}},
    /* Bridge: PRESETS gives the destination. No implicit change of project key. */
    {"Bridge","I",9,0,1,{HC(0,M7)}},
    {"Bridge","i",9,1,1,{HC(0,m9)}},
    {"Bridge","V I",9,0,2,{HC(7,7),HC(0,M9)}},
    {"Bridge","V i",9,1,2,{HC(7,flat9),HC(0,m9)}},
    {"Bridge","ii V I",9,0,3,{HC(2,m7),HC(7,7),HC(0,M9)}},
    {"Bridge","ii V i",9,1,3,{HC(2,half),HC(7,flat9),HC(0,m9)}},
    {"Bridge","sub I",9,0,3,{HC(2,m7),HC(1,7),HC(0,M9)}},
    {"Bridge","sub i",9,1,3,{HC(2,half),HC(1,7),HC(0,m9)}}
};
#undef HC

uint8_t hm_chord(hm_block_t b, unsigned index)
{
    const hm_move_t *m = &hm_moves[b.move];
    int v = m->chord[index % m->count], q = v >> 4;
    if (b.color && q != H_half && q != H_flat9 && q != H_power) {
        static const uint8_t colors[][3] = {
            {H_M,H_m,H_M},{H_M7,H_m7,H_7},{H_M9,H_m9,H_9},{H_sus,H_sus,H_sus},{H_M9,H_m9,H_13}
        };
        q = colors[b.color-1][q == H_7 ? 2 : q == H_m || q == H_m7 || q == H_m9];
    }
    return (uint8_t)((q << 4) | ((v & 15) + b.root) % 12);
}

#define TAG_HM 0x500u
static void hm_release(seq_t *s, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    for (uint32_t w = h->sounding; w; w >>= 8) {
        int n = (int)(w & 255);
        player_note_off(s, h->track, n, TAG_HM | (unsigned)n, o);
    }
    h->sounding = 0;
}
static void hm_end(seq_t *s, const seq_sink_t *o)
{
    hm_release(s,o);
    s->hm.active = HM_IDLE;
    s->hm.word = s->hm.prior = 0;
    s->hm.remaining = 0;
}

/* Place each chord tone in a compact register. Rotate the inversion to
 * minimize motion between adjacent voicings. Root remains separate for bass. */
static uint32_t hm_voicing(uint8_t chord, uint32_t prev)
{
    uint8_t note[4];
    int count = 0, cost = 999;
    uint32_t best = 0;
    for (int i=0; i<4; i++) {
        int n = hm_shape[chord >> 4][i];
        if (i && !n) break;
        note[count++] = (uint8_t)(54 + ((chord & 15) + n + 6) % 12);
    }
    uint32_t sorted = chord_word(note,count);
    for (int start=0; start<count; start++) {
        int score = 0;
        uint32_t word = 0;
        for (int i=0; i<count; i++) {
            int idx = (start+i) % count;
            int n = ((sorted >> (8*idx)) & 255) + (idx < start ? 12 : 0);
            int before = (prev >> (8*i)) & 255;
            int d = n - (before ? before : 56+4*i);
            score += d < 0 ? -d : d;
            word |= (uint32_t)n << (8*i);
        }
        if (score < cost) cost = score, best = word;
    }
    return best;
}
static void hm_sound(seq_t *s, uint8_t chord, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    hm_release(s,o);
    h->chord = chord;
    uint32_t voiced = hm_voicing(chord,h->prior);
    h->prior = voiced;
    uint8_t notes[4] = {0};
    for (int i=0; i<4; i++) {
        int v = hm_shape[chord >> 4][i];
        if (!i || v) notes[i] = (uint8_t)(60 + (chord & 15) + v);
    }
    h->word = chord_word(notes,4);
    s->brain_hit++;
    int t = h->out - 1;
    if (t < 0 || t >= NTRK || is_drum(s,t) || s->par[t][TP_ENGINE] == EG_MIDI ||
        s->par[t][TP_ENGINE] == EG_SLICE || trk_off(s,t) || (s->mute >> t & 1u) || punch_muted(s,t)) return;
    h->track = (uint8_t)t;
    h->sounding = voiced;
    for (uint32_t w=h->sounding; w; w >>= 8) {
        int n = (int)(w & 255);
        player_note_on(s,t,n,86,0,TAG_HM | (unsigned)n,o);
    }
}
static void hm_tick(seq_t *s, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    if (!s->in_bar && (h->request == HM_MOVE || h->request == HM_CHAIN)) {
        h->run = h->queued;
        h->active = h->request;
        h->request = 0;
        h->slot = h->pos = 0;
    } else {
        if (h->active != HM_MOVE && h->active != HM_CHAIN) return;
        if (--h->left) return;
        if (++h->pos >= hm_moves[h->run.block[h->slot].move].count) {
            h->pos = 0;
            h->slot = (uint8_t)((h->slot+1) % h->run.count);
        }
    }
    hm_block_t b = h->run.block[h->slot];
    h->left = (uint8_t)(b.time < 2 ? 4u << b.time : bar_now(s) << (b.time-2));
    hm_sound(s,hm_chord(b,h->pos),o);
}
static void hm_poll(seq_t *s, uint32_t samples, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    if (h->request == HM_OFF) {
        h->request = 0;
        hm_end(s,o);
    } else if (h->request == HM_PREVIEW) {
        h->request = 0;
        if (!s->playing) {
            h->active = HM_PREVIEW;
            h->remaining = SEQ_FS;
            hm_sound(s,h->audition,o);
        }
    } else if (h->active == HM_PREVIEW) {
        if (s->playing || h->remaining <= samples) hm_end(s,o);
        else h->remaining -= samples;
    }
    if (h->sounding && (h->out != h->track+1 || (s->mute >> h->track & 1u) ||
        trk_off(s,h->track) || punch_muted(s,h->track))) hm_release(s,o);
}
