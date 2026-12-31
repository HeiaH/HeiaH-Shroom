// SPDX-License-Identifier: MPL-2.0
/* Everything else an instrument of this size can do, one turn of SELECT behind the page it belongs to. The first page
 * stays what it was and is enough alone. SELECT right goes deeper, page by page (dots say how far), left comes back,
 * HOME is out at once; SEL opens the tools of the page. Below it are the classic pages' own knobs, lists and keys
 * (pages.c, ui.c), borrowed: ui.page and the track are put on them only while one of their functions runs (dp_in,
 * dp_out), so what the rest of MYCEL knows about where it is never changes. */
enum { DF_SOUND, DF_MIX, DF_ENV, DF_LFO, DF_ARP, DF_FX, DF_GROOVE, DF_HARMONY, DF_SONG, DF_LIVE, DF_WORK, DF_NONE };
enum { DK_NOTES, DK_PAGE, DK_SOLO, DK_CHAIN };             /* what the keys do there: play, the page's own, ... */
enum { DP_SOLO = NPAGES, DP_CHAIN, DP_REC, DP_LOOK, DP_STATE };      /* pages the classic doesn't have */
enum { DP_OWN = 0xFF };                                    /* (its track: the one chosen) */
typedef struct { uint8_t page, trk, keys, only; } dp_page_t;   /* only: which knobs, a bit each */
enum { DH_STEP, DH_NUDGE, DH_TRICKS, DH_CHORD, DH_LOCKS }; /* a held step's pages */
enum { DR_CHAIN = 200, DR_CHAIN_OFF, DR_LEARN, DR_HOLD, DR_TONE, DR_AUTO, DR_STEPS };   /* rows of its own in a list */
static struct {
    uint8_t front, at, back, groove;                       /* where it hangs, how deep, the module it came from */
    uint8_t in, page, trk, reload, opening;
    uint8_t hold, block, top, punch;                       /* a held step's page; the chain's block; the list's first row */
    uint8_t step;                                          /* the list open is the held step's */
    uint8_t turns;                                         /* (its knob's own picture) */
    uint8_t bright;                                        /* a throw's name: its key + 1 */
    uint32_t load,looked;                                  /* the FM-1's load, and when it was looked at */
} dp;
#ifndef MYCEL_TONE
#define MYCEL_TONE 2
#endif
static int ls_look=MYCEL_TONE;                             /* the picture's one tone, 1..3 (baukasten_signs.c) */
static void bk_enter(int n);
static void bk_exit(void);
static void bk_page(int n);
static int bk_pending(void);
static void autosave(void);
static int bk_mode(void);
static uint32_t dp_led[3];
static int tu_teaching(void);
static void bk_loaded(void);
static void bk_drop_step(void);
static int dp_deep(void) {return bk.module==BKM_DEEP;}

/* ---- which pages there are, for this track */
static int dp_front(void)                                  /* what lies behind the page one is on */
{
    static const uint8_t of[]={DF_NONE,DF_GROOVE,DF_HARMONY,DF_NONE,DF_SONG,DF_LIVE,DF_ENV,DF_LFO,DF_ARP,DF_FX};
    if(dp_deep())return dp.front;
    if(bk.module)return of[bk.module];
    return bk.page==BK_SOUND?DF_SOUND:bk.page==BK_MIX?DF_MIX:DF_NONE;
}
static int dp_add(dp_page_t *o,int n,int page,int trk,int keys,int only)
{
    o[n]=(dp_page_t){(uint8_t)page,(uint8_t)trk,(uint8_t)keys,(uint8_t)only};
    return n+1;
}
#define DP_MOST 14
static int dp_pages(int front,dp_page_t *o)
{
    const int t=sel_trk(),kit=is_drum(t),midi=is_midi(t);
    int n=0;
#define DP(p) n=dp_add(o,n,(p),DP_OWN,DK_NOTES,15)
    switch(front){
    case DF_SOUND:
        for(int i=0;i<group_n(2);i++){
            DP(grp_page(2,i));
            if(!i&&!kit&&!midi)DP(P_FILTER);
        }
        if(kit){DP(P_ENV);DP(P_FILTER);DP(P_ENV2);DP(P_KITF);}
        break;
    case DF_MIX:
        n=dp_add(o,n,DP_SOLO,DP_OWN,DK_SOLO,1);
        DP(P_MASTER);DP(P_MASTER2);DP(P_MFILT);DP(P_MASTER3);
        break;
    case DF_ENV:
        if(kit||midi)break;
        for(int i=0;i<group_n(3);i++)if(grp_page(3,i)!=P_FILTER)DP(grp_page(3,i));
        break;
    case DF_LFO:
        if(kit||midi)break;
        DP(P_LFO);
        if(group_n(5)>1)DP(P_LFO2);
        n=dp_add(o,n,P_GLFO,DP_OWN,DK_PAGE,15);
        break;
    case DF_ARP:
        if(kit)break;
        for(int i=0;i<group_n(6);i++)if(grp_page(6,i)!=P_WEAVE)DP(grp_page(6,i));
        break;
    case DF_FX:
        if(!midi){DP(P_CHARACTER);DP(P_INSERT);}
        DP(P_FX1);DP(P_FX2);
        break;
    case DF_GROOVE:
        DP(P_BAR);
        n=dp_add(o,n,P_ARRANGE,DP_OWN,DK_NOTES,2);
        break;
    case DF_HARMONY:
        n=dp_add(o,n,DP_CHAIN,DP_OWN,DK_CHAIN,15);
        n=dp_add(o,n,P_OSC2,AUX_BRAIN,DK_PAGE,3);
        n=dp_add(o,n,P_ENGINE,AUX_BRAIN,DK_NOTES,15);
        n=dp_add(o,n,P_PLAY,AUX_BRAIN,DK_PAGE,0);
        n=dp_add(o,n,P_SUB,AUX_BRAIN,DK_PAGE,1);
        n=dp_add(o,n,P_STEPS,AUX_BRAIN,DK_PAGE,15);
        break;
    case DF_SONG:
        n=dp_add(o,n,P_ARRANGE,DP_OWN,DK_PAGE,8);
        n=dp_add(o,n,P_SONG,DP_OWN,DK_PAGE,15);
        break;
    case DF_LIVE:
        n=dp_add(o,n,P_THROWS,DP_OWN,DK_PAGE,15);
        n=dp_add(o,n,P_WEAVE,DP_OWN,DK_PAGE,15);
        n=dp_add(o,n,P_STEPS,AUX_WEAVE,DK_PAGE,15);
        n=dp_add(o,n,P_STEPS,AUX_PUNCH,DK_PAGE,15);
        n=dp_add(o,n,P_MOD,AUX_MOD,DK_PAGE,15);
        break;
    case DF_WORK:
        n=dp_add(o,n,DP_REC,DP_OWN,DK_NOTES,15);
        n=dp_add(o,n,P_SETUP,DP_OWN,DK_NOTES,7);
        n=dp_add(o,n,DP_LOOK,DP_OWN,DK_NOTES,7);
        n=dp_add(o,n,DP_STATE,DP_OWN,DK_NOTES,15);
        break;
    }
#undef DP
    return n;
}
static int dp_count(void) {dp_page_t o[DP_MOST];return dp_pages(dp_front(),o);}
static dp_page_t dp_now(void)                              /* the page shown; not deep: the one MYCEL lies on */
{
    dp_page_t o[DP_MOST];
    if(!dp_deep())return (dp_page_t){ui.page,DP_OWN,DK_NOTES,15};
    const int n=dp_pages(dp.front,o);
    if(!n)return (dp_page_t){P_STEPS,DP_OWN,DK_NOTES,0};
    return o[dp.at<n?dp.at:n-1];
}
/* ---- into the classic page, and back */
static void dp_in(void)
{
    if(dp.in++)return;
    dp_page_t p=dp_now();
    dp.page=ui.page;dp.trk=proj.trk_sel;
    if(!dp_deep())return;
    if(p.page>=NPAGES)p.page=p.page==DP_SOLO?P_MIX:p.page==DP_CHAIN?P_ENGINE:P_SETUP;
    if(dp.front==DF_WORK&&(lst.open||dp.opening))p.page=P_MIX;   /* (its list: the projects, the settings) */
    ui.page=p.page;
    if(p.trk!=DP_OWN){ui.last_inst=proj.trk_sel;proj.trk_sel=p.trk;}
}
static void dp_out(void)
{
    if(--dp.in)return;
    if(dp.reload){dp.reload=0;bk_loaded();return;}         /* (another project: nothing to go back to) */
    ui.page=dp.page;proj.trk_sel=dp.trk;
}
static void dp_project(void) {if(dp.in)dp.reload=1;}       /* (after_load) */

/* ---- MYCEL's own settings: bytes the classic reads as its defaults */
static int dp_dev(void) {const int v=proj.rsv[1]&0x3F;return proj.rsv[1]&THEME_SET&&v>=0x30?v&15:0;}   /* tone + 1, autosave 4 */
static void dp_dev_set(int v) {proj.rsv[1]=(uint8_t)(THEME_SET|(proj.rsv[1]&LARGE_TYPE)|0x30|(v&15));mark_dirty();}
static int dp_autosave(void) {return dp_dev()>>2&1;}
/* rsv[0]: 0x40, how a take starts (bits 0, 1), what it does to what is there (2, 3) */
enum { DC_NOTE, DC_BAR, DC_BARS, DC_NOW };
static int dp_count_in(void) {return proj.rsv[0]&0x40?proj.rsv[0]&3:DC_NOTE;}
static int dp_rec_mode(void) {return proj.rsv[0]&0x40?proj.rsv[0]>>2&3:0;}   /* over it, instead, longer, as LOOM decides */
static void dp_rec_set(int count,int mode) {proj.rsv[0]=(uint8_t)(0x40|count|mode<<2);mark_dirty();}

/* ---- the chain: up to eight progressions, one after the other */
static hm_block_t *dp_block(void) {return dp.block<proj.harmony.count?&proj.harmony.block[dp.block]:0;}
static int dp_chained(void) {return proj.band.link[cur_scene()]==HL_CHAIN&&!proj.local[cur_scene()].degrees&&proj.harmony.count;}
static void dp_chain_done(void) {harmony_publish();mark_dirty();}
static void dp_chain_add(void)
{
    hm_chain_t *c=&proj.harmony;
    if(c->count>=HM_SLOTS)return;
    hm_block_t b=c->count?c->block[c->count-1]:scene_harmony(cur_scene());
    c->block[c->count]=b;
    dp.block=c->count++;
    dp_chain_done();
}
static void dp_chain_drop(void)
{
    hm_chain_t *c=&proj.harmony;
    if(!dp_block())return;
    for(int j=dp.block;j+1<c->count;j++)c->block[j]=c->block[j+1];
    c->count--;
    for(int j=0;j<NSCENE;j++){
        uint8_t *l=&proj.band.link[j];
        if(*l==dp.block+1||(!c->count&&*l==HL_CHAIN))*l=HL_KEEP;
        else if(*l>dp.block+1&&*l<=HM_SLOTS)--*l;
    }
    if(dp.block&&dp.block>=c->count)dp.block--;
    dp_chain_done();
    say("REMOVED",0);
}
static void dp_chain_on(int on)                            /* this scene plays the chain, or its own phrase again */
{
    const int n=cur_scene();
    if(recording()){say_no("STOP REC",0);return;}
    if(on==dp_chained())return;
    if(on&&!proj.harmony.count)dp_chain_add();
    if(on&&proj.local[n].degrees)build_store(n,(hm_block_t){0},0);   /* (undo brings it back) */
    proj.band.link[n]=on?HL_CHAIN:HL_KEEP;
    if(!proj.hm_out)proj.hm_out=3;
    dp_chain_done();
    if(playing()){
        uint32_t f=plat_lock();
        if(on)seq.hm.queued=proj.harmony;
        seq.hm.request=on?HM_CHAIN:HM_OFF;
        plat_unlock(f);
    }
}
static void dp_chain_turn(int k,int d,int reset)
{
    hm_block_t *b=dp_block();
    if(!b){dp_chain_add();return;}
    const int group=hm_moves[b->move].group,first=harmony_first(group);
    d=d>0?1:-1;
    if(k<2)b->degrees=0;                                   /* (a progression from the book, no longer the own phrase) */
    if(k==0)b->move=(uint8_t)harmony_first(reset?0:clampi(group+d,0,HM_GROUPS-1));
    if(k==1)b->move=(uint8_t)(reset?first:clampi(b->move+d,first,harmony_first(group+1)-1));
    if(k==2)b->color=(uint8_t)(reset?1:clampi(b->color+d,0,HM_COLORS-1));
    if(k==3)b->time=(uint8_t)(reset?2:clampi(b->time+d,0,HM_TIMES-1));
    dp_chain_done();
}
/* ---- a page's knobs */
static void dp_knobs(knob_t *k)
{
    memset(k,0,4*sizeof *k);
    const dp_page_t p=dp_now();
    if(!learn.track&&p.page>=NPAGES){
        for(int i=0;i<4;i++)k[i].live=-1;
        if(p.page==DP_SOLO&&!is_midi(sel_trk())){
            static const char *const how[]={"on","wet only","silent"};
            static const uint8_t at[3]={MIX_ON,MIX_WET,MIX_MUTE};
            int v=0;
            while(v<2&&at[v]!=proj.mixm[sel_trk()]%3u)v++;
            kv(k,"AUDIO",how[v],v,2);
        }else if(p.page==DP_CHAIN){
            const hm_block_t *b=dp_block();
            if(!b){kv(k,"BEGIN","-",0,1);return;}
            const int g=hm_moves[b->move].group,first=harmony_first(g);
            static const char *const time[HM_TIMES]={"1 beat","half bar","1 bar","2 bars"};
            kv(k,"STYLE",b->degrees?"own":ui_label(hm_style,g),g,HM_GROUPS-1);
            kv(k+1,"MOVE",b->degrees?"own":ui_label(hm_titles,b->move),b->move-first,harmony_first(g+1)-first-1);
            kv(k+2,"COLOR",bh_colors[b->color],b->color,HM_COLORS-1);
            kv(k+3,"TIME",time[b->time],b->time,HM_TIMES-1);
        }else if(p.page==DP_REC){
            static const char *const from[]={"1st note","1 bar","2 bars","at once"},*const mode[]={"over it","instead","longer","auto"},*const click[]={"off","rec","always"};
            const int m=dp_rec_mode(),c=dp_count_in();
            kv(k,"CLICK",click[proj.metronome%3],proj.metronome,2);
            kv(k+1,"START",from[c],c,3);
            kn(k+2,"QUANT",tpat(sel_trk())->quant,100);
            kv(k+3,"TAKE",mode[m],m,3);
        }else if(p.page==DP_LOOK){
            static const char *const tone[]={"grey","blue","green"};
            kv(k,"TONE",tone[ls_look-1],ls_look-1,2);
            kv(k+1,"AUTOSAVE",dp_autosave()?"on":"off",dp_autosave(),1);
            kv(k+2,"KEYS",proj.rsv[9]>>6==1?"bright":"soft",proj.rsv[9]>>6==1,1);
        }else if(p.page==DP_STATE){                        /* nothing to set: how the FM-1 is doing, and which MYCEL this is */
            static char a[3][12];
            kv(k,"VOICES",(num_s((uint32_t)eng_voices,a[0]),a[0]),eng_voices,eng_voices_max);
            kv(k+1,"LOAD",(s_chr(num_s(dp.load,a[1]),'%'),a[1]),dp.load,100);
            kv(k+2,"LOST",(num_s(plat_xruns(),a[2]),a[2]),clampi((int)plat_xruns(),0,99),99);
            kv(k+3,"VERSION",APP_VERSION,0,0);
        }
        return;
    }
    dp_in();
    page_knobs(k);
    dp_out();
    for(int i=0;i<4;i++)if(!((learn.track?7:p.only)>>i&1))k[i].name=0;   /* (learning: HOME is the way out) */
}
static void dp_quiet(void)                                 /* the picture says it already; only a no is worth the page */
{
    if(!ui.msg_no&&(int32_t)(ui.msg_until-plat_ms())>0)ui.msg_until=plat_ms();
}
static void dp_turn(int k,int e,int reset)
{
    const dp_page_t p=dp_now();
    const int d=e>0?1:-1;
    if(!((learn.track?7:p.only)>>k&1))return;
    if(!learn.track&&p.page>=NPAGES){
        if(p.page==DP_CHAIN)dp_chain_turn(k,e,reset);
        if(p.page==DP_SOLO&&!is_midi(sel_trk())){
            static const uint8_t at[3]={MIX_ON,MIX_WET,MIX_MUTE};
            int v=0;
            while(v<2&&at[v]!=proj.mixm[sel_trk()]%3u)v++;
            proj.mixm[sel_trk()]=at[reset?0:clampi(v+d,0,2)];
            mark_dirty();
        }
        if(p.page==DP_REC){
            if(!k){proj.metronome=(uint8_t)(reset?0:clampi(proj.metronome+d,0,2));engine_metronome(proj.metronome);mark_dirty();}
            if(k==1)dp_rec_set(reset?0:clampi(dp_count_in()+d,0,3),dp_rec_mode());
            if(k==2){uint8_t *q=&tpat(sel_trk())->quant;*q=(uint8_t)(reset?100:clampi(*q+e,0,100));mark_dirty();}
            if(k==3)dp_rec_set(dp_count_in(),reset?0:clampi(dp_rec_mode()+d,0,3));
        }
        if(p.page==DP_LOOK){
            const int tone=reset&&!k?MYCEL_TONE:!k?clampi(ls_look+d,1,3):ls_look,save=k?!reset&&d>0:dp_autosave();
            if(k==2){proj.rsv[9]=(uint8_t)((proj.rsv[9]&63u)|(!reset&&d>0?64u:0u));mark_dirty();return;}
            if(k==3)return;
            if(save)proj.rsv[2]&=(uint8_t)~AUTOSAVE_OFF;
            dp_dev_set(tone|save<<2);
        }
        return;
    }
    dp_in();
    if(learn.track)learn_knob(k,e);
    else if(reset){if(!knob_reset(k)&&p.page!=P_SETUP&&p.page!=P_STEPS)say_no("NO HOME","turn it");}
    else{
        if(p.page==P_ENGINE&&p.trk==AUX_BRAIN&&proj.local[cur_scene()].degrees&&k<2)say_no("ITS CHORDS SAY IT","HOME");
        else knob(k,e);
    }
    dp_out();
    dp_quiet();
}
static int dp_presets_own(const dp_page_t *p)              /* (inside dp_in) */
{
    return p->page<NPAGES&&(slot_pg(ui.page)>=0||ui.page==P_FILTER||ui.page==P_KITF||ui.page==P_THROWS||ui.page==P_MOD||ui.page==P_ARRANGE||ui.page==P_SONG||sl_page()||
           (p->trk==AUX_BRAIN&&ui.page==P_OSC2)||(p->trk!=DP_OWN&&ui.page==P_STEPS));
}
/* PRESETS: what the page has more than one of, else the instrument's sounds as ever. 1: it was the page's */
static int dp_preset(int d)
{
    const dp_page_t p=dp_now();
    if(p.page==DP_CHAIN){
        hm_block_t *b=dp_block();
        if(b){b->root=(uint8_t)((b->root+12+d)%12);dp_chain_done();}
        return 1;
    }
    dp_in();
    const int own=dp_presets_own(&p);
    if(own){presets(d);dp.turns=(uint8_t)(dp.turns+d);}
    dp_out();
    dp_quiet();
    return own;
}
/* ---- a page's keys */
static int dp_keys_own(void) {return learn.track||(dp_deep()&&dp_now().keys!=DK_NOTES);}
static void dp_solo_key(int w,int b)
{
    if(b>=0&&b<NTRK){
        const unsigned m=ui.solo^1u<<b;
        solo_end();
        ui.solo=ui.solo_lat=(uint16_t)m;
    }else if(w>=0&&w<NDRUM&&is_drum(sel_trk())){
        mix_sound(sel_trk(),w);
        ui.dsound=(uint8_t)w;
        dp_quiet();
    }
}
static void dp_key(int k,int w,int b,int down)
{
    const dp_page_t p=dp_now();
    if(!learn.track&&p.keys==DK_SOLO){if(down)dp_solo_key(w,b);return;}
    if(!learn.track&&p.keys==DK_CHAIN){
        if(!down||w<0||w>=HM_SLOTS)return;
        if(w<proj.harmony.count)dp.block=(uint8_t)w;
        else dp_chain_add();
        return;
    }
    if(!learn.track&&p.page==P_OSC2&&p.trk==AUX_BRAIN&&(b<0||b>=NTRK))return;   /* (the chain's keys are on the page before) */
    if(down&&p.page==P_THROWS&&k<24)dp.bright=(uint8_t)(k+1);
    const uint32_t keys=ui.keys,btn=ui.btn;
    dp_in();
    ui.btn=0;                                              /* (a button held means something else on the classic pages) */
    if(down)key_down(k);
    else key_up(k);
    ui.btn=btn;ui.keys=keys;
    dp_out();
    if(p.page!=P_THROWS||k<24)dp_quiet();
}
static void dp_release(void)                               /* before the page goes away under them */
{
    for(int k=0;k<NKEYS;k++)if(bk.hand[k]==BK_DEEP){
        ui.held_used=1;
        dp_key(k,ordinal(WHITE_K,16,k),ordinal(BLACK_K,11,k),0);
        bk.hand[k]=BK_HOME;                                /* (its key up means nothing any more) */
    }
    ui.held=ui.held_used=ui.held_multi=0;
    ui.wv_step=0xFF;
}
static void dp_off_page(void)                              /* what only sounds while one looks at it */
{
    dp_release();
    const int page=dp_deep()?dp_now().page:0;
    if(page==DP_SOLO)solo_end();
    if(page==P_THROWS&&live.entered){dp_in();live_command(24);dp_out();}   /* (all of it goes back by itself, a bar long) */
    learn_close();
}
static void dp_list_shut(void)
{
#if LOOM_CARD
    if(cfb.on)fb_done();
#endif
    lst.open=lst.bt=lst.sub=dp.step=0;
}
static void dp_close(void)
{
    dp_off_page();
    dp_list_shut();
}
/* ---- deeper, back */
static int dp_open(int front)
{
    dp_page_t o[DP_MOST];
    if(!dp_pages(front,o))return 0;
    const int from=bk.module,groove=bg.back;
    if(recording())rec_off();
    bk_exit();
    memset(&dp,0,sizeof dp);
    dp.front=(uint8_t)front;dp.back=(uint8_t)from;dp.groove=(uint8_t)(from==1?groove:0);
    bk.module=BKM_DEEP;
    harmony_init();
    if(front!=DF_WORK)tu_open();                           /* (the first time: its own short chapter) */
    return 1;
}
static void dp_leave(void)
{
    const int back=dp.back,groove=dp.groove,work=dp.front==DF_WORK;
    bk_exit();
    if(work)bk_page(BK_OVERVIEW);
    else if(back){
        bk_enter(back);
        if(bk.module==1)bg.back=(uint8_t)groove;
    }
}
static void dp_step(int d)
{
    if(!dp_deep()){
        if(d>0&&dp_front()!=DF_NONE)dp_open(dp_front());
        return;
    }
    const int n=dp_count(),at=dp.at+d;
    if(at<0){dp_leave();return;}
    if(at>=n)return;
    dp_off_page();
    dp.at=(uint8_t)at;
    dp.bright=0;
}
/* ---- the tools: SEL's list */
static void dp_row(const char *name,const char *val,int id) {list_add(name,val,LK_PICK,id);}
static int dp_row_gone(int kind,int id,int bar)            /* not here: it has a place of its own, or nothing to do in MYCEL */
{
    const int front=dp_deep()?dp.front:DF_NONE;
    if(kind==LK_MENU)return id>=SM_PAGE||id==SM_PROJECTS||id==SM_SCREEN||(front!=DF_WORK&&id==SM_SETTINGS);   /* (projects: SAVE opens the chooser) */
    if(kind==LK_KNOB){
        const int pg=id>>2,p=pg==P_ENGINE&&!(id&3)&&!is_aux(sel_trk())?tp_page_param(pg,0,sel_trk()):-1;
        const int kd=p>=0?tp_info_par(p,selected_track()->par)->kind:-1;
        return kd!=PK_SAMPLE&&kd!=PK_INST;                 /* (every other knob is on a page) */
    }
    if(bar&&(id==A_COPY_BAR||id==A_PASTE||id==A_CLEAR_BAR||id==A_DUP_BAR))return 1;   /* (HOME with the last upper keys, SEL's broom) */
    if(id==A_FOLLOW)return front!=DF_HARMONY;
    return id==A_THEME||id==A_LARGE_TYPE||id==A_GLOW||id==A_MOD_VIEW||id==A_AUTOSAVE||id==A_SONG_BUILD;
}
static void dp_trim(void)                                  /* (list_tidy) */
{
    int j=0;
    const dp_page_t p=dp_now();
    if(dp_deep()&&p.page==DP_CHAIN){
        lst.n=0;
        dp_row("PLAYS HERE",dp_chained()?"on":"off",DR_CHAIN);
        if(dp_block())list_add("REMOVE BLOCK",0,LK_ACTION,DR_CHAIN_OFF);
        return;
    }
    if(dp_deep()&&p.page==DP_SOLO){lst.n=0;return;}
    for(int i=0,bar=0;i<lst.n;i++){
        if(lst.row[i].kind==LK_HEAD)bar=lst.row[i].name[0]=='b'&&lst.row[i].name[1]=='a';
        if(!dp_row_gone(lst.row[i].kind,lst.row[i].id,bar))lst.row[j++]=lst.row[i];
    }
    lst.n=(uint8_t)j;
    if(lst.sub||lst.bt)return;
    if(dp_deep()&&dp.front==DF_WORK)list_add("NEW PROJECT",0,LK_ACTION,A_NEW_PROJ);
    if(dp_deep()&&dp.front==DF_ARP&&!is_midi(sel_trk())){
        list_add("LEARN A CHORD",0,LK_ACTION,DR_LEARN);
        dp_row("KEYS STAY DOWN",latch_track?"on":"off",DR_HOLD);
    }
    if(!dp_deep()&&bk.page==BK_GRID)list_add("STEP BY STEP",0,LK_ACTION,DR_STEPS);
}
static void dp_latch(int on)
{
    const int t=sel_trk();
    if(on&&(pl_type(t)>PL_STRUM||is_drum(t))){say_no("PLAYER","off, arp or strum");return;}
    latch_end();
    ui.nrem=0;
    if(on)latch_track=(uint8_t)(t+1);
}
static void dp_learn(void)
{
    const int t=sel_trk();
    if(pl_type(t)>PL_STRUM){say_no("PLAYER","off, arp or strum");return;}
    latch_end();
    learn.track=(uint8_t)(t+1);
    learn.mode=seq.player[t].grip_kind==2?2:1;
    learn.n=learn.shape=0;
}
static void dp_steps_on(void)                              /* write one after the other, in no hurry */
{
    if(playing()||pat_none(sel_trk())){say_no(playing()?"STOP /":"NO PATTERN",0);return;}
    bk.loan=0;bk_drop_step();
    undo_pat(sel_trk(),sel_pat(),0);
    ui.rec_armed=1;
    ui.cursor=(uint8_t)step_shown(0);
}
static int dp_own_row(int d)                               /* 1: it was one of those; d 0: SEL */
{
    if(!lst.n)return 0;
    const int id=lst.row[lst.sel].id,kind=lst.row[lst.sel].kind;
    if(id<DR_CHAIN||(kind!=LK_PICK&&kind!=LK_ACTION))return 0;
    if(kind==LK_ACTION&&d)return 1;
    if(id==DR_CHAIN)dp_chain_on(d?d>0:!dp_chained());
    if(id==DR_HOLD)dp_latch(d?d>0:!latch_track);
    if(kind==LK_PICK)return 1;
    lst.open=0;
    if(id==DR_CHAIN_OFF)dp_chain_drop();
    if(id==DR_LEARN)dp_learn();
    if(id==DR_STEPS)dp_steps_on();
    return 1;
}
static void dp_list_open(void)
{
    if(learn.track){learn_knob(0,1);return;}
    if(dp_deep())dp_release();
    dp.step=ui.held!=0;ui.held_used=1;
    dp.opening=1;
    dp_in();
    list_open();
    dp_out();
    dp.opening=0;dp.top=0;
}
static void dp_list_turn(int i,int e)                      /* SELECT goes along the rows, every other knob changes the row */
{
    dp_in();
#if LOOM_CARD
    if(cfb.on)fb_move(e);
    else
#endif
    if(i==EN_SELECT)list_move(e>0?1:-1);
    else if(!dp_own_row(e))list_change(e);
    dp_out();
}
static void dp_list_sel(void)
{
    dp_in();
#if LOOM_CARD
    if(cfb.on)fb_enter();
    else
#endif
    {
        list_build();
        if(!dp_own_row(0))list_sel();
    }
    dp_out();
}
static int dp_list_back(void)                              /* 0: none was open */
{
    if(learn.track){learn_close();return 1;}
    if(!lst.open)return 0;
    dp_in();
#if LOOM_CARD
    if(cfb.on)fb_back();
    else
#endif
    list_back();
    dp_out();
    return 1;
}
static void dp_ask_end(int yes) {dp_in();ask_end(yes);dp_out();}

/* ---- a step held in the grid: SELECT turns to what else it can have */
static int dp_locks(uint8_t *o)
{
    const int kit=sel_drum();
    int n=0;
    for(int i=0;i<group_n(2)&&n<7;i++)o[n++]=(uint8_t)grp_page(2,i);
    if(is_midi(sel_trk()))return n;
    o[n++]=P_FILTER;o[n++]=P_ENV;
    if(kit)return n;
    if(!is_acid(sel_trk()))o[n++]=P_ENV2;
    o[n++]=P_CHARACTER;o[n++]=P_INSERT;o[n++]=P_LFO;
    return n;
}
static int dp_hold_kind(int at,int *lock)                  /* which page the at-th is; at least the count */
{
    uint8_t o[16];
    const int kit=sel_drum(),n=dp_locks(o),i=at-(kit?DH_CHORD:DH_LOCKS);
    *lock=i>=0&&i<n?o[i]:0;
    return i>=0?DH_LOCKS:at;
}
static int dp_hold_count(void) {uint8_t o[16];return (sel_drum()?DH_CHORD:DH_LOCKS)+dp_locks(o);}
static void dp_hold_off(void)
{
    ui.held_pg=ui.trickpg=ui.lockpg=ui.chordmode=0;
    step_chord_listen();
    ui.chord_held=0;
    dp.hold=0;
}
static void dp_hold(int d)
{
    int lock;
    const int n=dp_hold_count(),at=clampi(dp.hold+d,0,n-1);
    dp_hold_off();
    dp.hold=(uint8_t)at;
    const int kind=dp_hold_kind(at,&lock);
    ui.held_used=1;
    if(kind!=DH_STEP&&step_empty(ui_step(sel_tpat(),held_step_index())))step_toggle(ui.held_first);
    ui.held_used=1;
    ui.held_pg=kind==DH_NUDGE;
    ui.trickpg=kind==DH_TRICKS;
    if(kind==DH_LOCKS)ui.lockpg=(uint8_t)(lock+1);
    if(kind==DH_CHORD){
        ui.chordmode=1;ui.chord_pool=0;
        ui.chord_held=ui.held;ui.chord_bar=ui.bar;ui.chord_pat=(uint8_t)sel_pat();
    }
}
static int dp_chording(void) {int l;return ui.held&&dp.hold&&dp_hold_kind(dp.hold,&l)==DH_CHORD;}
static void dp_hold_turn(int k,int e)                      /* (page 1 and on; the first is bk_turn's) */
{
    if(ui.trickpg)trick_knob(k,e);
    else if(ui.lockpg)lock_knob(k,e);
    else if(ui.held_pg&&!k)step_knob(4,e>0?1:-1);
    dp_quiet();
}
/* ---- every frame */
static void dp_tick(void)
{
    ls_look=dp_dev()&3?dp_dev()&3:MYCEL_TONE;
    if(dp_deep()){
        const int n=dp_count();
        if(!n)dp_leave();
        else if(dp.at>=n)dp.at=(uint8_t)(n-1);
    }
    if(dp_deep()&&dp_now().page==DP_STATE&&plat_ms()-dp.looked>500u){dp.looked=plat_ms();dp.load=plat_cpu_pct();}
    dp_in();
#if LOOM_CARD
    card_pick_tick();
    if(cfb.on&&(!lst.open||plat_sd_state()!=1))fb_done();
#endif
    live_tick();
    if(lst.open){
        list_build();
        if(!lst.n)lst.open=0;
    }
    if(lst.open||seq.hm.try_scene||dp.punch){              /* (a rhythm, a tune, a harmony to choose is heard before it is taken) */
        const int row=lst.open&&lst.n?lst.row[lst.sel].id:-1,hears=lst.open&&lst.row[lst.sel].kind==LK_PICK&&(row==A_RHYTHM||row==A_GROOVE||row==A_MELODY||row==A_HARMONIZE);
        if(hears||dp.punch)rh_listen();
        dp.punch=(uint8_t)hears;
    }
    sb_tick();
    dp_out();
    hear_tick();
    if(latch_track&&(latch_track!=sel_trk()+1||recording()||pl_type(sel_trk())>PL_STRUM))latch_end();
    if(ui.rec_armed&&(playing()||bk.page!=BK_GRID||bk.module||pat_none(sel_trk())))ui.rec_armed=0;
    if(dp.hold)step_chord_listen();
    if(dp_autosave()&&!tu_teaching()&&!bk_pending()&&!bk.menu&&bk.page!=BK_PROJECT)autosave();
}
/* what a knob's click is worth on the list or a deep page: the classic's own feel (accel) */
static void dp_record(int start)                           /* how a take begins, as the workshop says */
{
    const int c=dp_count_in();
    if(!start){seq_rec(&seq,1);return;}
    seq_rec(&seq,c==DC_NOTE?2:1);
    seq.count_in=(uint8_t)(c==DC_BAR?1:c==DC_BARS?2:0);
}
