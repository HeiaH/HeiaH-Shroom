// SPDX-License-Identifier: MPL-2.0
/* ARP's pictures (baukasten_arp.c): the shapes in a row, below them one bar of the notes as they come: how close, how
 * high, how long. */
static void ar_glyph(int kind,int x,int y,int scale,uint16_t c)   /* 13 x 13, its middle at x, y */
{
    static const uint16_t rows[AR_OWN][13]={
        {0x0,0x1f0,0x60c,0x414,0x822,0x842,0x882,0x902,0xa02,0x404,0x60c,0x1f0,0x0}, /* none */
        {0x0,0xf,0xf,0x0,0x78,0x78,0x0,0x3c0,0x3c0,0x0,0x1e00,0x1e00,0x0},           /* up */
        {0x0,0x1e00,0x1e00,0x0,0x3c0,0x3c0,0x0,0x78,0x78,0x0,0xf,0xf,0x0},           /* down */
        {0x0,0xe0,0xe0,0x0,0x71c,0x71c,0x0,0x0,0x1c07,0x1c07,0x0,0x0,0x0},           /* there and back */
        {0xffe,0x1fff,0x19f3,0x19f3,0x1fff,0x1fbf,0x1f1f,0x1fbf,0x1fff,0x19f3,0x19f3,0x1fff,0xffe}, /* the dice */
        {0x6,0xe,0x1c,0x38,0x3f0,0x7e0,0xfe0,0x1ef8,0x1c78,0x1ef0,0x1ff0,0xfe0,0x7c0} /* a guitar */
    };
    if(kind==AR_OWN){bg_glyph(BG_N,x,y,scale,c);return;}
    for(int r=0;r<13;r++)for(int j=0;j<13;j++)
        if(rows[kind][r]>>(12-j)&1u)cv_rect(x+scale*(j-6)-scale/2,y+scale*(r-6)-scale/2,scale,scale,c);
}
static void ar_row(int kind,int y)                         /* all there are; the pink one is heard */
{
    const int own=ar_kind(ar.was)==AR_OWN,n=AR_N+own,w=240/n;
    for(int i=0;i<n;i++){
        const int id=own?(i?i-1:AR_OWN):i,x=w*i+w/2,on=id==kind;
        if(on)round_box(x-15,y-9,31,19,2,TU_PINK);
        ar_glyph(id,x,y,1,on?BK_BLACK:BK_MID);
    }
}
static int ar_step(int kind,int j,int total)               /* where the j-th note stands, 0 the lowest */
{
    static const uint8_t dice[]={4,1,9,6,2,11,0,7,3,10,5,8};
    if(kind==AR_DICE)return dice[j%12]*total/12;
    if(kind==AR_HILL){
        const int n=2*total-2,k=j%n;
        return k<total?k:n-k;
    }
    return kind==AR_DOWN?total-1-j%total:j%total;
}
static void ar_wave(int x,int y,int w,int h,uint16_t c)
{
    const int kind=ar_kind(ar.v),W=w-12;
    round_box(x,y,w,h,2,BK_WELL);
    if(kind==AR_STRUM){                                    /* four strings, struck one after the other */
        const int gap=1+ar.v[AV_SPEED]*W/63/18,way=ar.v[AV_PAT];
        for(int b=0;b<2;b++)for(int i=0;i<4;i++){
            const int up=way==0||(way==2&&!b)||(way==3&&b),at=(up?i:3-i)*gap,x0=x+6+b*W/2+at;
            cv_round(x0,y+h-14-i*(h-20)/4,W/2-8-at,6,3,at?c:TU_PINK);
        }
        return;
    }
    if(!kind||kind==AR_OWN){cv_round(x+6,y+h/2-3,W,6,3,TU_PINK);return;}
    const int n=ar_bar[ar_speed()],total=3*clampi(ar.v[AV_RANGE],1,4);
    for(int j=0;j<n;j++){
        const int x0=W*j/n,cell=W*(j+1)/n-x0,at=ar_step(kind,j,total),len=cell*ar.v[AV_GATE]/127;
        cv_round(x+6+x0,y+h-10-at*(h-16)/12,len<2?2:len,5,len>4?2:0,at%3?c:TU_PINK);
    }
}
static void ar_sign(int i,int x,int y,uint16_t c)          /* a knob's tile */
{
    const int kind=ar_kind(ar.v);
    if(!i){
        if(!ar.learnt)sg_knob(x,y,15,c,(int)(plat_ms()/200u%16u),16);
        else ar_glyph(kind,x,y,2,c);
        return;
    }
    if(!ar_has(i)||!kind){tu_oval(x,y,3,3,0,BK_DIM);return;}   /* (nothing to turn) */
    if(kind==AR_STRUM){
        if(i==1)for(int j=0;j<4;j++)cv_rect(x-15+j*(1+ar.v[AV_SPEED]*8/63),y+8-6*j,15,3,c);
        else if(ar.v[AV_PAT]==3)ar_glyph(AR_DICE,x,y,1,c);
        else{
            if(ar.v[AV_PAT]!=1)sg_arrow(x-(ar.v[AV_PAT]?9:0),y,-1,c);
            if(ar.v[AV_PAT])sg_arrow(x+(ar.v[AV_PAT]==2?9:0),y,1,c);
        }
    }else if(i==1){                                        /* closer and closer */
        const int n=2+ar_speed();
        for(int j=0;j<n;j++)cv_rect(x-17+34*j/n,y-9,34/n>8?6:34/n-2,18,c);
    }else if(i==2)for(int j=0;j<4;j++)                     /* so many flights of stairs */
        cv_rect(x-17+9*j,y+9-5*j,8,3+5*j,j<ar.v[AV_RANGE]?c:BK_DIM);
    else for(int j=0;j<3;j++){
        cv_rect(x-17+12*j,y-2,11,5,BK_DIM);
        cv_rect(x-17+12*j,y-2,2+9*ar.v[AV_GATE]/127,5,c);
    }
}
static const char *ar_word(int i)
{
    static const char *const w[4]={"Shape","Speed","High","Long"};
    return ar_kind(ar.v)==AR_STRUM&&i>1?i==2?"Way":"-":w[i];
}
static const char *ar_value(int i)                         /* in words; 0: ar_number */
{
    static const char *const kinds[AR_OWN+1]={"Off","Up","Down","Hill","Dice","Strum","Mine"},
                      *const speed[]={"1/4","1/8","1/8 T","1/16","1/16 T","1/32"},*const way[]={"Up","Down","Both","Dice"};
    const int kind=ar_kind(ar.v);
    if(!i)return kinds[kind];
    if(!kind||!ar_has(i))return "-";
    if(kind==AR_STRUM)return i==2?way[ar.v[AV_PAT]&3]:0;
    return i==1?speed[ar_speed()]:0;
}
static int ar_number(int i) {return i==1?63-ar.v[AV_SPEED]:i==2?ar.v[AV_RANGE]:ar.v[AV_GATE];}
static uint16_t ar_ink(void) {return cap_ink[bk.turned>1&&bk.turned<5?bk.turned-1:0];}
static uint32_t ar_sig(void)
{
    return hash_u(hash_pair((uint32_t)ar.v[0]|(uint32_t)ar.v[1]<<8|(uint32_t)ar.v[2]<<16|(uint32_t)ar.v[3]<<24,
                            (uint32_t)ar.v[AV_GATE]|(uint32_t)ar.v[AV_GRIP]<<8|(uint32_t)bk.turned<<16),
                  ar_kind(ar.was)|ar_pending()<<8);
}
static void ar_view(void)
{
    const int kind=ar_kind(ar.v);
    ar_row(kind,42);
    if(!kind){                                             /* plain keys: turn the blue one */
        sg_track(ar.trk,60,96,BK_MID);
        sg_knob(130,96,24,cap_ink[0],(int)(plat_ms()/200u%16u),16);
        return;
    }
    ar_wave(6,56,228,84,ar_ink());
}
