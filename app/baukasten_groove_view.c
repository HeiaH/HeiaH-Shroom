// SPDX-License-Identifier: MPL-2.0
/* Groove's pictures (baukasten_groove.c): eight rhythms in a row, below them the beat itself as the drum grid draws it. */
static void bg_glyph(int i,int x,int y,int scale,uint16_t c)     /* 13 x 13, its middle at x, y; BG_N: one's own hand */
{
    static const uint16_t rows[BG_N+1][13]={
        {0x40,0xe0,0x1b0,0x318,0x60c,0xc06,0x1fff,0x802,0x9c2,0x95a,0x95a,0x942,0xffe},                /* a house */
        {0x40,0x40,0x1f0,0x6ac,0x4a4,0xffe,0x912,0x912,0xffe,0x4a4,0x6ac,0x1f0,0x0},                   /* the ball */
        {0x1c,0x38,0x70,0xe0,0x1c0,0x3fc,0x7f8,0x70,0xe0,0x1c0,0x380,0x300,0x200},                     /* lightning */
        {0x0,0x0,0x1001,0x1803,0x1fff,0x1fbf,0x17af,0x17af,0x1fbf,0xf1e,0x0,0x0,0x0},                  /* sunglasses */
        {0x3f8,0x208,0x208,0x1fff,0x1001,0x160d,0x1953,0x1913,0x164d,0x1001,0x1fff,0x0,0x0},           /* a boombox */
        {0x0,0x40,0xe0,0x1041,0x18e3,0x1ce7,0x1eef,0x1fff,0x1fff,0xffe,0x0,0xffe,0x0},                 /* a crown */
        {0x71c,0xfbe,0x19f3,0x13b9,0x6cc,0x4c4,0xc0,0x180,0x180,0x180,0x300,0xff8,0x1fff},             /* a palm */
        {0x1f1f,0x1131,0x1191,0x10d9,0x1049,0x10d9,0x11b1,0x1321,0x1131,0x1199,0x1089,0x1f9f,0x0},     /* in two */
        {0x40,0x150,0x150,0x150,0x154,0x554,0x5fc,0x7fc,0x7fc,0x3fc,0x3f8,0x1f8,0x1f0}
    };
    for(int r=0;r<13;r++)for(int j=0;j<13;j++)
        if(rows[i][r]>>(12-j)&1u)cv_rect(x+scale*(j-6)-scale/2,y+scale*(r-6)-scale/2,scale,scale,c);
}
static void bg_icon(int x,int y,uint16_t c)                /* the module's: three rows of a beat */
{
    static const uint8_t on[3]={0x5,0xf,0xa};
    for(int r=0;r<3;r++)for(int i=0;i<4;i++){
        if(on[r]>>i&1u)cv_rect(x-7+4*i,y-6+5*r,3,4,c);
        else cv_rect(x-6+4*i,y-5+5*r,1,1,c);
    }
}
static void bg_sign(int i,int x,int y,uint16_t c)          /* a knob's tile */
{
    const bg_set_t *s=&bg.set;
    if(!i){
        if(!bg.learnt)sg_knob(x,y,15,c,(int)(plat_ms()/200u%16u),16);
        else bg_glyph(s->rhythm<0?BG_N:s->rhythm,x,y,2,c);
    }else if(i==1){                                        /* few, or many */
        for(int j=0;j<15;j++)
            cv_round(x-17+7*(j%5),y+5-8*(j/5),6,7,1,s->rhythm>=0&&j<3*(s->more+1)?c:BK_DIM);
    }else if(i==2)sg_draw(SG_SWING,x,y,s->swing,BG_SWING,c);
    else for(int j=0;j<4;j++){                             /* four bars; one with a fill jumps up */
        const int on=s->fill==3||(s->fill==2&&(j&1))||(s->fill==1&&j==3);
        cv_round(x-18+9*j,on?y-10:y+2,8,on?20:8,2,on?c:BK_DIM);
        if(on)cv_linef(x-16+9*j,y+6,x-13+9*j,y-6,BK_BLACK,1.5f);
    }
}
static int bg_bar_shown(int *step)                         /* 1: the bar with the fill; step: 0..15, -1 none */
{
    const bg_set_t *s=&bg.set;
    if(playing()){
        *step=eng_step[0]&15;
        if(seq.rh_play==&bg_plan)return s->fill&&((seq.t[0].nstep+bg_plan.phase[0]-(seq.t[0].nstep?1u:0u))&(bg_plan.len-1u))/16u==(unsigned)bg_bars[s->fill]-1u;
        return s->fill&&eng_step[0]/16==bg_bars[s->fill]-1;
    }
    *step=bg.aud?bg.at-1:-1;
    return s->fill==3||(bg.aud&&bg.tail);
}
enum { BG_LINES=6 };
static void bg_view(void)
{
    const bg_set_t *s=&bg.set;
    const int own=bg.was.rhythm==BG_OWN,n=BG_N+own,w=240/n;
    for(int i=0;i<n;i++){                                  /* all there are; the pink one plays */
        const int id=i-own,x=w*i+w/2,on=id==s->rhythm;
        if(on)round_box(x-12,33,25,19,2,TU_PINK);
        bg_glyph(id<0?BG_N:id,x,42,1,on?BK_BLACK:BK_MID);
    }
    int now;
    const int fill=bg_bar_shown(&now),kind=s->rhythm<0?1:bg_styles[s->rhythm].fill;
    unsigned used=0;
    step_t st[16];
    for(int i=0;i<16;i++){st[i]=bg_step(s,i,fill,bg_pat());if(s->rhythm<0)used|=kit_mask(&st[i]);}
    if(s->rhythm>=0){                                      /* (a line stays its sound's, however few there are) */
        for(int k=0;k<BG_LAYERS;k++)if(bg_styles[s->rhythm].layer[k].hits)used|=1u<<bg_styles[s->rhythm].layer[k].sound;
        for(int k=0;k<3;k++)used|=1u<<bg_fills[kind].layer[k].sound;
    }
    for(int r=0;r<BG_LINES&&used;r++,used&=used-1){
        const int d=__builtin_ctz(used),y=54+15*r;
        sg_kit(d,9,y+6,1,BK_MID);
        for(int i=0;i<16;i++){
            const int hit=kit_mask(&st[i])>>d&1u,x=20+13*i+i/4*4,extra=fill&&i>=bg_fills[kind].at;
            if(i==now&&!r)cv_round(x,54,11,15*BG_LINES,1,BK_INK);
            if(hit){cv_round(x,y,11,13,1,extra?cap_ink[3]:TU_PINK);if(i==now)cv_frame(x,y,11,13,1,LS_HOLE,extra?cap_ink[3]:TU_PINK);}
            else if(i==now)cv_rect(x+4,y+5,3,3,LS_HOLE);
            else ls_hole(x,y+1,11,11,LS_LIP);
        }
    }
}
