// SPDX-License-Identifier: MPL-2.0
/* REC: how long the piece of tape is that one records on, and how the keys are put in time.
 *
 * A melody lasts as long as the chords go round. So an empty track gets that many bars when REC is pressed, the picture
 * shows all of them with their chords, and Harmony offers it for every track once its chords are kept (ta_offer).
 * K1 the grid, K2 how far a note is drawn to it, K3 the bars, K4 the track's level.
 *
 * Kept in the song: proj.swing (a byte nobody uses since the grooves). Bits 0-2 the grid, counted on from sixteenths;
 * 3-6 what is missing to 100 %, in tenths; 7: one's own answer was to stay shorter than the chords. All zero, as in every
 * older song: sixteenths, all the way. */
enum { TA_FREE, TA_4, TA_8, TA_8T, TA_16, TA_16T, TA_GRIDS };
#define TA_SHORT 128u
static const uint8_t ta_grids[TA_GRIDS]={0,192,96,64,48,32};       /* in 1/48 of a sixteenth (seq.rec_grid) */
static const char *const ta_names[TA_GRIDS]={"Free","1/4","1/8","1/8T","1/16","1/16T"};
static struct {
    uint8_t on, turn, at, stay;                                  /* the picture is shown; so many times round; the step seen last; the bass no longer goes along */
} ta;
static int tu_teaching(void);

static int ta_on(void) {return ta.on&&seq_writing();}
static int ta_grid(void) {return ((proj.swing&7)+TA_16)%TA_GRIDS;}
static int ta_pull(void) {const int less=proj.swing>>3&15;return less<10?100-10*less:0;}
static void ta_set(int grid,int pull)
{
    proj.swing=(uint8_t)((proj.swing&TA_SHORT)|(unsigned)(100-pull)/10u<<3|(unsigned)(grid+TA_GRIDS-TA_16)%TA_GRIDS);
    mark_dirty();
}
/* ---- bars */
static int ta_per(const tpat_t *tp)                        /* a bar in its steps; 0: none that comes out even */
{
    static const uint8_t half[NTS]={1,2,4,6,8,10,12,16,32};
    const int six=(int)seq_bar_six(&pats)*2,h=half[tp->scale<NTS?tp->scale:TS_1];
    return tp->lstart||tp->lend||six%h?0:six/h;
}
static int ta_long(int t,int pt)                           /* so many bars; 0: not in whole ones */
{
    if(t<0||t>=NTRK)return 0;
    const tpat_t *tp=&pats.pat[t][pt];
    const int per=ta_per(tp);
    return per&&tp_len(tp)%per==0?tp_len(tp)/per:0;
}
static int ta_filled(const tpat_t *tp)                     /* the last step with a note, + 1 */
{
    int n=tp_len(tp);
    while(n&&step_empty(ui_step(tp,n-1)))n--;
    return n;
}
/* the chords one hears, one's own choice that isn't kept yet too */
static hm_block_t ta_chords(void)
{
    const int n=cur_scene();
    hm_block_t b=seq.hm.try_scene==n+1?seq.hm.trial:scene_harmony(n);
    return b;
}
static int ta_six(hm_block_t b) {return b.time<2?4<<b.time:(int)seq_bar_six(&pats)<<(b.time-2);}   /* one chord */
static int ta_round(hm_block_t b)                          /* they go round in so many bars; 0: there are none */
{
    int n=0;
    for(uint32_t d=b.degrees;d;d>>=4)n+=(d&15u)!=0;
    const int bar=(int)seq_bar_six(&pats);
    return (n*ta_six(b)+bar-1)/bar;
}
static int ta_degree_at(hm_block_t b,int six)              /* the chord there, so many sixteenths on */
{
    int n=0;
    uint32_t seen=0;
    for(uint32_t d=b.degrees;d;d>>=4)if(d&15u)seen|=(d&15u)<<4*n++;
    return n?(int)(seen>>4*(six/ta_six(b)%n)&15u):0;
}
static int ta_degree(hm_block_t b,int bar) {return ta_degree_at(b,bar*(int)seq_bar_six(&pats));}   /* the one a bar begins with */
/* A step as another one is, with what the knobs do on it; from < 0: empty (left over from a longer time) */
static void ta_step(int t,int pt,int i,int from)
{
    tpat_t *tp=&pats.pat[t][pt];
    step_t st;
    memset(&st,0,sizeof st);
    if(from>=0)st=*ui_step(tp,from);
    if(!step_empty(&st)||(pat_has(tp,i)&&!step_empty(ui_step(tp,i))))*pat_stw(&pats,tp,i)=st;
    for(int k=0;k<NLANE;k++){
        lane_t *l=&pats.lane[k];
        if(lane_on(l,i)&&l->trk==t&&l->pat==pt&&!lane_is_pool(l->param))l->val[LV(i)]=LOCK_NONE;
    }
    for(int k=0;k<NLANE&&from>=0;k++){
        const lane_t *l=&pats.lane[k];
        if(!lane_on(l,from)||l->trk!=t||l->pat!=pt||lane_is_pool(l->param)||l->val[LV(from)]==LOCK_NONE)continue;
        const int to=lane_alloc(pats.lane,t,pt,l->param,i);
        if(to>=0)pats.lane[to].val[LV(i)]=l->val[LV(from)];
    }
}
/* A pattern becomes longer: the rest empty, or what there is again and again, so that it sounds as before */
static void ta_put(int t,int pt,int bars,int again)
{
    tpat_t *tp=&pats.pat[t][pt];
    const int was=tp_len(tp),n=bars*ta_per(tp);
    for(int i=was;i<n&&n<=NSTEP;i++)ta_step(t,pt,i,again?i%was:-1);
    const uint32_t f=plat_lock();
    if(n>0&&n<=NSTEP)tp_len_set(tp,n);
    if(playing())seq.phase|=(uint8_t)(1u<<t);
    plat_unlock(f);
    mark_dirty();
}
/* ---- offered once the chords are kept: what is shorter than they are becomes as long */
static int ta_shorter(int t,int pt,int bars)
{
    const int n=t&&!is_drum(t)&&!pat_none(t)?ta_long(t,pt):0;
    return n&&n<bars&&bars*ta_per(&pats.pat[t][pt])<=NSTEP;
}
static void ta_yes(void)
{
    const int bars=ta_round(ta_chords());
    proj.swing&=(uint8_t)~TA_SHORT;
    for(int t=1;t<NTRK;t++)for(int j=0;j<2;j++){           /* (two that take turns: both) */
        const int pt=cued_pat(t)^j;
        if((j&&!(proj.trk[t].rsv[2]&BK_PAIR))||!ta_shorter(t,pt,bars))continue;
        ta_lens[t][pt]=pats.pat[t][pt].nst;
        ta_grown[t]|=(uint8_t)(1u<<pt);
        ta_put(t,pt,bars,1);
    }
    say("ALL BARS",0);
}
static void ta_no(void) {proj.swing|=TA_SHORT;mark_dirty();}
static int ta_asked(void) {return ui.ask&&ui.ask_yes==ta_yes;}
static void ta_offer(int before)                           /* before: the bars the chords took until now */
{
    const int bars=ta_round(proj.local[cur_scene()]);
    if(bars<2||bars==before||tu_teaching())return;         /* (the tutorial asks nothing: REC does it by itself) */
    for(int t=1;t<NTRK;t++)if(ta_shorter(t,cued_pat(t),bars)){
        ask("AS LONG AS THE CHORDS?",ta_yes);
        ui.ask_no=ta_no;
        return;
    }
}
/* ---- REC */
static void ta_begin(int t)                                /* (the take's undo has the old length) */
{
    const int bars=ta_round(ta_chords());
    ta.turn=ta.at=0;
    if(!(proj.swing&TA_SHORT)&&ta_shorter(t,cur_pat(t),bars)&&!ta_filled(tpat(t)))ta_put(t,cur_pat(t),bars,0);
    /* a bass played over all the chords is right as it is: they don't move it once more. A bar of it they do */
    if(t==1&&bars>1&&ta_long(t,cur_pat(t))>=bars&&!ta_filled(tpat(t))&&proj.trk[1].par[TP_BRAIN]){
        set_tp(1,TP_BRAIN,0);
        ta.stay=1;
    }
}
/* the tutorial's take: a child plays three notes, in whichever bar, and stops. The others play them too, none stays silent */
static void ta_fill(int t)
{
    const int pt=cur_pat(t),bars=ta_long(t,pt),per=ta_per(tpat(t));
    uint32_t full=0;
    for(int i=0;i<bars*per&&bars<=32;i++)if(!step_empty(ui_step(tpat(t),i)))full|=1u<<i/per;
    for(int n=1;full&&n<bars;n++){                         /* every n bars again: if no two that were played fall on one */
        int8_t from[32];
        int ok=bars%n==0;
        memset(from,-1,sizeof from);
        for(int i=0;i<bars;i++)if(full>>i&1u){ok&=from[i%n]<0;from[i%n]=(int8_t)i;}
        if(!ok)continue;
        for(int i=0;i<bars*per;i++){
            const int b=from[i/per%n];
            if(b>=0&&b!=i/per)ta_step(t,pt,i,b*per+i%per);
        }
        mark_dirty();
        return;
    }
}
/* Triplets of sixteenths: six to a beat don't fit on its four steps, on eight they do. The same notes on steps half as long */
static void ta_fine(int t)
{
    const int pt=cur_pat(t);
    tpat_t *tp=&pats.pat[t][pt];
    const int n=tp_len(tp);
    if(tp->scale!=TS_1||n>NSTEP/2)return;
    for(int k=0;k<NLANE;k++)if(pats.lane[k].used&&pats.lane[k].trk==t&&pats.lane[k].pat==pt)return;   /* (its knobs' moves: it stays) */
    for(int q=0;q<2*n;q+=PAGE_STEPS){                      /* room first, then nothing can go wrong */
        pat_stw(&pats,tp,q);
        if(!pat_has(tp,q))return;
    }
    const uint32_t f=plat_lock();
    for(int i=n;i<2*n;i++)memset(pat_stw(&pats,tp,i),0,sizeof(step_t));
    for(int i=n-1;i>=0;i--){
        step_t st=*pat_stw(&pats,tp,i);
        memset(pat_stw(&pats,tp,i),0,sizeof(step_t));
        if(step_empty(&st))continue;
        int at=2*i,late=2*st.nudge;
        const int way=late>12?1:late<-12?-1:0,to=(at+way+2*n)%(2*n);
        if(way&&step_empty(ui_step(tp,to))){at=to;late-=24*way;}
        st.nudge=(int8_t)clampi(late,-12,12);
        if(st.len)st.len=(uint8_t)step_len_code(2*step_len_q(st.len));
        *pat_stw(&pats,tp,at)=st;
    }
    tp->nlen=(uint8_t)clampi(2*tp->nlen,0,100);
    tp->scale=TS_HALF;
    tp_len_set(tp,2*n);
    seq.phase|=(uint8_t)(1u<<t);
    plat_unlock(f);
    mark_dirty();
}
static int ta_span(int k) {return k==3?tp_info_par(TP_LEVEL,proj.trk[sel_trk()].par)->hi:1;}
static void ta_turn(int k,int delta,int reset)
{
    const int t=sel_trk(),up=delta>0?1:-1;
    if(k==0){ta_set(reset?TA_16:clampi(ta_grid()+up,0,TA_GRIDS-1),ta_pull());return;}
    if(k==1){if(ta_grid())ta_set(ta_grid(),reset?100:clampi(ta_pull()+10*up,0,100));return;}
    if(k==3){
        const tp_info_t *info=tp_info_par(TP_LEVEL,proj.trk[t].par);
        cc_hand=1;set_tp(t,TP_LEVEL,reset?info->def:proj.trk[t].par[TP_LEVEL]+delta);cc_hand=0;
        return;
    }
    tpat_t *tp=tpat(t);
    const int per=ta_per(tp),was=ta_long(t,cur_pat(t)),round=ta_round(ta_chords());
    if(!was)return;
    int n=was;
    if(reset)n=round&&!is_drum(t)?round:1;                 /* as long as the chords; else 1, 2, 4, 8 .. or so many times as long */
    else do n+=up;while(n>0&&n*per<=NSTEP&&(n&(n-1))&&!(round&&n%round==0));
    if(n<1||n*per>NSTEP||n==was)return;
    if(n<was){
        if(ta_filled(tp)>n*per){say_no("NOTES THERE",0);return;}   /* (nothing played is cut off) */
        const uint32_t f=plat_lock();
        tp_len_set(tp,n*per);
        seq.phase|=(uint8_t)(1u<<t);
        plat_unlock(f);
        mark_dirty();
    }else ta_put(t,cur_pat(t),n,0);
    ta.turn=0;
    if(round&&!is_drum(t))proj.swing=(uint8_t)(n<round?proj.swing|TA_SHORT:proj.swing&~TA_SHORT);
}
static void ta_tick(void)
{
    seq.rec_grid=ta_grids[ta_grid()];
    seq.rec_pull=(uint8_t)ta_pull();
    if(!seq_writing()){
        if(ta.stay&&!seq_bk_line(&seq))set_tp(1,TP_BRAIN,1);   /* (nothing came: as before) */
        ta.on=ta.stay=0;
        return;
    }
    if(seq.rec_wait||!playing())return;
    const int t=sel_trk(),at=eng_step[t];
    if(at<ta.at&&!pat_none(t)&&ta_filled(tpat(t))&&ta.turn<9)ta.turn++;   /* round again: from here on it comes on top */
    ta.at=(uint8_t)at;
    if(ta_grid()!=TA_16T||pat_none(t)||is_drum(t)||ui.keys||plat_ms()-bk.turned_at<500)return;   /* (still turning) */
    for(int i=0;i<8;i++)if(seq.rec_note[i])return;
    ta_fine(t);
}
