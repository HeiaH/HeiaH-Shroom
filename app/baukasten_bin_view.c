// SPDX-License-Identifier: MPL-2.0
/* The bin in the hand (baukasten_bin.c): each thing on its key with a small red bin under it. */
static const uint16_t bk_degree[9];
static void ls_key(int x,int y,int w,int bottom,uint16_t c);
static void ls_tab(int x,int y,int h,uint16_t c);
static void ls_long_keys(int y,int bottom,unsigned live);
static int ls_wide_tab(int i);
static void bk_steps_view(void);
static void bk_num(int x,int y,int n,uint16_t c);
static void sg_song(int x,int y,uint16_t c);
static void bin_sign(int what,int x,int y,uint16_t on)     /* what goes in */
{
    int t=sel_trk();
    if(what==BIN_NOTES||what==BIN_SCENES)for(int i=0;i<NTRK&&!bin_clip(t);i++)t=i;   /* (one that has something) */
    if(what==BIN_NOTES||what==BIN_STEPS||what==BIN_SCENES)sg_role(sg_role_of(t),x,y,15,BK_LIGHT,on);
    else if(what==BIN_SOUND)sg_kit(sel_dsound(),x,y,1,BK_LIGHT);
    else if(what==BIN_CHORDS||what==BIN_BLOCKS)sg_role(SG_HARMONY,x,y,15,BK_LIGHT,on);
    else if(what==BIN_FX||what==BIN_LANE)fx_glyph(FX_SWIRL,x,y,1,BK_LIGHT);
    else if(what==BIN_ARP)ar_glyph(AR_UP,x,y,1,BK_LIGHT);
    else if(what==BIN_LFO||what==BIN_MOD)lf_glyph(LF_WAVE,x,y,1,BK_LIGHT);
    else sg_song(x,y,BK_LIGHT);
}
static void bin_to(int x,int y) {for(int i=0;i<4;i++)cv_rect(x+i,y-3+i,1,7-2*i,BK_LIGHT);}
static void bin_view(void)
{
    const int k=bin_kind(),pg=ui.scene_pg*16;
    if(k==BIN_NOTES){                                      /* the eight tracks' clips */
        ls_long_keys(32,178,0);
        for(int i=0;i<NTRK;i++){
            const int x=ls_wide_tab(i),has=bin_has(-1,i);
            ls_tab(x,32,124,has?i==sel_trk()?LS_BED:LS_HOLE:LS_CASE);
            sg_role(sg_role_of(i),x,50,15,has?BK_LIGHT:LS_LIP,has?LS_HOLE:LS_CASE);
            if(!has)continue;
            const tpat_t *tp=tpat(i);
            for(int j=0;j<16&&j<tp_len(tp);j++)cv_rect(x-6+8*(j&1),66+6*(j/2),5,4,step_empty(ui_step(tp,j))?LS_RAIL:TU_PINK);
            sg_trash(x,130,1,BK_NO);
        }
    }else if(k==BIN_SOUND||k==BIN_STEPS)bk_steps_view();
    else for(int i=0;i<16;i++){
        const int has=bin_has(i,-1),x=15*i,m=x+7;
        ls_key(x,34,15,178,has?LS_KEY:LS_TAPE);
        if(!has)continue;
        if(k==BIN_CHORDS)round_box(x+2,62,11,92,2,bk_degree[proj.local[bh.scene].degrees>>(4*(i-8))&15u]);
        else if(k==BIN_SONG){so_hill(so_kind(so.was.p[i-8]),x+2,128,11,62,LS_LINE);so_glyph(so_kind(so.was.p[i-8]),m,142,1,BK_LIGHT);}
        else if(k==BIN_SLOTS||k==BIN_BLOCKS||k==BIN_SCENES)
            bk_num(m,140,k==BIN_SLOTS?pats.song.slot[bin_slot_first()+i].scene+1:k==BIN_SCENES?pg+i+1:i+1,BK_LIGHT);
        else cv_round(x+2,112,11,38,2,TU_PINK);
    }
    if(k==BIN_SCENES)for(int i=0;i<NTRK;i++){
        const int has=bin_has(-1,i),x=bk_fan[i];
        ls_tab(x,34,56,has?LS_HOLE:LS_CASE);
        sg_role(sg_role_of(i),x,48,15,has?BK_LIGHT:LS_LIP,has?LS_HOLE:LS_CASE);
        if(has)sg_trash(x,68,1,BK_NO);
    }
    if(k!=BIN_NOTES)for(int i=0;i<16;i++)if(bin_has(i,-1)){cv_rect(15*i,163,15,14,LS_HOLE);sg_trash(15*i+7,170,1,BK_NO);}
    sg_button(30,210,B_HOME,LS_LINE);sg_tick(66,209,9,BK_GREEN);   /* done; or all of it */
    if(!bin_all_has())return;
    sg_button(136,210,B_SEL,LS_LINE);
    bin_sign(k,170,210,BK_BG);bin_to(184,210);sg_trash(204,210,2,BK_NO);
}
