// SPDX-License-Identifier: MPL-2.0
/* Index order follows the two physical rows. The display is a transient
 * legend only. A chord can be played before the legend appears. */
static uint8_t home_used;
static int home_ready(void)
{
    return !home_used && !ui.ask && !lst.open && !ui.card && !ui.held &&
           !ui.keys && !ui.chordmode && !recording() && !learn.track;
}
static int home_show(void)
{
    return ui.btn == (1u << B_HOME) && home_ready() &&
           plat_ms() - ui.btn_t[B_HOME] >= 180;
}
static int home_blocked(int i, int t)
{
    if (i == B_ARP) return is_drum(t) || pl_type(t) > PL_STRUM;
    return (i == B_SAVE || i == B_LFO || i == B_ENV) && is_midi(t);
}
static void draw_home_map(void)
{
    static const char *const key[] = {"FX","SEL","ENV","LFO","EDIT","GLO","HOME","SAVE","ARP","SEQ","PLAY","REC"};
    static const char *const job[] = {"Throws","Pitch","Voice","LFO","Sound","Route","Back","Spore","Chord","Feel","Redo","Undo"};
    static const uint8_t icon[12][7]={
        {1,1,5,5,21,21,21},{4,14,21,4,4,4,4},{21,21,21,21,21,21,21},
        {0,8,20,21,5,2,0},{4,14,4,4,4,14,4},{17,17,10,4,4,4,4},
        {4,10,17,31,17,21,21},{4,14,31,31,4,4,14},{3,5,5,5,7,28,24},
        {0,31,0,21,0,31,0},{0,4,2,31,2,4,0},{0,4,8,31,8,4,0}
    };
    int t = inst_trk();
    if (!begin_main(hash_tag(0x484f4d45u + (unsigned)t))) return;
    if (LARGE) {
        static const char *const pairs[] = {
            "FX Throw","SEL Pitch","ENV Voice","LFO Mod","EDIT Osc","GLO Map",
            "HOME Exit","SAVE New","ARP Chord","SEQ Feel","PLAY Redo","REC Undo"
        };
        for (int i=0;i<12;i++)
            text_c(40+80*(i%3),i/3*(MAIN_H/4),&FONT_XS,pairs[i],home_blocked(i,t)?K_DIM:cap_ink[i/3]);
        main_blit();
        return;
    }
    int h = (MAIN_H-21)/2;
    text_c(120,1,&FONT_XS,"HOME  +  TAP A BUTTON",K_TEXT);
    for (int i=0;i<12;i++) {
        int x=40*(i%6), y=19+h*(i/6);
        uint16_t color=home_blocked(i,t)?K_DIM:cap_ink[i<6?0:i<10?1:2];
        cv_round(x+1,y,38,h-2,4,i==B_HOME?color:K_PANEL);
        text_c(x+20,y+2,&FONT_XS,key[i],i==B_HOME?CAP_BLACK:color);
        if (h>=49)
            for (int r=0;r<7;r++) for (int j=0;j<5;j++)
                if (icon[i][r] & (16>>j))
                    cv_rect(x+15+j*2,y+h/2-7+2*r,2,2,i==B_HOME?CAP_BLACK:color);
        int w=text_w(&FONT_XS,job[i]);
        text_fit(x+(w<36?(40-w)/2:2),y+h-18,&FONT_XS,job[i],36,i==B_HOME?CAP_BLACK:home_blocked(i,t)?K_DIM:K_TEXT);
    }
    main_blit();
}
