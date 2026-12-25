// SPDX-License-Identifier: MPL-2.0
/* Melody: how a tune goes on. MYCEL answers what was played: the call stays note for note, after it comes the same tune
 * once more, going up, going down, turned over, as an echo or by the dice. K1 which, K2 over how many bars, K3 how much of
 * it is new, K4 its rhythm. It opens with a first answer, SEL keeps it, HOME drops it.
 *
 * What one tries stands in the pattern itself, so it is heard and seen where it will be. The call is never written on, and
 * behind it there was either nothing or the call again (ml_read), so the pattern as it was can always be made from the call
 * (ml_restore): nothing is set aside, and the undo of what came before stays. */
enum { ML_NONE, ML_UP, ML_DOWN, ML_TURN, ML_ECHO, ML_DICE, ML_N };
enum { ML_FEWER, ML_SAME, ML_LATER, ML_MORE, ML_BEATS };
static struct {
    uint8_t kind, part, beat, seed, total;                 /* K1; K3: the end, half, all; K4; the dice; K2: bars in all */
    uint8_t trk, pat, own, bars, per, again;               /* the call's bars, the pattern's before; steps a bar; again: behind it the call */
    uint8_t muted, learnt;
    uint8_t aud, at, stop, off, n, note[SN];               /* stopped: these steps are played once */
    uint32_t aud_t;
} mel;

static int ml_pending(void) {return bk.module==3&&mel.kind!=ML_NONE;}
static int ml_pat(int t) {return proj.trk[t].rsv[2]&BK_PAIR?cur_pat(t):cued_pat(t);}   /* (two by turns: the one that sounds) */
static tpat_t *ml_tp(void) {return &pats.pat[mel.trk][mel.pat];}
static int ml_least(void) {return mel.own<mel.bars?mel.bars:2*mel.bars;}   /* the bars there are filled first, else as many more */
static int ml_most(void) {int n=ml_least();while(2*n*mel.per<=NSTEP&&n<8)n*=2;return n;}
static int ml_repeats(const tpat_t *tp,int n)              /* it only plays its first n steps again and again */
{
    for(int i=n;i<tp_len(tp);i++){
        const step_t *a=ui_step(tp,i),*b=ui_step(tp,i%n);
        if(step_empty(a)?!step_empty(b):memcmp(a,b,sizeof *a)!=0)return 0;
    }
    return 1;
}
static const char *ml_read(void)                           /* the call; what is in the way, or 0 */
{
    const int t=sel_trk();
    if(is_drum(t)||ui_engine(t)==EG_SLICE)return "NO NOTES HERE";
    if(pat_none(t))return "NO PATTERN";
    mel.trk=(uint8_t)t;mel.pat=(uint8_t)ml_pat(t);
    const tpat_t *tp=ml_tp();
    const int bars=ta_long(t,mel.pat),per=ta_per(tp),filled=ta_filled(tp);
    if(!filled)return "PLAY FIRST";
    if(!bars||bars>16)return "LENGTH";
    mel.bars=mel.own=(uint8_t)bars;mel.per=(uint8_t)per;mel.again=0;
    if(!lanes_get(t,mel.pat,0,0)){                          /* (its knobs' moves can't be made again from the call: all of it is the call) */
        mel.own=(uint8_t)((filled+per-1)/per);
        for(int n=1;n<bars&&mel.own==bars;n++)if(bars%n==0&&ml_repeats(tp,n*per)){mel.own=(uint8_t)n;mel.again=1;}
    }
    return ml_least()*per>NSTEP||pat_pages_free(&pats)<NQUART?"NO ROOM":0;
}
/* ---- notes */
static int ml_has(unsigned mask,int n) {return mask>>(n%12)&1u;}
static int ml_walk(int n,unsigned mask,int k)              /* k of them up, or down */
{
    const int d=k<0?-1:1;
    int to=n;
    for(k*=d;k&&mask&&to+d>=24&&to+d<=108;){to+=d;if(ml_has(mask,to))n=to,k--;}
    return n;
}
static int ml_near(int n,unsigned mask,int d)              /* the nearest of them, of two as near the one on that side */
{
    for(int i=0;i<12;i++){
        if(ml_has(mask,n+d*i))return n+d*i;
        if(ml_has(mask,n-d*i))return n-d*i;
    }
    return n;
}
/* what fits on that step: 0 the notes that go with its chord, 1 the chord's own, 2 its home. A track that goes along with the
 * chords, or a song without: the key's */
static unsigned ml_fits(int step,int how)
{
    const hm_block_t h=ta_chords();
    int key,scale;
    if(ta_round(h)&&!proj.trk[mel.trk].par[TP_BRAIN]){
        hm_block_t b=h;
        b.degrees=(uint32_t)ta_degree_at(h,step*(int)seq_bar_six(&pats)/mel.per);
        const uint8_t c=hm_chord(b,0);
        return how>1?1u<<(c&15)%12:how?hm_tones(c):hm_fives(c);
    }
    unsigned m=0;
    bk_song_key(&key,&scale);
    if(how>1)return 1u<<key;
    for(int i=0;i<12;i++)if(how?i==0||i==4||i==7:1)m|=1u<<scale_snap(60+key+i,key,scale)%12;
    return m;
}
static unsigned ml_roll(int j) {return hash_u(hash_pair(0x4d454c4fu+mel.seed,(uint32_t)j),0x9e37u)>>7;}
/* the j-th of n notes in the answer, on that step; end: 1 the last one, 2 the last of all, which comes home */
static int ml_note(int p,int first,int j,int n,int step,int end)
{
    const int d=mel.kind==ML_DOWN||(mel.kind==ML_TURN&&p>first)?-1:1;
    const unsigned fits=ml_fits(step,0);
    int q=p;
    if(mel.kind==ML_UP||mel.kind==ML_DOWN)q=ml_walk(p,fits,d*(1+2*j/n));
    else if(mel.kind==ML_TURN)q=ml_near(2*first-p,fits,d);
    else if(mel.kind==ML_DICE)q=ml_walk(p,fits,(int)(ml_roll(j)%5u)-2);
    q=clampi(q,24,108);
    if(end||step%(mel.per/2?mel.per/2:1)==0)q=ml_near(q,ml_fits(step,end?end:1),d);
    if(end<2&&(mel.kind==ML_UP||mel.kind==ML_DOWN)&&(q-p)*d<=0)q=ml_walk(p,fits,d);
    return clampi(q,1,127);
}
static void ml_set(int from,int to,int by,int len)         /* the step there as the one it comes from, by so many semitones; len: at most so many steps */
{
    ta_step(mel.trk,mel.pat,to,from);
    step_t st=*ui_step(ml_tp(),to);
    int n=0;
    for(int i=0;i<SN;i++){
        const int v=st.note[i]?clampi(st.note[i]+by,1,127):0;
        /* (a chord's upper notes go to what fits; two that meet are one) */
        const int q=i&&v&&by?ml_near(v,ml_fits(to,0),1):v;
        int twice=!q;
        for(int j=0;j<n;j++)twice|=st.note[j]==q;
        st.note[i]=0;
        if(!twice)st.note[n++]=(uint8_t)q;
    }
    if(len&&st.len&&step_len_q(st.len)>4*len)st.len=(uint8_t)step_len_code(4*len);
    *pat_stw(&pats,ml_tp(),to)=st;
}
static void ml_soft(int i)
{
    step_t *st=pat_stw(&pats,ml_tp(),i);
    st->vel=(uint8_t)((st->vel?st->vel:100)*2/3);
}
static void ml_answer(int from,int to,int src,int final)   /* these steps answer those from src on */
{
    const tpat_t *tp=ml_tp();
    const int eighth=mel.per/8?mel.per/8:1,beat=mel.per/4?mel.per/4:1;
    int n=0,off=0,j=0,first=0,changed=0;
    for(int i=0;i<to-from;i++){
        const step_t *s=ui_step(tp,src+i);
        if(step_empty(s))continue;
        if(!n++)first=s->note[0];
        off|=i%beat!=0;
    }
    const int begin=mel.part>1||n<2?0:mel.part?n/2:n-(n+2)/3;
    for(int i=0;i<to-from;i++){
        const step_t *s=ui_step(tp,src+i);
        if(step_empty(s))continue;
        const int last=j==n-1,p=s->note[0],now=j++;
        if(now<begin){ml_set(src+i,from+i,0,0);continue;}
        if(mel.beat==ML_FEWER&&!last&&(off?i%beat!=0:now&1)){changed=1;continue;}
        const int at=from+i+(mel.beat==ML_LATER&&from+i+eighth<to?eighth:0);
        int q=ml_note(p,first,now,n,at,last?1+final:0),next=i+1;
        if(last&&!changed&&q==p)q=ml_walk(p,ml_fits(at,1),1);   /* (one hears that it is an answer) */
        changed|=q!=p;
        while(next<to-from&&step_empty(ui_step(tp,src+next)))next++;
        const int mid=mel.beat==ML_MORE&&!(last&&final)&&next-i>=2*eighth?clampi((next-i)/2/eighth,1,2)*eighth:0;
        ml_set(src+i,at,q-p,mid);
        if(mid){                                           /* one more on the way to the next */
            const int r=ml_walk(q,ml_fits(at+mid,0),mel.kind==ML_DOWN||(mel.kind!=ML_UP&&now&1)?-1:1);
            ml_set(src+i,at+mid,r-p,next-i-mid);
            ml_soft(at+mid);
        }
        if(mel.kind==ML_ECHO)ml_soft(at);
    }
}
static void ml_length(int bars)
{
    tpat_t *tp=ml_tp();
    if(tp_len(tp)==bars*mel.per)return;
    const uint32_t f=plat_lock();
    tp_len_set(tp,bars*mel.per);
    if(playing())seq.phase|=(uint8_t)(1u<<mel.trk);
    plat_unlock(f);
}
static void ml_write(void)                                 /* call, answer, call, answer .. */
{
    const int own=mel.own*mel.per,all=mel.total*mel.per;
    for(int from=own;from<all;from+=own){
        const int to=from+own<all?from+own:all;
        int src=0,any=0;
        for(int i=0;i<to-from;i++)any|=!step_empty(ui_step(ml_tp(),i));
        if(!any)src=own-(to-from);                         /* (it begins with a rest longer than there is room: its end) */
        for(int i=from;i<to;i++)ta_step(mel.trk,mel.pat,i,-1);
        if(from/own&1)ml_answer(from,to,src,from+2*own>=all);
        else for(int i=from;i<to;i++)if(!step_empty(ui_step(ml_tp(),src+i-from)))ta_step(mel.trk,mel.pat,i,src+i-from);
    }
    for(int i=all;i<tp_len(ml_tp());i++)ta_step(mel.trk,mel.pat,i,-1);   /* (fewer bars than a moment ago) */
    ml_length(mel.total);
}
static void ml_restore(void)                               /* the steps as they were */
{
    const int own=mel.own*mel.per;
    for(int i=own;i<tp_len(ml_tp());i++)ta_step(mel.trk,mel.pat,i,mel.again&&i<mel.bars*mel.per?i%own:-1);
}
/* ---- heard */
static void ml_quiet(void)
{
    for(int i=0;i<mel.n;i++)engine_key(mel.trk,mel.note[i],0,0);
    mel.n=mel.aud=0;
}
static void ml_hear(void)                                  /* stopped: the call's last bar, and what comes after it */
{
    ml_quiet();
    if(playing()||seq_writing())return;
    mel.at=(uint8_t)((mel.own-1)*mel.per);
    mel.stop=(uint8_t)(clampi(mel.total,1,clampi(2*mel.own,1,mel.own+3))*mel.per-1);
    mel.off=0;
    mel.aud=ui.keys?2:1;                                   /* (its own key is still down: once it is let go) */
    mel.aud_t=plat_ms();
}
static void ml_try(void)
{
    if(seq.mute>>mel.trk&1u){set_mute(mel.trk,0);mel.muted=1;}   /* (HOME puts it back) */
    ml_write();
    ml_hear();
}
static void ml_start(int kind)                             /* from the song as it is now */
{
    const char *no=ml_read();
    if(no){say_no(no,0);return;}
    mel.kind=(uint8_t)kind;
    mel.part=1;mel.beat=ML_SAME;
    mel.total=(uint8_t)ml_least();
    ml_try();
}
static int ml_open(void)
{
    if(seq_writing()){say_no("STOP REC",0);return 0;}
    if(is_drum(sel_trk()))for(int i=4;i<4+NTRK;i++)        /* a drum has no tune: to the melody */
        if(!is_drum(i%NTRK)){proj.trk_sel=ui.last_inst=(uint8_t)(i%NTRK);seq.rec_target=proj.trk_sel;break;}
    const char *no=ml_read();
    if(no){say_no(no,0);return 0;}
    mel.kind=ML_NONE;mel.muted=0;
    return 1;
}
static void ml_close(void)                                 /* what isn't taken is gone */
{
    ml_quiet();
    if(mel.kind){
        ml_restore();
        ml_length(mel.bars);
        if(mel.muted)set_mute(mel.trk,1);
    }
    mel.kind=ML_NONE;mel.muted=0;
}
static void ml_change(int k,int delta,int reset)
{
    const int d=delta>0?1:-1;
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(!k){
        const int at=reset?ML_NONE:mel.kind+d;
        mel.learnt=1;
        if(at<(tu_teaching()?ML_UP:ML_NONE))return;
        if(at==ML_NONE){ml_close();return;}
        if(!mel.kind){ml_start(at);return;}
        if(at>=ML_DICE)mel.seed++;                          /* (on and on: thrown again) */
        mel.kind=(uint8_t)(at<ML_N?at:ML_DICE);
    }else if(!mel.kind){say_no("TURN IDEA",0);return;}
    else if(k==1){
        const int n=reset?ml_least():clampi(d>0?2*mel.total:mel.total/2,ml_least(),ml_most());
        if(n==mel.total)return;
        mel.total=(uint8_t)n;
    }else if(k==2)mel.part=(uint8_t)(reset?1:clampi(mel.part+d,0,2));
    else mel.beat=(uint8_t)(reset?ML_SAME:clampi(mel.beat+d,0,ML_BEATS-1));
    ml_try();
}
static void ml_take(void)
{
    if(seq_writing()){say_no("STOP REC",0);return;}
    ml_quiet();
    ml_restore();                                          /* (undo knows it as it was; its length stays, so the playhead does) */
    undo.valid=0;
    undo_pat(mel.trk,mel.pat,0);
    if(undo.valid)tp_len_set(&undo.u.p.pat,mel.bars*mel.per);
    ml_write();
    if(!undo.valid){say_no("NO UNDO SPACE",0);return;}
    mel.kind=ML_NONE;mel.muted=0;
    mark_dirty();
    say("TAKEN","HOME+REC UNDO");
}
static void ml_tick(void)
{
    if(bk.module!=3)return;
    if(mel.kind&&(pat_none(mel.trk)||ml_pat(mel.trk)!=mel.pat))ml_close();   /* (another scene, another pattern) */
    if(mel.aud>1){
        if(ui.keys)return;
        mel.aud=1;mel.aud_t=plat_ms();
    }
    if(!mel.aud)return;
    if(playing()||seq_writing()||ui.keys){ml_quiet();return;}
    const int bar=(int)(2400000u/(proj.tempo_x10?proj.tempo_x10:1200u))*(int)seq_bar_six(&pats)/16;
    const int now=(int)(plat_ms()-mel.aud_t)/clampi(bar/mel.per,1,4000)+(mel.own-1)*mel.per;
    if(now<mel.at)return;
    const step_t *s=ui_step(ml_tp(),mel.at);
    const int over=mel.at>mel.stop;
    if(mel.n&&(over||mel.at>=mel.off||!step_empty(s))){
        for(int i=0;i<mel.n;i++)engine_key(mel.trk,mel.note[i],0,0);
        mel.n=0;
    }
    if(over){mel.aud=0;return;}
    if(!step_empty(s)){
        for(int i=0;i<SN&&s->note[i];i++)engine_key(mel.trk,mel.note[mel.n++]=s->note[i],1,s->vel?s->vel:100);
        mel.off=(uint8_t)clampi(mel.at+(step_len_q(s->len?s->len:ml_tp()->nlen)+3)/4,mel.at+1,255);
    }
    mel.at++;
}
static int ml_number(int i)                                /* what a knob shows, of how much */
{return !i?mel.kind:i==1?mel.total:i==2?mel.part:mel.beat;}
static int ml_max(int i) {return !i?ML_N-1:i==1?ml_most():i==2?2:ML_BEATS-1;}
/* ---- in a lesson (baukasten_tutor.c): knob k from its low end on */
static void ml_low(int k)
{
    if(!mel.kind)return;
    if(k==1)mel.total=(uint8_t)ml_least();
    if(k==2)mel.part=0;
    if(k==3){mel.part=2;mel.beat=0;}
    if(k&&k<4)ml_try();
}
