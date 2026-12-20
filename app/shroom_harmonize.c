// SPDX-License-Identifier: MPL-2.0
/* Included by ui.c. Score in the foreground on a choice, never in the
 * interrupt. Keep only the best two rows of the search and eight back-links
 * per degree. The stored form is the same eight bytes as Harmony Build. */
enum { HZ_SIMPLE, HZ_SOUL, HZ_TURN, HZ_OPEN };

/* The real four-voice chord mask, including omitted fifths in wide chords.
 * The nearest distance in either direction approximates voice movement. */
static int hz_transition(int a, int b, unsigned ma, unsigned mb, int turn)
{
    if (a==b) return -9;
    int score=(b-a+12)%12==5 ? (turn?24:9) : 0;
    for (unsigned bit=1;ma;bit<<=1) {
        if (!(ma&bit)) continue;
        ma-=bit;
        if (mb&bit) score+=3;
        else {
            unsigned both=bit;
            do {
                both=(both<<1 | both>>1 | both>>11 | both<<11)&4095u;
                --score;
            } while (!(both&mb));
        }
    }
    return score;
}

static uint32_t hz_solve(const tpat_t *src, hm_block_t key, int bass, int style)
{
    int len=tp_len(src), span=len<32?8:16;
    if (len>128 || len<16 || len%16) return 0;
    uint8_t chord[7],prev[8][7];
    uint16_t mask[7];
    int row[2][7];
    for (int i=0;i<7;i++) {
        key.degrees=i+1;
        chord[i]=hm_chord(key,0);
        unsigned m=0;
        for (uint32_t v=hm_voicing(chord[i],0,HV_AUTO);v;v>>=8) m|=1u<<((v&255)%12);
        mask[i]=m;
    }
    int any=0, best=0, bar=0;
    for (int left=0;left<len;left+=span,bar++) {
        uint16_t w[12]={0};
        int total=0, end=left+span;
        for (int j=0;j<end;j++) {
            const step_t *s=ui_step(src,j);
            if (!s->note[0]) continue;
            if (s->note[1] || s->note[2] || s->note[3] || s->cond || s->comp || s->comp2) return 0;
            int stop=j+(s->len ? (step_len_q(s->len)+3)/4 : 1);
            /* A tied anticipation shifts its accent across the downbeat. */
            if (stop<=left || (j>=end-2 && stop>end)) continue;
            int duration=(stop<end?stop:end)-(j<left-2?left:j);
            int beat=j<=left?6:j%8==0?4:j%4==0?2:0;
            int weight=duration==1 && !beat ? 1 : 2*duration+beat;
            w[s->note[0]%12]+=weight;
            total+=weight;
        }
        any|=total;
        int *here=row[bar&1], *before=row[1-(bar&1)];
        for (int i=0;i<7;i++) {
            int root=chord[i]&15, q=chord[i]>>4, unstable=q==13 || q==5;
            unsigned m=mask[i];
            int points=0;
            for (int k=0;k<12;k++) if (w[k]) {
                int d=(k+12-root)%12, hit=(m>>k)&1;
                int fifth=d==7 && !unstable;
                int p;
                if (bass)
                    p=!d?12 : hit && (d==3 || d==4)?(style==HZ_TURN?10:7) :
                      fifth?(style==HZ_TURN?8:5) : hit?1:-11;
                else
                    p=hit?(d==3 || d==4 || d==10 || d==11?11:10) : fifth?8 :
                      d==1 || d==6 || d==11?-11 :
                      style && (d==2 || d==9 || (d==5 && !(m>>((k+11)%12)&1)))?4:-5;
                points+=p*w[k];
            }
            int top=0;
            if (bar) for (int j=0;j<7;j++) {
                int v=before[j]+hz_transition(chord[j]&15,root,mask[j],m,style==HZ_TURN);
                if (!j || v>top) {top=v;prev[bar][i]=j;}
            }
            here[i]=top+(total?points*10/total:0)+(!i && (!bar || end==len)?9:0)-(unstable?12:0);
            /* The diminished degree stays half-diminished even at color 4. */
            if (style==HZ_OPEN && q!=10) here[i]=-30000;
            if (!i || here[i]>here[best]) best=i;
        }
    }
    if (!any) return 0;
    uint32_t degrees=0;
    while (bar) {
        degrees=(degrees<<4)|(best+1);
        if (--bar) best=prev[bar][best];
    }
    return degrees;
}

/* Never silently reroute a played part. Refuse Follow, automatic Band bass
 * and a chord output on the source, including for the final SEL recheck. */
static void hz_offer(int t,int accept)
{
    static const uint8_t colors[]={0,5,2,4};
    hm_state_t *h=&seq.hm;
    int n=cur_scene(), style=ui.pick_hz;
    int owner=0, len=0;
    hm_block_t b={0};
    if ((unsigned)t<NTRK && !recording() && !pat_none(t) &&
        !is_drum(t) && pl_type(t)==PL_OFF && !proj.trk[t].par[TP_BRAIN] &&
        !h->band.bass && h->out && h->out!=t+1 && !h->live && !h->cue &&
        (!seq.song_on || !playing()) && seq.cue>=NSCENE && h->active!=HM_CHAIN &&
        cued_pat(t)==cur_pat(t) &&
        pats.song.meter==MET_44) {
        const tpat_t *p=tpat(t);
        b=scene_harmony(n);
        b.color=colors[style];
        if (!accept && h->try_scene==n+1 && h->trial.color==b.color) return;
        len=tp_len(p);
        b.time=len==16?1:2;
        b.degrees=p->scale==TS_1 && !p->lstart && (!p->lend || p->lend>=len) ?
            hz_solve(p,b,role_at(t)==ROLE_BASS,style) : 0;
        if (b.degrees) owner=n+1;
    }
    if (accept) {
        if (!owner || h->try_scene!=owner || memcmp(&h->trial,&b,sizeof b)) {
            say_no("HARMONIZE","check Follow / Band"); return;
        }
        build_store(n,b,0);
        say("SCENE",hz_names[style]);
        owner=0;
    } else if (!owner && !h->try_scene) return;
    uint32_t f=plat_lock();
    h->try_scene=owner;
    h->try_steps=owner || accept ? len : 0;
    h->trial=b;
    if (playing() && seq.scene==n) h->request=HM_TRY;
    plat_unlock(f);
}
