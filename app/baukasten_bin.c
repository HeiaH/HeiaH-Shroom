// SPDX-License-Identifier: MPL-2.0
/* The bin: HOME, then the last white key, on every page the same. It is taken into the hand: the keys show what lies on
 * the page, each thing on its own key, and a press on it throws that one away. SEL throws away all of it at once, HOME
 * puts the bin down. Nothing is asked: HOME, REC brings back what went last (on one pattern, one scene, one song: all
 * that went while the bin was in the hand). What there is only one of (an effect, an arpeggio, what moves) goes at once. */
enum { BIN_NO, BIN_NOTES, BIN_SOUND, BIN_CHORDS, BIN_FX, BIN_ARP, BIN_LFO, BIN_SONG,
       BIN_STEPS, BIN_BLOCKS, BIN_SLOTS, BIN_SCENES, BIN_LANE, BIN_WEAVE, BIN_MOD };
static void act_clear_notes(void);
static void act_clear_locks(void);
static void act_clear_scene(void);
static void do_clear_song(void);
static void mod_edited(void);
static void bk_record(void);
static int bin_kind(void)                                  /* what lies on this page, if something does */
{
    const int m=bk.module;
    if(ui.ask||bk.page==BK_PROJECT||lst.open||learn.track||m==5)return BIN_NO;
    if(m==2)return BIN_CHORDS;
    if(m==4)return BIN_SONG;
    if(m==7)return BIN_LFO;
    if(m==8)return BIN_ARP;
    if(m==9)return BIN_FX;
    if(dp_deep()){
        const dp_page_t p=dp_now();
        if(p.page==DP_CHAIN)return BIN_BLOCKS;
        if(p.page==P_SONG)return BIN_SLOTS;
        if(p.page==P_ARRANGE&&p.keys==DK_PAGE)return BIN_SCENES;
        if(p.page==P_MOD)return BIN_MOD;
        if(p.page==P_STEPS&&p.trk==AUX_WEAVE)return BIN_WEAVE;
        if((p.page==P_STEPS&&p.trk!=DP_OWN)||p.page==P_THROWS)return BIN_LANE;
        if(dp.front==DF_WORK)return BIN_NO;
    }else if(!m&&bk.page==BK_GRID)return pat_none(sel_trk())?BIN_NO:is_drum(sel_trk())?BIN_SOUND:BIN_STEPS;
    return BIN_NOTES;
}
static int bin_clip(int t)                                 /* does it have something to play in this part? */
{
    if(pat_none(t))return 0;
    const tpat_t *tp=tpat(t);
    for(int s=0;s<tp_len(tp);s++){
        if(!pat_has(tp,s)){s+=PAGE_STEPS-1;continue;}
        if(!step_empty(ui_step(tp,s)))return 1;
    }
    return 0;
}
static int bin_lane_trk(void) {return dp_now().page==P_THROWS?AUX_PUNCH:dp_now().trk;}
static wvpat_t *bin_weave(void) {return &pats.weave[pats.scene[cur_scene()].weave%NPATT];}
static int bin_slot_first(void) {return clampi(ui.name_slot-3,0,NSONG);}   /* (as dp_song_view shows them) */
static int bin_step(int w)                                 /* the step a white key is, on the pages that have steps */
{
    const int k=bin_kind();
    return k==BIN_LANE||k==BIN_WEAVE||k==BIN_MOD?ui.bar%NBAR*16+w:step_shown(w);
}
static int bin_has(int w,int b)                            /* something lies on that key */
{
    const int k=bin_kind();
    if(b>=0)return (k==BIN_NOTES||k==BIN_SCENES)&&b<NTRK&&bin_clip(b);
    if(w<0||w>15)return 0;
    switch(k){
    case BIN_SOUND:case BIN_STEPS:{
        const int s=bin_step(w);
        if(s>=tp_len(sel_tpat()))return 0;
        const step_t *st=ui_step(sel_tpat(),s);
        return k==BIN_SOUND?kit_has(st,sel_dsound()+1):!step_empty(st);
    }
    case BIN_CHORDS:return w>7&&(proj.local[bh.scene].degrees>>(4*(w-8))&15u);
    case BIN_SONG:return w>7&&w-8<so_count(&so.was);
    case BIN_BLOCKS:return w<proj.harmony.count;
    case BIN_SLOTS:return w<8&&bin_slot_first()+w<pats.song.len;
    case BIN_SCENES:return pats.scene[(ui.scene_pg*16+w)%NSCENE].used;
    case BIN_LANE:{
        const int t=bin_lane_trk();
        return !step_empty(ui_step(&pats.pat[t][cur_pat(t)],bin_step(w)));
    }
    case BIN_WEAVE:return bin_step(w)<WV_NSTEP&&wv_mask(&bin_weave()->st[bin_step(w)])!=0;
    case BIN_MOD:{
        const int l=mod_lane_now(),s=bin_step(w);
        return l>=0&&s<md_len(&pats.mod[mod_pat_now()])&&mod_val_at(pats.lane,l,s)!=LOCK_NONE;
    }
    }
    return 0;
}
static int bk_bin(void)                                    /* what goes in here: nothing there, the key stays dark */
{
    const int k=bin_kind(),m=bk.module;
    int some=0;
    if(!k)return BIN_NO;
    if(k!=BIN_NOTES&&k!=BIN_SOUND&&k!=BIN_STEPS&&seq_writing())return BIN_NO;
    if(k==BIN_FX)return fx_kind(fx.was)?k:BIN_NO;
    if(k==BIN_ARP)return ar_kind(ar.was)?k:BIN_NO;
    if(k==BIN_LFO)return lf_kind(mo.was)?k:BIN_NO;
    if(k==BIN_CHORDS)return cur_scene()==bh.scene&&proj.local[bh.scene].degrees?k:BIN_NO;
    if(k==BIN_SLOTS)return pats.song.len?k:BIN_NO;
    if(k==BIN_SOUND||k==BIN_STEPS)return bin_clip(sel_trk())?k:BIN_NO;
    if(k==BIN_LANE){
        const int t=bin_lane_trk();
        for(int s=0;s<tp_len(&pats.pat[t][cur_pat(t)])&&!some;s++)some=!step_empty(ui_step(&pats.pat[t][cur_pat(t)],s));
    }else if(k==BIN_WEAVE)for(int s=0;s<WV_NSTEP&&!some;s++)some=wv_mask(&bin_weave()->st[s])!=0;
    else if(k==BIN_MOD){
        const int l=mod_lane_now();
        for(int s=0;l>=0&&s<md_len(&pats.mod[mod_pat_now()])&&!some;s++)some=mod_val_at(pats.lane,l,s)!=LOCK_NONE;
    }else{
        for(int i=0;i<16&&!some;i++)some=bin_has(i,-1);
        for(int i=0;i<NTRK&&!some;i++)some=bin_has(-1,i);
    }
    (void)m;
    return some?k:BIN_NO;
}
/* What SEL throws away on it: all that is on the page; of eight tracks the one chosen, of a kit the drum shown */
static int bin_all_has(void)
{
    const int k=bin_kind(),t=sel_trk();
    if(k==BIN_NOTES||k==BIN_SCENES)return bin_clip(t);
    if(k!=BIN_SOUND)return bk_bin()!=0;
    for(int s=0;s<tp_len(sel_tpat());s++)if(kit_has(ui_step(sel_tpat(),s),sel_dsound()+1))return 1;
    return 0;
}
/* ---- one step back: all that went while the bin was in the hand is one, where it is of one kind */
static struct { uint8_t link[NSCENE]; hm_chain_t chain; } *bin_kept(void) {return (void *)&undo.u;}
_Static_assert(sizeof(*bin_kept())<=sizeof undo.u && sizeof(lane_t)<=sizeof undo.u, "the undo stage");
static void bin_swap(void)                                 /* (do_undo) */
{
    if(undo.kind==U_LANE){swap_bytes(&pats.lane[undo.n],&undo.u,sizeof(lane_t));mod_edited();return;}
    swap_bytes(proj.band.link,bin_kept()->link,sizeof proj.band.link);
    swap_bytes(&proj.harmony,&bin_kept()->chain,sizeof proj.harmony);
    dp_chain_done();
}
static int bin_goes_on(int kind) {return bk.bin==2&&undo.valid&&!undo.redo&&undo.kind==kind;}
static void bin_stage(void)                                /* before something goes */
{
    if(bk.bin==2)undo.t=plat_ms();                         /* (as if it had been a moment ago: undo_run) */
    else undo.valid=0;                                     /* (a step of its own, whatever was changed just before) */
}
static void bin_did(void)
{
    bk.bin=2;
    ui.msg_until=plat_ms();                                /* (it is seen on the key) */
    if(bk_bin())return;
    bk.bin=0;
    say("REMOVED",0);
}
/* A pattern whose way back is not whole (more movement recorded than one step back holds, no room for its pages): only
 * there it asks first, once while the bin is in the hand */
static struct { uint8_t sure; int8_t w,b; } bin_ask;
static void bin_key(int w,int b);
static void bin_all(void);
static void bin_yes(void)
{
    bin_ask.sure=1;
    if(bin_ask.w<0&&bin_ask.b<0)bin_all();
    else bin_key(bin_ask.w,bin_ask.b);
}
static int bin_asks(int t,int w,int b)                     /* 1: not yet */
{
    undo_pat(t,cur_pat(t),1000);
    if((undo.valid&&undo.nl!=0xFFu)||bin_ask.sure)return 0;
    undo.valid=0;
    bin_ask.w=(int8_t)w;bin_ask.b=(int8_t)b;
    ask("GONE FOR GOOD?",bin_yes);
    return 1;
}
static void bin_clip_off(int t)
{
    const uint8_t was=proj.trk_sel;
    proj.trk_sel=(uint8_t)t;
    act_clear_notes();act_clear_locks();
    proj.trk_sel=was;
}
static void bin_chord_off(int i)
{
    hm_block_t b=proj.local[bh.scene];
    b.degrees&=~(15u<<(4*i));
    if(!b.degrees){                                        /* (the last one: there are none any more, as before the first) */
        const hm_block_t all=undo.u.a.local[0];
        const int on=bin_goes_on(U_BK);
        bh_remove();
        if(on)undo.u.a.local[0]=all;
        return;
    }
    if(!bin_goes_on(U_BK))bh_snapshot();
    build_write(bh.scene,b);
    bh.edit=scene_harmony(bh.scene);
    while(!bh_at(bh.slot))bh.slot=(uint8_t)((bh.slot+1)&7);
    bh.phrase=5;
    bh_publish(0);
    mark_dirty();
}
static void bin_part_off(int i)                            /* the others move up */
{
    const so_song_t old=so_old;
    const int on=bin_goes_on(U_PARTS);
    so.v=so.was;
    for(int j=i;j<SG_PARTS-1;j++){const so_part_t n=so.v.p[j+1];so.v.p[j]=n;}
    memset(&so.v.p[SG_PARTS-1],0,sizeof *so.v.p);
    so_take();
    if(on)so_old=old;
    so.touch=0;so.pick=0;
    so_send(so_n()?1:0);
}
static void bin_block_off(int i)
{
    if(!bin_goes_on(U_CHAIN)){
        undo_run(U_CHAIN,0,0,0,0);
        memcpy(bin_kept()->link,proj.band.link,sizeof proj.band.link);
        bin_kept()->chain=proj.harmony;
    }
    dp.block=(uint8_t)i;
    dp_chain_drop();
}
static void bin_mod_off(int s)
{
    const int j=mod_lane_pg(pats.lane,mod_lane_now(),s);
    if(j<0)return;
    if(!bin_goes_on(U_LANE)||undo.n!=j){
        undo_run(U_LANE,0,j,0,0);
        memcpy(&undo.u,&pats.lane[j],sizeof(lane_t));
    }
    pats.lane[j].val[LV(s)]=LOCK_NONE;
}
static void bin_key(int w,int b)                           /* the bin in the hand, a key: that one */
{
    const int k=bin_kind();
    if(k==BIN_SOUND&&b>=0){ui.dsound=(uint8_t)b;return;}   /* (another drum to look at) */
    if(!bin_has(w,b))return;
    bin_stage();
    if(b>=0?bin_asks(b,w,b):k==BIN_SOUND||k==BIN_STEPS?bin_asks(sel_trk(),w,b):k==BIN_LANE&&bin_asks(bin_lane_trk(),w,b))return;
    if(b>=0)bin_clip_off(b);
    else if(k==BIN_SOUND)step_toggle(w);
    else if(k==BIN_STEPS){undo_keep();step_wipe(sel_trk(),sel_pat(),bin_step(w));mark_dirty();}
    else if(k==BIN_CHORDS)bin_chord_off(w-8);
    else if(k==BIN_SONG)bin_part_off(w-8);
    else if(k==BIN_BLOCKS)bin_block_off(w);
    else if(k==BIN_SLOTS){
        song_t *sg=&pats.song;
        const int at=bin_slot_first()+w;
        undo_arr();
        for(int i=at;i+1<sg->len;i++)sg->slot[i]=sg->slot[i+1];
        sg->len--;
        song_edited(at,0);
        if(ui.name_slot&&ui.name_slot>=sg->len)ui.name_slot--;
        mark_dirty();
    }else if(k==BIN_SCENES){ui.ask_arg=(uint8_t)(ui.scene_pg*16+w);ui.scene_from=0xFF;act_clear_scene();}
    else if(k==BIN_LANE){
        const int t=bin_lane_trk();
        undo_pat(t,cur_pat(t),1000);
        step_wipe(t,cur_pat(t),bin_step(w));
        mark_dirty();
    }else if(k==BIN_WEAVE){undo_arr();memset(&bin_weave()->st[bin_step(w)],0,sizeof bin_weave()->st[0]);mark_dirty();}
    else if(k==BIN_MOD){bin_mod_off(bin_step(w));mod_edited();}
    bin_did();
}
static void bin_all(void)                                  /* SEL: all of it */
{
    const int k=bin_kind();
    if(!bin_all_has())return;
    bin_stage();
    if((k==BIN_NOTES||k==BIN_SCENES||k==BIN_STEPS||k==BIN_SOUND||k==BIN_LANE)&&bin_asks(k==BIN_LANE?bin_lane_trk():sel_trk(),-1,-1))return;
    if(k==BIN_NOTES||k==BIN_SCENES||k==BIN_STEPS)bin_clip_off(sel_trk());
    else if(k==BIN_SOUND)dp_in(),action_run(A_CLEAR_SOUND),dp_out();
    else if(k==BIN_CHORDS)for(int i=0;i<8&&proj.local[bh.scene].degrees;i++){if(bh_at(i)){bin_chord_off(i);bk.bin=2;}}
    else if(k==BIN_SONG)while(so_had()){bin_part_off(0);bk.bin=2;}
    else if(k==BIN_BLOCKS)while(proj.harmony.count){bin_block_off(0);bk.bin=2;}
    else if(k==BIN_SLOTS)do_clear_song();
    else if(k==BIN_LANE){
        const int t=bin_lane_trk(),p=cur_pat(t);
        undo_pat(t,p,1000);
        for(int s=0;s<tp_len(&pats.pat[t][p]);s++)if(!step_empty(ui_step(&pats.pat[t][p],s)))step_wipe(t,p,s);
        mark_dirty();
    }else if(k==BIN_WEAVE){undo_arr();memset(bin_weave()->st,0,sizeof bin_weave()->st);mark_dirty();}
    else if(k==BIN_MOD){for(int s=0;s<md_len(&pats.mod[mod_pat_now()]);s++)if(mod_val_at(pats.lane,mod_lane_now(),s)!=LOCK_NONE){bin_mod_off(s);bk.bin=2;}mod_edited();}
    bk.bin=0;
    say("REMOVED",0);
}
static void bk_bin_it(void)                                /* HOME's last white key */
{
    const int what=bk_bin();
    if(!what){say("EMPTY",0);return;}
    if(what==BIN_FX||what==BIN_ARP||what==BIN_LFO){        /* the one there is: its first knob all the way back, and kept so */
        if(what==BIN_FX){fx_change(0,0,1);fx_take();}
        else if(what==BIN_ARP){ar_change(0,0,1);ar_take();}
        else{mo_change(0,0,1);mo_take();}
        say("REMOVED",0);
        return;
    }
    if(seq_writing())bk_record();                          /* (a take that is still going: it ends here) */
    if(bk.module&&!dp_deep()&&what==BIN_NOTES)bk_exit();
    if(dp_deep())dp_release();
    bk_drop_step();
    if(what==BIN_CHORDS)bh_off();
    ui.msg_until=plat_ms();
    bk.bin=1;bin_ask.sure=0;
}
