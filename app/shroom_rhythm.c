// SPDX-License-Identifier: MPL-2.0
/* Print a variation into an unused pattern, then use the normal bar cue.
 * A cell is an eighth. Read only the source, especially at the wrap. */
static int rh_hit(const step_t *s, unsigned drum)
{
    return drum ? (kit_mask(s)&drum)!=0 : !step_empty(s);
}
static int rh_place(const tpat_t *src, int i, unsigned drum, int r)
{
    const int n=tp_len(src);
    if (i&1) return i;
    int j=((i>>1)+(r==RH_PULL32 ? 8 : 0))&15;
    int shift=0;
    if (j==0) shift=4;                         /* first beat on the two side */
    else if (j==8 || j==12) shift=2;           /* one or three on the three side */
    else if ((j==3 || j==10) &&
             !rh_hit(ui_step(src,(i+1)%n),drum) &&
             !rh_hit(ui_step(src,(i+2)%n),drum)) shift=2;
    for (int k=1;k<=shift;k++)
        if (rh_hit(ui_step(src,(i+n-k)%n),drum)) return i;
    return i-shift;
}
/* T1 kit keys 1 and 2. Work in sixteenths so an off-grid kick stays put.
 * Keep the bass line's durations and dynamics independent of the kit. */
static int rh_pair(const tpat_t *kit, int i, int r)
{
    int n=tp_len(kit);
    i%=n;
    unsigned now=kit_mask(ui_step(kit,i));
    if (r==RH_ANSWER) {
        if (!(i&15) && (now&1)) return 1;
        return !(now&3) && !(kit_mask(ui_step(kit,(i+n-1)%n))&3) &&
               kit_has(ui_step(kit,(i+n-2)%n),1);
    }
    if (!(now&1)) return 0;
    if (r==RH_SPACE)
        while (i&7) if (kit_has(ui_step(kit,--i),1)) return 0;
    return 1;
}
/* Two on-beat anchors, one optional upbeat. Never replace a note or
 * decorate a chord. Snapshot the conductor once for the entire pattern. */
static int rh_figure(const tpat_t *src, int i, int key, int scale)
{
    int n=tp_len(src);
    const step_t *a=ui_step(src,(i+n-2)%n), *b=ui_step(src,(i+2)%n);
    int x=a->note[0], y=b->note[0];
    if (!x || !y || a->nudge || b->nudge || a->len>8) return 0;
    for (int k=1;k<SN;k++) if (a->note[k] || b->note[k]) return 0;
    for (int j=i-1;j<=i+1;j++) if (!step_empty(ui_step(src,j%n))) return 0;
    if (scale_snap(x,key,scale)!=x || scale_snap(y,key,scale)!=y) return 0;
    int dir=y<x ? -1 : 1;
    int mid=scale_step(x,key,scale,dir);
    if (x==y) return mid>x ? mid : 0;
    return (mid-x)*dir>0 && (y-mid)*dir>0 && scale_step(mid,key,scale,dir)==y ? mid : 0;
}
static unsigned rh_lights(int t)
{
    int r=ui.pick_rhythm+1;
    if (r<RH_PULL23 || t>=NTRK) return rh_mask(r);
    if (r==RH_FIGURE) {
        if (is_drum(t) || pat_none(t)) return 0;
        unsigned bits=0;
        const tpat_t *pat=tpat(t);
        for (int i=0;i<32;i+=2)
            if (!step_empty(ui_step(pat,i%tp_len(pat))) ||
                ((i&2) && rh_figure(pat,i,seq.brain_key,seq.brain_scale))) bits|=1u<<(i/2);
        return bits;
    }
    if (r>=RH_KICK) {
        if (!t || is_drum(t) || !is_drum(0) || pat_none(0)) return 0;
        unsigned bits=0;
        for (int i=0;i<32;i++) if (rh_pair(tpat(0),i,r)) bits|=1u<<(i/2);
        return bits;
    }
    const tpat_t *src=tpat(t);
    int n=tp_len(src);
    unsigned drum=is_drum(t) ? 1u<<(ui.dsound%NDRUM) : 0, m=0;
    for (int i=0;i<32;i+=2)
        if (rh_hit(ui_step(src,i%n),drum))
            m |= 1u<<(((rh_place(src,i,drum,r)+32)/2)&15);
    return m;
}
/* A blank arrangement slot, with no page, settings, locks or scene reference.
 * In particular an automation-only pattern is not an empty destination. */
static int rh_slot(int t)
{
    tpat_t blank;
    pattern_init(&blank);
    unsigned taken=1u<<cur_pat(t);
    for (int k=0;k<NSCENE;k++) {
        int p=pats.scene[k].pat[t];
        if (pats.scene[k].used && p<NPATT) taken|=1u<<p;
    }
    for (int k=0;k<NLANE;k++) {
        const lane_t *l=&pats.lane[k];
        if (l->used && l->trk==t && l->pat<NPATT) taken|=1u<<l->pat;
    }
    for (int k=0;k<NSEQT;k++)
        if (wv_from(k)==t+1) taken|=1u<<wv_pat(k);
    for (int p=0;p<NPATT;p++)
        if (!(taken>>p&1u) && !memcmp(&blank,&pats.pat[t][p],sizeof blank)) return p;
    return -1;
}
static void rhythm_make(rh_plan_t *hear)
{
    int t=sel_trk(), r=ui.pick_rhythm+1;
    if (t<0 || t>=NTRK || recording() || pat_none(t) || cued_pat(t)!=cur_pat(t) || ui.held) {
        say_no("RHYTHM","check pattern / REC");
        return;
    }
    const tpat_t *src=tpat(t);
    int n=tp_len(src), len=n==16 ? 32 : n, pull=r==RH_PULL23 || r==RH_PULL32;
    if (pats.song.meter!=MET_44 || src->scale!=TS_1 || src->lstart || (src->lend && src->lend<n) || len%32) {
        say_no("4/4 x1","1 or even bars");
        return;
    }
    const tpat_t *kit=0;
    if (r==RH_FIGURE) {
        if (is_drum(t) || proj.trk[t].par[TP_ENGINE]==EG_SLICE) { say_no("FIGURE","use melody"); return; }
    } else if (r>=RH_KICK) {
        if (!t || is_drum(t) || !is_drum(0) || pat_none(0) || cued_pat(0)!=cur_pat(0)) {
            say_no("NEED T1 KIT","select bass"); return;
        }
        kit=tpat(0);
        int kit_len=tp_len(kit);
        if (kit->scale!=TS_1 || kit->lstart || (kit->lend && kit->lend<kit_len) ||
            (kit_len!=16 && kit_len%32) || (len%kit_len && kit_len%len)) {
            say_no("T1 LENGTH","check loop"); return;
        }
        if (kit_len>len) len=kit_len;
    }
    for (int k=0;k<NLANE;k++) {
        const lane_t *l=&pats.lane[k];
        if (l->used && ((l->trk==t && l->pat==cur_pat(t)) || (kit && !l->trk && l->pat==cur_pat(0)))) {
            say_no("RHYTHM","use unlocked pattern");
            return;
        }
    }
    const unsigned drum=is_drum(t) ? 1u<<(ui.dsound%NDRUM) : 0;
    if (kit) {
        int any=0;
        for (int i=0;i<tp_len(kit);i++) {
            const step_t *k=ui_step(kit,i);
            if (k->comp || k->comp2 || k->cond) { say_no("T1","use plain steps"); return; }
            any |= rh_pair(kit,i,r);
        }
        if (!any) { say_no("NO MATCH","check kick"); return; }
    }
    int has=0, next=0, moved=0;
    for (int i=0;i<n;i++) {
        const step_t *s=ui_step(src,i);
        if (s->comp || s->comp2 || s->cond) { say_no("RHYTHM","use plain steps"); return; }
        has |= rh_hit(s,drum);
    }
    tpat_t *dst=0;
    int to=0;
    if (hear) {
        hear->group=0;
        hear->track=(uint8_t)t;
        hear->scene=seq.scene;
        hear->pat=seq.ppat[t];
        hear->kit=seq.ppat[0];
        hear->mode=(uint8_t)r;
        hear->len=(uint16_t)len;
        hear->base=(step_t){.vel=100, .note={(uint8_t)clampi(key_note(WHITE_K[4]),1,127)}};
        for (int i=0;i<len;i++) hear->at[i]=&STEP_NONE;
    } else {
        to=rh_slot(t);
        if (to<0) { say_no("NO FREE PATTERN",0); return; }
        if (pat_pages_free(&pats)<(len+PAGE_STEPS-1)/PAGE_STEPS) { say_no("NO ROOM",0); return; }
        dst=&pats.pat[t][to];
        *dst=*src;
        memset(dst->pg,0,sizeof dst->pg);
        dst->lend=0;
        tp_len_set(dst,len);
        for (int i=0;i<len;i+=PAGE_STEPS) {
            pat_stw(&pats,dst,i);
            if (!pat_has(dst,i)) { pattern_init(dst); say_no("NO ROOM",0); return; }
        }
        if (drum) for (int i=0;i<len;i++) {
            step_t *d=pat_stw(&pats,dst,i);
            *d=*ui_step(src,i%n);
            kit_set(d,kit_mask(d)&~drum);
        }
    }
    int key=seq.brain_key, scale=seq.brain_scale;
    for (int i=0;i<len;i++) {
        if (r==RH_FIGURE) {
            step_t *d=pat_stw(&pats,dst,i);
            *d=*ui_step(src,i%n);
            if ((i&3)==2) {
                int pitch=rh_figure(src,i,key,scale);
                if (pitch) {
                    int vel=ui_step(src,(i-2)%n)->vel;
                    *d=(step_t){.note={(uint8_t)pitch},.len=6,.vel=(uint8_t)(vel*3/4+1)};
                    moved=1;
                }
            }
            continue;
        }
        int pos=i;
        const step_t *s=0;
        if (pull) {
            s=ui_step(src,i%n);
            if (!rh_hit(s,drum)) continue;
            pos=(rh_place(src,i,drum,r)+len)%len;
            moved |= pos!=i;
        } else {
            if (kit) {
                if (!rh_pair(kit,i,r)) continue;
            } else if ((i&1) || !(rh_mask(r)>>((i/2)&15)&1u)) continue;
            if (has) {
                do {
                    s=ui_step(src,next);
                    next=(next+1)%n;
                } while (!rh_hit(s,drum));
            }
        }
        if (hear) {
            hear->at[pos]=s ? s : &hear->base;
            continue;
        }
        step_t *d=pat_stw(&pats,dst,pos);
        if (drum && kit_mask(d)) kit_set(d,kit_mask(d)|drum); /* shared velocity stays */
        else {
            if (s) *d=*s;                         /* pitch bundle, length, velocity, nudge */
            else d->vel=100;
            if (drum) kit_set(d,drum);
            else if (!s) d->note[0]=(uint8_t)clampi(key_note(WHITE_K[4]),1,127);
        }
    }
    if (hear) {
        __asm__ volatile ("" ::: "memory");  /* publish only after the last entry */
        seq.rh_next=hear;
        return;
    }
    if (r==RH_FIGURE && !moved) { pattern_init(dst); say_no("NO FIGURE","try C E E G"); return; }
    if (pull && !moved) { pattern_init(dst); say_no("NO SPACE","no notes moved"); return; }
    undo_run(U_RHYTHM,t,cur_scene(),cur_pat(t),0);
    pattern_pick(t,to);
    char name[8];
    num_s((uint32_t)to+1,s_chr(name, 'P'));
    say(ui_label(rh_names, r),name);
}

/* GROOVE uses only the existing kit and notes. One attack per chosen
 * quarter for the upper parts. Prefer the other eighth to doubling a
 * bass/stab onset. Lead calls in bar one, Keys or an ARP answers in two. */
_Static_assert(NTRK==8 && PAT_STEPS>=32*NTRK && PAGE_STEPS>=32, "groove bank");
enum { GV_NONE, GV_BASS, GV_STAB, GV_CALL, GV_REPLY };
static int groove_part(int t)
{
    if (is_drum(t) || proj.trk[t].par[TP_ENGINE]==EG_SLICE) return GV_NONE;
    int role=role_at(t);
    if (role==ROLE_BASS) return GV_BASS;
    if (pl_type(t)==PL_ARP || role==ROLE_KEYS) return GV_REPLY;
    if (role==ROLE_CHORD) return GV_STAB;
    return role==ROLE_LEAD ? GV_CALL : GV_NONE;
}
static unsigned groove_fit(unsigned cells, unsigned taken)
{
    unsigned hits=0;
    for (int i=0;i<16;i++) if (cells>>i&1u) {
        unsigned a=1u<<(2*i), b=1u<<(2*(i^1));
        /* Both eighths taken: leave a sixteenth of air after a hit. */
        hits|=!(taken&a) ? a : !(taken&b) ? b : a<<1;
    }
    return hits;
}
static int groove_valid(const rh_plan_t *g)
{
    if (g->scene!=seq.scene || seq.cue<NSCENE || recording() || (seq.song_on && playing())) return 0;
    for (int t=0;t<NTRK;t++) if ((!t && g->stride) || (g->group>>t&1u))
        if (pat_none(t) || g->source[t]!=cur_pat(t) || cued_pat(t)!=cur_pat(t)) return 0;
    return 1;
}
/* One bit per sixteenth, bit 0 = bar one's downbeat. Four upper
 * masks select attacks, never pitches. Keep the project's kit, roles,
 * chords, Conductor, ARP clock and tempo. No project data in this table. */
typedef struct {
    uint32_t kick, snare, hat, parts[4];  /* bass, chord, call, reply */
} groove_style_t;
static const groove_style_t groove_styles[] = {
    /* House */
    {0x11111111u, 0x10101010u, 0x44444444u,
     {0x24444444u, 0x40822082u, 0x00000921u, 0x09210000u}},
    /* Neo Soul */
    {0x44090441u, 0x10101010u, 0x4d656565u,
     {0x44094241u, 0x20842108u, 0x00008424u, 0x82220000u}},
};

/* The first three kit slots are the rhythm section. Keep every other
 * percussion hit at its own position, including slots 9..11. A step
 * carries one velocity and nudge shared by all its kit sounds. */
static void groove_kit(rh_plan_t *g, const tpat_t *kit, const groove_style_t *style)
{
    int neo=g->mode==GV_NEO;
    for (int i=0;i<32;i++) {
        const step_t *s=ui_step(kit,i%tp_len(kit));
        unsigned m=(style->kick>>i&1u) | ((style->snare>>i&1u)<<1) | ((style->hat>>i&1u)<<2);
        step_t *d=&g->drums[i];
        *d=*s;
        kit_set(d,(kit_mask(s)&~7u)|m);
        if (m) {
            d->vel=(uint8_t)(m&1 ? (i%16 ? 107 : 118) : m&2 ? 103 : (i&1 ? 54 : 83));
            d->nudge=(int8_t)(!neo || (m&1) ? 0 : m&2 ? 3 : (i&1 ? 4 : 1));
        }
        g->at[i]=step_empty(d) ? &STEP_NONE : d;
    }
    g->group=1;
}

static void groove_plan(rh_plan_t *g, int r)
{
    const tpat_t *kit=tpat(0);
    const groove_style_t *style=r>=GV_HOUSE ? &groove_styles[r-GV_HOUSE] : 0;
    unsigned hits[5]={0};
    g->group=0;
    g->track=0;
    g->mode=(uint8_t)r;
    g->scene=seq.scene;
    g->kit=seq.ppat[0];
    g->len=g->stride=32;
    if (!is_drum(0) || pat_none(0)) { say_no("GROOVE","need T1 kit"); return; }
    for (int t=0;t<NTRK;t++) {
        g->source[t]=seq.ppat[t];
        int part=groove_part(t);
        if (t && (!part || pat_none(t))) continue;
        const tpat_t *src=tpat(t);
        int n=tp_len(src), any=0, complex=0;
        for (int i=0;i<n;i++) {
            const step_t *s=ui_step(src,i);
            any|=!step_empty(s);
            complex|=s->comp || s->comp2 || s->cond;
        }
        if (t && !any) continue;
        if (pats.song.meter!=MET_44 || (n!=16 && n!=32) || src->scale!=TS_1 ||
            src->lstart || (src->lend && src->lend<n)) {
            say_no(TRACK_NAME[t],"4/4 x1 1-2 bars"); return;
        }
        if (complex || pl_type(t)==PL_RAND || lanes_get(t,cur_pat(t),0,0)) {
            say_no(TRACK_NAME[t],"use plain steps"); return;
        }
        if (!t) {
            g->phase[0]=0;
            if (style) {
                groove_kit(g,kit,style);
                for (int j=1;j<=GV_REPLY;j++) hits[j]=style->parts[j-1];
                continue;
            }
            for (int i=0;i<32;i++) if (rh_pair(kit,i,r)) hits[GV_BASS]|=1u<<i;
            if (!hits[GV_BASS]) { say_no("NO MATCH","check kick"); return; }
            hits[GV_STAB]=groove_fit(rh_mask(RH_STOPS),hits[GV_BASS]);
            unsigned taken=hits[GV_STAB]|hits[GV_BASS];
            hits[GV_CALL]=groove_fit(rh_mask(RH_HOOK)&255u,taken);
            hits[GV_REPLY]=groove_fit((rh_mask(RH_HOOK)&255u)<<8,taken);
            continue;
        }
        g->group|=(uint8_t)(1u<<t);
        if (part==GV_BASS) g->track=(uint8_t)t;
        /* nstep can differ by a bar following individual pattern changes. */
        g->phase[t]=playing() ? (uint8_t)((seq.t[0].nstep-seq.t[t].nstep+8u)&16u) : 0;
        int next=0, count=0;
        for (int i=0;i<32;i++) {
            const step_t *s=&STEP_NONE;
            if (hits[part]>>i&1u) {
                do {
                    s=ui_step(src,next);
                    next=(next+1)%n;
                } while (step_empty(s));
                if (style || part!=GV_BASS) {
                    if (count>=8) { say_no("GROOVE","too many hits"); return; }
                    step_t *d=&g->gates[t-1][count++];
                    *d=*s;
                    int cap=part==GV_REPLY ? 8 : 6;
                    if (style) {
                        int neo=r==GV_NEO;
                        /* Short house stabs; neo leaves room for a delayed
                         * backbeat and softer pickups. Keep the input dynamics. */
                        if (part!=GV_REPLY) cap=neo ? 9 : part==GV_STAB ? 4 : 6;
                        d->nudge=(int8_t)(neo ? ((i&1) ? 4 : part==GV_BASS ? 0 : 2) : 0);
                        if (neo && (i&1)) d->vel=(uint8_t)(d->vel-d->vel/5);
                    }
                    if (!d->len || d->len>cap) d->len=(uint8_t)cap;
                    s=d;
                }
            }
            g->at[t*32+i]=s;
        }
    }
    if (!g->track && !style) { say_no("GROOVE","need bass notes"); return; }
    if (!groove_valid(g)) { say_no("GROOVE","check scene / REC"); return; }
    __asm__ volatile ("" ::: "memory");
    seq.rh_next=g;
}

/* Reserve every destination before filling any. The audio interrupt
 * never sees a partially selected group. Undo swaps scene references. */
/* One monophonic bar is the call. Borrow it verbatim, then build only
 * four distinct answers. Reprise bars reuse pointers. No pattern pages
 * or audio-thread work for composing a phrase. */
static void melody_plan(rh_plan_t *g, int t, int r)
{
    if (t<0 || t>=NTRK || pat_none(t) || is_drum(t) ||
        proj.trk[t].par[TP_ENGINE]==EG_SLICE || pl_type(t)!=PL_OFF) {
        say_no("MELODY","use notes / ARP off"); return;
    }
    const tpat_t *src=tpat(t);
    int n=tp_len(src);
    if (n!=16 || pats.song.meter!=MET_44 || src->scale!=TS_1 ||
        src->lstart || (src->lend && src->lend<n)) {
        say_no("MELODY","1 bar 4/4 x1"); return;
    }
    if (lanes_get(t,cur_pat(t),0,0)) { say_no("MELODY","remove locks"); return; }
    uint8_t notes[16];
    int count=0,last=0;
    for (int i=0;i<16;i++) {
        const step_t *s=ui_step(src,i);
        if (s->comp || s->comp2 || s->cond) { say_no("MELODY","use plain steps"); return; }
        if (step_empty(s)) continue;
        for (int k=1;k<SN;k++) if (s->note[k]) { say_no("MELODY","one note / step"); return; }
        notes[count++]=s->note[0];
        last=i;
    }
    if (!count) { say_no("MELODY","add notes first"); return; }
    g->group=(uint8_t)(1u<<t);
    g->source[t]=cur_pat(t);
    g->track=(uint8_t)t;
    g->phase[t]=g->stride=0;
    g->scene=seq.scene;
    g->kit=seq.ppat[0];
    g->mode=(uint8_t)r;
    if (!groove_valid(g)) { say_no("MELODY","check scene / REC"); return; }
    int mode=(r-GV_MELODY)%3, bars=2<<((r-GV_MELODY)/3);
    int key=seq.brain_key, scale=seq.brain_scale;
    g->len=(uint16_t)(16*bars);
    for (int i=0;i<g->len;i++) g->at[i]=&STEP_NONE;
    for (int b=0;b<bars;b++) {
        int j=0;
        for (int i=0;i<16;i++) {
            const step_t *s=ui_step(src,i);
            if (step_empty(s)) continue;
            int pos=b*16+i;
            if (!(b&1)) { g->at[pos]=s; continue; }
            step_t *d=&g->melody[b/2][j];
            *d=*s;
            /* Echo recedes, Lift arches up in scale degrees. Reply
             * reverses the targets and leaves a breath before answering
             * when an eighth of space is available. End on the call. */
            d->vel=(uint8_t)((s->vel*(mode ? 7 : 6-b/4)+7)/8);
            if (mode) {
                int pitch=mode==1 ? notes[j] : notes[count-1-j];
                int shift=mode==1 ? (b==3 ? 2 : 1) : (b==3 || count==1 ? -1 : b==5);
                if (b==bars-1 && j==count-1 && count>1) shift=0;
                int note=scale_step(pitch,key,scale,shift);
                if (note>0 && scale_snap(note,key,scale)==note) d->note[0]=(uint8_t)note;
                if (mode==2 && last<14) pos+=2;
            }
            g->at[pos]=d;
            j++;
        }
    }
    __asm__ volatile ("" ::: "memory");
    seq.rh_next=g;
}

static void groove_copy(int melody)
{
    const rh_plan_t *g=seq.rh_next;
    int dest[NTRK], need=0;
    if (!g || !g->group || g->mode!=(melody ? GV_MELODY+ui.pick_melody : groove_mode()) ||
        (melody && g->track!=sel_trk()) || !groove_valid(g)) {
        say_no(melody ? "MELODY" : "GROOVE","check sources"); return;
    }
    for (int t=0;t<NTRK;t++) if (g->group>>t&1u) {
        dest[t]=rh_slot(t);
        if (dest[t]<0) { say_no(TRACK_NAME[t],"no free pattern"); return; }
        need+=(g->len+PAGE_STEPS-1)/PAGE_STEPS;
    }
    if (pat_pages_free(&pats)<need) { say_no("NO ROOM",0); return; }
    for (int t=0;t<NTRK;t++) if (g->group>>t&1u) {
        tpat_t *d=&pats.pat[t][dest[t]];
        *d=*tpat(t);
        memset(d->pg,0,sizeof d->pg);
        d->lend=0;
        tp_len_set(d,g->len);
        for (int start=0;start<g->len;start+=PAGE_STEPS) {
            step_t *page=pat_stw(&pats,d,start);
            if (!pat_has(d,start)) goto abort;
            for (int i=0;i<PAGE_STEPS && start+i<g->len;i++)
                page[i]=*g->at[t*g->stride+start+i];
        }
    }
    uint32_t f=plat_lock();
    if (!groove_valid(g)) {
        plat_unlock(f);
        goto abort;
    }
    undo_run(U_GROOVE,melody,g->scene,g->group,0);
    for (int t=0;t<NTRK;t++) if (g->group>>t&1u) {
        undo.u.groove[t]=g->source[t];
        pattern_pick(t,dest[t]);
        seq.rh_offset[t]=g->phase[t];
    }
    if (playing()) {
        seq.rh_wait=melody && seq.rh_play!=g;
        seq.rh_lead=melody ? g->track : 0;
        seq.rh_mask=(uint8_t)(g->len-1);
        seq.rh_copy=g->group;
    }
    plat_unlock(f);
    say(melody ? "MELODY" : "GROOVE","HOME+REC undo");
    return;
abort:
    for (int t=0;t<NTRK;t++) if (g->group>>t&1u)
        pattern_init(&pats.pat[t][dest[t]]);
    say_no(melody ? "MELODY" : "GROOVE","not copied");
}

/* Publish a complete preview only. The sequencer runs in the audio interrupt.
 * Withdraw the request before reusing the bank it hasn't picked up yet. */
static void rh_listen(void)
{
    static rh_plan_t bank[2];
    static int last;
    /* The audio thread may read the previous bank until the downbeat.
     * Do not release or repurpose that bank if SEL is reopened early. */
    if (seq.rh_copy && seq.rh_wait) {
        seq.rh_next=0;
        last=0;
        return;
    }
    int t=sel_trk(), r=ui.pick_rhythm+1;
    int a=lst.open && lst.sel<lst.n && lst.row[lst.sel].kind==LK_PICK ? lst.row[lst.sel].id : -1;
    if (a==A_HARMONIZE || seq.hm.try_scene)
        hz_offer(a==A_HARMONIZE && !home_show() && !ui.ask ? t : -1,0);
    int melody=a==A_MELODY, group=a==A_GROOVE || melody;
    if (melody) r=GV_MELODY+ui.pick_melody;
    else if (group) r=groove_mode();
    if ((!group && (a!=A_RHYTHM || r<RH_KICK || r>RH_ANSWER ||
        t<=0 || t>=NTRK || is_drum(t) || pl_type(t)==PL_RAND)) ||
        recording() || ui.ask || ui.held || home_show()) {
        seq.rh_next=0;
        seq.rh_play=0;
        last=0;
        return;
    }
    int id=group ? -(r | cur_scene()<<5 | (seq.cue<NSCENE)<<10 |
                     (playing() && seq.song_on)<<11 | (melody ? (t+1)<<12 : 0))
                 : r | t<<5 | cur_scene()<<9 | seq.ppat[t]<<15 | seq.ppat[0]<<23;
    if (id!=last || (group && seq.rh_next && !groove_valid(seq.rh_next))) {
        /* Turning past a rejected Kick/Space/Answer on an empty scene
         * must not leave CHECK KICK over a playable kit style. */
        if (group && last<0 && !seq.rh_next && ui.msg_no)
            ui.msg_until=plat_ms();
        last=id;
        seq.rh_next=0;
        const rh_plan_t *old=seq.rh_play;
        if (old && (old->scene!=seq.scene || old->kit!=seq.ppat[0] ||
                    (group ? !old->group || (old->stride==0)!=melody ||
                             (melody && old->track!=t) || !groove_valid(old)
                           : old->group || old->track!=t || old->pat!=seq.ppat[t])))
            seq.rh_play=0;
        rh_plan_t *draft=&bank[seq.rh_play==bank];
        if (melody) melody_plan(draft,t,r);
        else if (group) groove_plan(draft,r);
        else rhythm_make(draft);
        if (!seq.rh_next) seq.rh_play=0;
    }
}
