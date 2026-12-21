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
    int16_t fit[8][7];
    int8_t jump[7][7];
    for (int i=0;i<7;i++) {
        key.degrees=i+1;
        chord[i]=hm_chord(key,0);
        unsigned m=0;
        for (uint32_t v=hm_voicing(chord[i],0,HV_AUTO);v;v>>=8) m|=1u<<((v&255)%12);
        mask[i]=m;
    }
    /* One transition score per pair, shared by every window including the seam. */
    for (int j=0;j<7;j++)
        for (int i=0;i<7;i++)
            jump[j][i]=hz_transition(chord[j]&15,chord[i]&15,mask[j],mask[i],style==HZ_TURN);
    int any=0, bar=0;
    for (int left=0;left<len;left+=span,bar++) {
        uint16_t w[12]={0};
        uint8_t peak[12]={0};
        int total=0, end=left+span;
        /* Read the last two onsets in the previous cycle as well.
         * Only gates crossing the downbeat survive the stop test. */
        for (int j=-2;j<end;j++) {
            const step_t *s=ui_step(src,j<0?len+j:j);
            if (!s->note[0]) continue;
            if (s->note[1] || s->note[2] || s->note[3] || s->cond || s->comp || s->comp2) return 0;
            int stop=j+(s->len ? (step_len_q(s->len)+3)/4 : 1);
            /* A tied anticipation shifts its accent across the downbeat. */
            if (stop<=left || (j>=end-2 && stop>end)) continue;
            int duration=(stop<end?stop:end)-(j<left-2?left:j);
            int beat=j<=left?6:j%8==0?4:j%4==0?2:0;
            int weight=duration==1 && !beat ? 1 : 2*duration+beat;
            w[s->note[0]%12]+=weight;
            int pc=s->note[0]%12;
            if (weight>peak[pc]) peak[pc]=(uint8_t)weight;
            total+=weight;
        }
        any|=total;
        for (int i=0;i<7;i++) {
            int root=chord[i]&15, q=chord[i]>>4, unstable=q==13 || q==5;
            unsigned m=mask[i];
            int points=0;
            for (int k=0;k<12;k++) if (w[k]) {
                int d=(k+12-root)%12, hit=(m>>k)&1;
                /* [melody/bass][outside/inside the voicing][semitones].
                 * Extended voicings omit their fifth. A diminished chord
                 * has no natural fifth. Protect the third from a clashing 11. */
                static const int8_t pts[2][2][12]={
                    {{-5,-11,-5,-5,-5,-5,-11,8,-5,-5,-5,-11},
                     {10,10,10,11,11,10,10,10,10,10,11,11}},
                    {{-11,-11,-11,-11,-11,-11,-11,5,-11,-11,-11,-11},
                     {12,1,1,7,7,1,1,5,1,1,1,1}}
                };
                int p=pts[bass][hit][d];
                if (unstable && d==7) p=bass?-11:-5;
                if (bass && style==HZ_TURN && (p==7 || p==5)) p+=3;
                if (!bass && style && !hit &&
                    (d==2 || d==9 || (d==5 && !(m>>((k+11)%12)&1)))) p=4;
                points+=p*w[k];
            }
            fit[bar][i]=(total?points*10/total:0)+(!i && (!bar || end==len)?9:0)-(unstable?12:0);
            /* B: protect against one strong third or accumulated thirds. */
            if (style==HZ_OPEN) {
                int a=(root+3)%12, b=(root+4)%12;
                int sum=w[a]+w[b], high=peak[a]>peak[b]?peak[a]:peak[b];
                if (q!=10 || high>=10 || sum>=12) fit[bar][i]=-4096;
                else if (sum>=6 || (sum>=4 && sum>high)) fit[bar][i]-=32;
            }
        }
    }
    if (!any) return 0;
    /* Fix each start in turn, charge the final edge back into it, and
     * retain the best complete loop. A forbidden step cannot win even
     * after eight maximal windows and a fifth bonus on every edge. */
    int best=-2048;
    uint32_t degrees=0;
    for (int first=0;first<7;first++) {
        int row[2][7];
        for (int j=0;j<7;j++) row[0][j]=j==first?fit[0][j]:-8192;
        for (int t=1;t<bar;t++) {
            for (int i=0;i<7;i++) {
                int top=0;
                for (int j=0;j<7;j++) {
                    int v=row[1-(t&1)][j]+jump[j][i];
                    if (!j || v>top) {top=v;prev[t][i]=j;}
                }
                row[t&1][i]=top+fit[t][i];
            }
        }
        for (int last=0;last<7;last++) {
            int v=row[(bar-1)&1][last]+jump[last][first];
            if (v<=best) continue;
            best=v;
            degrees=0;
            int k=last;
            for (int t=bar-1;t>=0;t--) {
                degrees=(degrees<<4)|(k+1);
                if (t) k=prev[t][k];
            }
        }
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
        if (style==HZ_TURN && b.degrees) {
            hm_block_t plain=b;
            plain.color=0;
            if (b.degrees==hz_solve(p,plain,role_at(t)==ROLE_BASS,HZ_SIMPLE)) b.degrees=0;
        }
        if (b.degrees) owner=n+1;
    }
    if (accept) {
        if (!owner || h->try_scene!=owner || memcmp(&h->trial,&b,sizeof b)) {
            say_no("HARMONIZE","check Follow / Band"); return;
        }
        build_store(n,b,0);
        say("SCENE",ui_label(hz_names, style));
        owner=0;
    } else if (!owner && !h->try_scene) return;
    uint32_t f=plat_lock();
    h->try_scene=owner;
    h->try_steps=owner || accept ? len : 0;
    h->trial=b;
    if (playing() && seq.scene==n) h->request=HM_TRY;
    plat_unlock(f);
}
