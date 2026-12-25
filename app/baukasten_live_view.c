// SPDX-License-Identifier: MPL-2.0
/* Live's pictures (baukasten_live.c): how it gets tight, in a row; a slope that fills with K1; and at its end the drop,
 * an arrow down onto the one. On its way it counts the beats. */
static void lv_glyph(int kind,int x,int y,int k,uint16_t c)   /* 13 x 13 */
{
    static const uint16_t rows[LV_KINDS][13]={
        {0x7f,0x3f,0x1f,0x3f,0x7f,0xf7,0x1e3,0x3c1,0x780,0xf00,0x1e00,0xc00,0x0}, /* up and away */
        {0x18c6,0xf7b,0x631,0x0,0xe0,0xe0,0xe0,0xe0,0x7fc,0x3f8,0x1f0,0xe0,0x40}, /* under water */
        {0x1803,0xc06,0x60c,0x318,0x1b0,0xffe,0x1001,0x1fff,0x1555,0x1555,0x1fff,0xffe,0x0}, /* two sticks on a drum */
        {0x0,0x1f5b,0x1f5b,0x1f5b,0x1f5b,0x1f5b,0x1f5b,0x1f5b,0x1f5b,0x1f5b,0x1f5b,0x1f5b,0x0}, /* it sticks */
        {0x1fff,0x1fff,0x0,0x7ff,0x7ff,0x0,0x1ff,0x1ff,0x0,0x3f,0x3f,0x0,0x7} /* less and less */
    };
    sg_bits(rows[kind],13,13,x,y,k,c);
}
static void sg_drop(int x,int y,int k,uint16_t c)          /* down, onto the one: 13 x 13 */
{
    static const uint16_t rows[13]={0x1f0,0x1f0,0x1f0,0x1f0,0x1f0,0xffe,0x7fc,0x3f8,0x1f0,0xe0,0x40,0x1fff,0x1fff};
    sg_bits(rows,13,13,x,y,k,c);
}
static void lv_mark(int x,int y,uint16_t c) {sg_drop(x,y,1,c);}   /* the module's */
static void lv_row(int y)
{
    for(int i=0;i<LV_KINDS;i++){
        const int x=24+48*i,on=i==seq.lv_kind;
        if(on)round_box(x-15,y-9,31,19,2,TU_PINK);
        lv_glyph(i,x,y,1,on?BK_BLACK:BK_MID);
    }
}
static void lv_slope(int x,int y,int w,int h)              /* the tension */
{
    const int n=(w-6)/6,at=(seq.lv_tense*n+99)/100;
    round_box(x,y,w,h,2,BK_WELL);
    for(int i=0;i<n;i++){
        const int tall=4+(h-12)*(i+1)*(i+1)/(n*n),j=(int)((plat_ms()/60u+(unsigned)i*5u)&3u);
        const int up=i<at?tall-(seq.lv_tense>60?j:0):tall;   /* (it trembles) */
        cv_rect(x+3+6*i,y+h-4-up,5,up,i>=at?LS_RAIL:i>n*3/4?TU_PINK:cap_ink[0]);
    }
}
static void lv_big(int y,int h)                            /* the slope and the drop at its end */
{
    const int left=lv_left(),boom=lv_boom();
    if(boom){                                              /* all of it is back */
        const int t=(int)(plat_ms()-lv.t);
        round_box(6,y,228,h,3,TU_PINK);
        for(int i=0;i<5;i++)tu_shroom(34+43*i,y+h-14-((t/110+i)&1?14:0),i==2?20:14,i&1?cap_ink[i&3]:LS_HOLE,TU_CREAM);
        return;
    }
    lv_slope(6,y,162,h);
    round_box(174,y,60,h,2,left?TU_PINK:BK_WELL);
    if(!left){sg_drop(204,y+h/2-2,3,seq.lv_tense?BK_LIGHT:LS_RAIL);return;}
    const int beat=(left+3)/4,n=beat>8?8:beat;             /* so many beats, and it falls */
    sg_drop(204,y+h-26-(h-66)*(n-1)/7,2,BK_BLACK);
    for(int i=0;i<n;i++)cv_round(178+7*i,y+4,5,8,1,BK_BLACK);
}
static void lv_view(void) {lv_row(42);lv_big(56,86);}
static void lv_choice(void)                                /* where the small keyboard is: let it go, or let it fall */
{
    sg_button(44,164,B_HOME,LS_LINE);sg_cross(78,164,7,BK_NO);
    if(!seq.lv_arm){sg_button(158,164,B_SEL,LS_LINE);sg_drop(196,164,2,BK_GREEN);}
}
static void lv_sign(int i,int x,int y,uint16_t c)
{
    if(!i){
        if(!lv.learnt){sg_knob(x,y,15,c,(int)(plat_ms()/200u%16u),16);return;}
        for(int j=0;j<6;j++){const int h=4+j*j*15/25;cv_rect(x-17+6*j,y+9-h,4,h,j*20<seq.lv_tense?c:BK_DIM);}
    }else if(i==1)lv_glyph(seq.lv_kind,x,y,2,c);
    else if(i==2){                                         /* so many bars, then it falls */
        for(int j=0;j<1<<lv.ahead;j++)cv_rect(x-19+6*j,y-2,5,11,c);
        sg_drop(x+12,y+2,1,c);
    }else for(int j=0;j<5;j++){                            /* four beats, the last of them silent, and the one */
        const int off=j<4&&j>=4-seq.lv_rest;
        if(off)cv_rect(x-18+8*j,y+7,5,2,BK_MID);else cv_rect(x-18+8*j,j==4?y-9:y-3,5,j==4?18:12,c);
    }
}
static const char *lv_word(int i)
{
    static const char *const w[4]={"Tension","How","Drop in","Silence"};
    return w[i];
}
static const char *lv_value(int i)                         /* in words; 0: a number */
{
    static const char *const kinds[LV_KINDS]={"Rise","Dive","Roll","Stuck","Empty"},*const in[]={"1 bar","2 bars","4 bars"},*const rest[]={"None","1 beat","2 beats"};
    return !i?0:i==1?kinds[seq.lv_kind]:i==2?in[lv.ahead]:rest[seq.lv_rest];
}
static uint32_t lv_sig(void)
{
    return hash_pair((uint32_t)seq.lv_tense|(uint32_t)seq.lv_kind<<8|(uint32_t)seq.lv_arm<<16|(uint32_t)seq.lv_rest<<24,(uint32_t)lv.ahead|(uint32_t)lv.learnt<<8);
}
static uint32_t lv_live(void)                              /* what moves in it */
{
    return (uint32_t)(lv_left()+3)/4u|(lv_boom()?0x100u+(plat_ms()-lv.t)/110u:0u)<<8|(seq.lv_tense>60?(plat_ms()/60u&3u)<<24:0u);
}
