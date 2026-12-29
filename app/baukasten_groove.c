// SPDX-License-Identifier: MPL-2.0
/* Groove: a ready rhythm for T1's kit. K1 which one, K2 how many hits, K3 swing (all tracks lean alike), K4 a fill every
 * so many bars. Turning is trying: the sequencer borrows the steps from here (rh_plan_t), the project stays as it is
 * until SEL. A beat made by hand is kept: SEL puts the groove into a free pattern, HOME + REC goes back to it.
 * Nothing extra is saved: which groove a pattern holds is read off its steps (bg_read). */
#define BG_N 8
#define BG_LAYERS 8
#define BG_MORE 5                                          /* K2's steps: a layer sounds from its own on */
#define BG_SWING 66                                        /* triplets; K3 goes there in clicks of 6 */
enum { BG_OWN=-1, BG_EMPTY=-2 };
typedef struct { uint16_t hits; uint8_t sound, from; } bg_layer_t;      /* bit 0: the ONE */
static const struct { char name[8]; uint8_t fill; bg_layer_t layer[BG_LAYERS]; } bg_styles[BG_N]={
    {"House",0,{{0x1111,0,0},{0x1010,4,0},{0x4444,3,1},{0x9999,2,2},{0xaaaa,8,3},{0x4000,0,4},{0x5555,8,4}}},
    {"Disco",1,{{0x1111,0,0},{0x1010,1,0},{0x4444,3,1},{0x3333,2,2},{0x1010,4,3},{0x8808,6,4}}},
    {"Rock",1,{{0x0501,0,0},{0x1010,1,0},{0x5555,2,1},{0x0040,0,2},{0x4000,3,2},{0x0280,1,3},{0xaaaa,2,4},{0x0008,0,4}}},
    {"Funk",1,{{0x0401,0,0},{0x1010,1,0},{0x5555,2,1},{0x0008,0,2},{0x0280,1,2},{0x4000,3,3},{0xaaaa,2,3},{0x8002,1,4}}},
    {"Hip-Hop",2,{{0x0401,0,0},{0x1010,1,0},{0x5555,2,1},{0x0080,0,2},{0x4000,3,3},{0x0004,0,3},{0xaaaa,8,4}}},
    {"Trap",3,{{0x0401,0,0},{0x0100,4,0},{0x5555,2,1},{0xa0a0,2,2},{0x0008,0,3},{0x4000,3,3},{0x0824,10,4},{0x0a0a,2,4}}},
    {"Dembow",2,{{0x1111,0,0},{0x4848,1,0},{0x5555,2,1},{0x4040,4,2},{0xaaaa,8,3},{0x8202,5,4}}},
    {"Break",1,{{0x0c05,0,0},{0x1010,1,0},{0x5555,2,1},{0x8280,1,2},{0x0040,3,3},{0xaaaa,2,4},{0x2008,6,4}}}
};
/* the end of a bar, from this step on, in place of the rhythm (from: unused) */
static const struct { uint8_t at; bg_layer_t layer[3]; } bg_fills[4]={
    {8,{{0xf500,4,0},{0x1100,0,0},{0x8000,3,0}}},{8,{{0x3300,1,0},{0xcc00,6,0},{0x1100,0,0}}},
    {12,{{0xb000,1,0},{0xc000,5,0},{0x1000,0,0}}},{12,{{0x5000,1,0},{0xf000,2,0},{0x8000,0,0}}}
};
static const uint8_t bg_bars[4]={1,4,2,1};                 /* K4: never, every fourth, every second, every bar */
static const char *const bg_often[4]={"Off","1 of 4","1 of 2","Each"};

typedef struct { int8_t rhythm, swing; uint8_t more, fill; } bg_set_t;
static struct {
    bg_set_t set, was;                                     /* as it is turned; as T1 plays it */
    uint8_t draft, plain, back, muted, learnt;             /* plain: a beat of one's own a fill can be put to */
    uint8_t landing, to;                                   /* taken: what is heard goes on until the bar line */
    uint8_t aud, at, tail;                                 /* stopped: one bar is played; tail: the one with the fill */
    uint32_t aud_t;
    uint8_t pat[NTRK]; int8_t swing[NTRK];          /* undo: the other tracks' swing before */
} bg;
static rh_plan_t bg_plan;                                  /* (rewritten under the lock: the interrupt keeps no pointer) */

static tpat_t *bg_pat(void) {return &pats.pat[0][cued_pat(0)];}
/* a step of a set: its bar has the fill or not. Own: `own`, sixteen steps */
static step_t bg_step(const bg_set_t *s,int i,int fill,const tpat_t *own)
{
    step_t d;
    unsigned m=0;
    int vel=0;
    memset(&d,0,sizeof d);
    const int kind=s->rhythm<0?1:bg_styles[s->rhythm].fill,at=bg_fills[kind].at;
    if(fill&&i>=at){
        for(int k=0;k<3;k++)if(bg_fills[kind].layer[k].hits>>i&1u)m|=1u<<bg_fills[kind].layer[k].sound;
        vel=127-4*(15-i);
    }else if(s->rhythm<0)return *ui_step(own,i);
    else for(int k=0;k<BG_LAYERS;k++){
        const bg_layer_t *l=&bg_styles[s->rhythm].layer[k];
        if(!(l->hits>>i&1u)||l->from>s->more)continue;
        m|=1u<<l->sound;
        /* the drums carry it, what a snare adds is a ghost, the metal leans on the eighths */
        int v=l->sound==0?(i?108:118):l->sound==1||l->sound==4?(l->from?56:108):i&1?58:i&2?78:88;
        if(v>vel)vel=v;
    }
    if(m){kit_set(&d,m);d.vel=(uint8_t)vel;}
    return d;
}
static int bg_same(const bg_set_t *s,const tpat_t *tp)      /* the pattern is this one, step for step */
{
    const int n=16*bg_bars[s->fill];
    if(tp_len(tp)!=n)return 0;
    for(int i=0;i<n;i++){
        const step_t d=bg_step(s,i&15,s->fill&&i>=n-16,tp),*st=ui_step(tp,i);
        if(step_empty(&d)&&step_empty(st)&&!st->comp&&!st->comp2&&!st->cond)continue;   /* (an erased step keeps its velocity) */
        if(memcmp(&d,st,sizeof d))return 0;
    }
    return 1;
}
static bg_set_t bg_read(int *plain)
{
    const tpat_t *tp=bg_pat();
    bg_set_t s={BG_EMPTY,tp->groove,2,0};
    int any=0;
    for(int i=0;i<tp_len(tp);i++)any|=!step_empty(ui_step(tp,i));
    *plain=0;
    if(!any)return s;
    const int free=!tp->lstart&&!tp->lend&&!lanes_get(0,cued_pat(0),0,0);
    if(free)for(s.rhythm=0;s.rhythm<BG_N;s.rhythm++)for(s.more=0;s.more<BG_MORE;s.more++)for(s.fill=0;s.fill<4;s.fill++)
        if(bg_same(&s,tp))return s;
    s.rhythm=BG_OWN;s.more=2;
    if(free)for(s.fill=0;s.fill<3;s.fill++)if(bg_same(&s,tp)){*plain=1;return s;}
    s.fill=0;
    return s;
}
static int bg_pending(void) {return bk.module==1 && memcmp(&bg.set,&bg.was,sizeof bg.set)!=0;}
static int bg_beat_new(void) {return bg.set.rhythm!=bg.was.rhythm||bg.set.more!=bg.was.more||bg.set.fill!=bg.was.fill;}

/* What the sequencer plays instead of T1's steps, from the next step on. soon: the next bar is the one with the fill */
static void bg_publish(int soon)
{
    const int on=bg_pending(),bars=bg_bars[bg.set.fill];
    uint32_t f=plat_lock();
    bg.landing=0;
    seq.rh_lean=on ? bg.set.swing+1 : 0;
    if(on&&bg_beat_new()){
        rh_plan_t *g=&bg_plan;
        for(int i=0;i<32;i++)g->drums[i]=bg_step(&bg.set,i&15,i>15,bg_pat());
        for(int i=0;i<16*bars;i++){
            const step_t *s=&g->drums[(i&15)+(bg.set.fill&&i>=16*bars-16 ? 16 : 0)];
            g->at[i]=step_empty(s)?&STEP_NONE:s;
        }
        g->len=(uint16_t)(16*bars);
        g->group=1;g->mode=1;
        g->track=g->stride=0;
        g->scene=seq.scene;
        g->source[0]=g->kit=seq.ppat[0];
        if(soon)g->phase[0]=(uint8_t)((g->len-16u-((seq.t[0].nstep/16u+1u)*16u))&(g->len-1u));
        else if(seq.rh_next!=g)g->phase[0]=0;
        seq.rh_next=seq.rh_play=g;
    }else seq.rh_next=seq.rh_play=0;
    plat_unlock(f);
}
static void bg_quiet(void)                                 /* what is heard is the project again */
{
    uint32_t f=plat_lock();
    seq.rh_next=seq.rh_play=0;
    seq.rh_lean=0;
    plat_unlock(f);
    bg.landing=0;
}
static void bg_hear(int tail)                              /* stopped: one bar, now */
{
    bg.tail=(uint8_t)tail;
    bg.at=0;
    bg.aud=!playing()&&!seq_writing();
    bg.aud_t=plat_ms();
}
static int bg_open(void)
{
    if(seq_writing()){say_no("STOP REC",0);return 0;}
    if(!is_drum(0)||pat_none(0)||pats.song.meter!=MET_44){say_no("NO DRUMS",0);return 0;}
    if(bg_pat()->scale!=TS_1){say_no("DIVIDE",0);return 0;}
    int plain;
    bg.was=bg_read(&plain);
    bg.set=bg.was;
    bg.plain=(uint8_t)plain;
    if(bg.was.rhythm==BG_EMPTY)bg.set.rhythm=0;            /* nothing there: it starts with the first */
    bg.draft=0;
    return 1;
}
static void bg_heard_open(void) {bg_publish(0);if(bg_pending())bg_hear(0);}
static void bg_close(void)
{
    if(bg_pending()){
        bg_quiet();
        if(bg.muted)set_mute(0,1);
    }
    bg.muted=bg.draft=bg.aud=0;
    bg.set=bg.was;
}
static void bg_change(int k,int delta,int reset)
{
    bg_set_t *s=&bg.set;
    const int d=delta>0?1:-1;
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(!k){
        s->rhythm=(int8_t)(reset ? (bg.was.rhythm<0?0:bg.was.rhythm) : clampi(s->rhythm+d,bg.was.rhythm==BG_OWN?BG_OWN:0,BG_N-1));
        if(s->rhythm==BG_OWN){s->more=bg.was.more;s->fill=bg.was.fill;}
        bg.learnt=1;
    }else if(k==1){
        if(s->rhythm<0){say_no("TURN RHYTHM",0);return;}
        s->more=(uint8_t)(reset?2:clampi(s->more+d,0,BG_MORE-1));
    }else if(k==2)s->swing=(int8_t)(reset?0:clampi((s->swing/6+delta)*6,0,BG_SWING));
    else{
        if(s->rhythm<0&&!bg.plain){say_no("TURN RHYTHM",0);return;}
        s->fill=(uint8_t)(reset?0:clampi(s->fill+d,0,3));
    }
    bg.draft=1;
    if(seq.mute&1u){set_mute(0,0);bg.muted=1;}             /* (to be heard at all; HOME puts it back) */
    bg_publish(k==3&&s->fill);
    bg_hear(k==3&&s->fill);
}
static int bg_shared(int p)                                /* another scene plays this pattern too */
{
    for(int i=0;i<NSCENE;i++)if(i!=cur_scene()&&pats.scene[i].used&&pats.scene[i].pat[0]==p)return 1;
    return 0;
}
static void bg_write(int p,int to)                         /* p: where the own beat is */
{
    const tpat_t *src=&pats.pat[0][p];
    tpat_t *d=&pats.pat[0][to];
    const int n=16*bg_bars[bg.set.fill];
    if(to!=p){
        *d=*src;                                           /* (by way of a local: a memmove, which the firmware lacks) */
        memset(d->pg,0,sizeof d->pg);
    }
    d->lstart=d->lend=0;
    d->scale=TS_1;
    for(int i=0;i<PAGE_STEPS;i++){                         /* (bar one last but for the fill: it is what the others copy) */
        const int at=PAGE_STEPS-1-i;
        *pat_stw(&pats,d,at)=at<n ? bg_step(&bg.set,at&15,bg.set.fill&&at>=n-16,src) : (step_t){0};
    }
    uint32_t f=plat_lock();
    for(int q=1;q<NQUART;q++)d->pg[q]=0;
    tp_len_set(d,n);
    plat_unlock(f);
}
static void bg_take_over(void);
static void bg_store(int over)                             /* over: into the pattern there, if no other is free */
{
    const int p=cued_pat(0),beat=bg_beat_new();
    int to=p;
    if(seq_writing()||pat_none(0)||(beat&&bg_pat()->scale!=TS_1)){say_no("STOP REC",0);return;}
    if(beat&&!over&&(bg.was.rhythm==BG_OWN||bg_shared(p))){
        /* (a groove just taken back, never to be redone from here on: its pattern is free again) */
        if(undo.valid&&undo.redo&&undo.kind==U_GROOVE&&undo.n==cur_scene()&&undo.pt==1&&undo.u.groove[0]!=p&&!bg_shared(undo.u.groove[0])){
            uint32_t f=plat_lock();
            pattern_init(&pats.pat[0][undo.u.groove[0]]);
            plat_unlock(f);
            undo.valid=0;
        }
        to=rh_slot(0);
        if(to>=0&&(to==p||!pat_pages_free(&pats)))to=-1;
        if(to<0){ask("REPLACE BEAT?",bg_take_over);return;}
    }
    if(beat&&to==p){
        undo_pat(0,p,0);
        if(!undo.valid){say_no("NO UNDO SPACE",0);return;}
        lanes_set(0,p,0,0);
    }else undo_run(beat?U_GROOVE:U_LEAN,0,cur_scene(),1,0);
    if(beat){
        bg_write(p,to);
        if(to!=p){
            undo.u.groove[0]=(uint8_t)p;
            pattern_pick(0,to);
        }
    }
    bg_swung=1;                                            /* (undo_run cleared it) */
    for(int t=0;t<NTRK;t++){
        const int q=t?cued_pat(t):to;
        bg.pat[t]=(!t&&beat)||pat_none(t)?NPATT:(uint8_t)q;    /* (T1's comes back with its beat) */
        bg.swing[t]=pats.pat[t][q].groove;
        if(bg.set.swing!=bg.was.swing&&!pat_none(t))pats.pat[t][q].groove=bg.set.swing;
    }
    bg.set.rhythm=bg.set.rhythm<0?BG_OWN:bg.set.rhythm;
    bg.was=bg.set;
    bg.draft=bg.muted=0;
    if(beat&&to!=p&&playing()){bg.landing=1;bg.to=(uint8_t)to;}
    else bg_quiet();
    mark_dirty();
    say("TAKEN","HOME+REC UNDO");
}
static void bg_take(void) {bg_store(0);}
static void bg_take_over(void) {bg_store(1);}
static void bg_swap(void)                                  /* do_undo: the swing of the other tracks, back or forth */
{
    for(int t=0;t<NTRK;t++)if(bg.pat[t]<NPATT){
        tpat_t *tp=&pats.pat[t][bg.pat[t]];
        const int8_t was=tp->groove;
        tp->groove=bg.swing[t];
        bg.swing[t]=was;
    }
}
static void bg_tick(void)
{
    if(bg.landing&&(!playing()||seq.ppat[0]==bg.to))bg_quiet();
    if(bk.module!=1)return;
    if(bg_pending()&&seq.rh_next&&(seq.rh_next->kit!=seq.ppat[0]||seq.rh_next->scene!=seq.scene))bg_publish(0);
    if(!bg.aud)return;
    if(playing()||seq_writing()){bg.aud=0;return;}
    const int six=150000/(proj.tempo_x10?proj.tempo_x10:1200);
    if((int32_t)(plat_ms()-bg.aud_t)<six*bg.at+(bg.at&1?six*bg.set.swing/198:0))return;
    const step_t s=bg_step(&bg.set,bg.at,bg.tail,bg_pat());
    for(unsigned m=kit_mask(&s);m;m&=m-1){
        engine_key(0,__builtin_ctz(m)+1,1,s.vel?s.vel:100);
        engine_key(0,__builtin_ctz(m)+1,0,0);
    }
    if(++bg.at>15)bg.aud=0;
}
