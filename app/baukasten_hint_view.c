// SPDX-License-Identifier: MPL-2.0
/* The hint space (HeiaH, 2026-12-31): where the small keyboard is, after three quiet seconds, one after the other what plus
 * what makes what. Only what does something on this page now; a touch, and the keyboard is back. One row in hn_can, one
 * picture in hn_view for each. Every one of them is tapped, first the one, then the other. */
enum { HN_NO, HN_BIN, HN_UNDO, HN_REDO, HN_TRACK, HN_FRONT, HN_CHORDS, HN_RESET, HN_STEPS, HN_BOXES, HN_N };
static int hn_can(int h)                                   /* it does something here, now */
{
    const int deep=dp_deep(),m=bk.module;
    switch(h){
    case HN_BIN:return bk_bin()!=0&&!recording();
    case HN_UNDO:return undo.valid&&!undo.redo&&!recording();
    case HN_REDO:return undo.valid&&undo.redo&&!recording();
    case HN_TRACK:return !m&&bk.page==BK_OVERVIEW&&!recording();
    case HN_FRONT:return m||bk.page!=BK_OVERVIEW;
    case HN_CHORDS:return m==2;
    case HN_RESET:return !deep&&!m&&(bk.page==BK_SOUND||bk.page==BK_MIX);
    case HN_STEPS:return !m&&bk.page==BK_GRID&&!pat_none(sel_trk());
    case HN_BOXES:return !m&&bk.page==BK_OVERVIEW&&!recording();
    }
    return 0;
}
static int hn_now(void)                                    /* which one shows; none: the small keyboard */
{
    if(!bk.page||ui.ask||bk.menu||lst.open||ui.keys||ui.btn||ui.held||learn.track||ta_on()||ui.rec_armed||seq_writing()||bk_pending()||bk_saying()||bk_mode()!=BK_PLAY)return HN_NO;
    if(bk.module==5||plat_ms()-ui.act_t<3000u)return HN_NO;
    int n=0,at;
    for(int h=1;h<HN_N;h++)n+=hn_can(h);
    if(!n)return HN_NO;
    at=(int)((plat_ms()-ui.act_t-3000u)/3500u%(unsigned)(n+1));   /* (and once round the keyboard) */
    for(int h=1;h<HN_N;h++)if(hn_can(h)&&!at--)return h;
    return HN_NO;
}
static void hn_view(int h)
{
    const int y=163;
    cv_rect(67,y-1,11,3,BK_MID);cv_rect(71,y-5,3,11,BK_MID);     /* plus, makes */
    cv_rect(135,y-4,11,3,BK_MID);cv_rect(135,y+2,11,3,BK_MID);
    sg_cap(38,y,h==HN_STEPS?B_SEQ:h==HN_BOXES?B_SAVE:B_HOME,40,20,LS_LINE);
    if(h==HN_BIN){                                         /* the last white key */
        for(int i=0;i<4;i++)cv_round(86+10*i,152,9,23,1,i==3?TU_PINK:LS_KEY);
        cv_rect(126,150,2,27,LS_LINE);
        bin_sign(bk_bin(),172,y,BK_BG);bin_to(186,y);sg_trash(204,y,1,BK_NO);
    }else if(h==HN_TRACK){                                 /* a black key: that instrument */
        const int t=(sel_trk()+1)%NTRK;
        for(int i=0;i<4;i++)cv_round(86+10*i,152,9,23,1,LS_KEY);
        for(int i=0;i<3;i++)cv_rect(92+10*i,152,7,14,i==1?TU_PINK:LS_HOLE);
        sg_role(sg_role_of(t),184,y,15,BK_LIGHT,BK_BG);
    }else if(h==HN_CHORDS){
        for(int i=0;i<4;i++)cv_round(86+10*i,152,9,23,1,i==1?TU_PINK:LS_KEY);
        cv_rect(83,150,2,27,LS_LINE);
        for(int i=0;i<8;i++)cv_round(156+9*i,152,8,23,1,bk_degree[i+1]);
    }else if(h==HN_RESET){sg_knob(105,y,12,cap_ink[0],6,10);sg_knob(172,y,12,cap_ink[0],0,10);sg_back(204,y,1,BK_INK);}
    else{
        sg_cap(105,y,h==HN_UNDO?B_REC:h==HN_REDO?B_PLAY:h==HN_STEPS?B_SEQ:h==HN_BOXES?B_SAVE:B_HOME,40,20,LS_LINE);
        if(h==HN_UNDO||h==HN_REDO)sg_back(184,y,h==HN_UNDO?1:-1,BK_INK);
        else if(h==HN_STEPS)for(int i=0;i<8;i++){cv_round(156+9*i,152,8,23,1,LS_KEY);if(!(i&3))cv_rect(158+9*i,164,4,8,TU_PINK);}
        else if(h==HN_BOXES)for(int i=0;i<3;i++)sg_box(167+27*i,175,10,BK_LIGHT);
        else for(int i=0;i<8;i++)cv_round(158+34*(i/4),151+6*(i%4),31,5,1,i==sel_trk()?TU_PINK:LS_LINE);
    }
}
