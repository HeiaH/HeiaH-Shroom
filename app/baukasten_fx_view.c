// SPDX-License-Identifier: MPL-2.0
/* FX's pictures (baukasten_fx.c): the effects in a row, below them what the chosen one makes of a sound, drawn from its
 * own four values. */
static void fx_glyph(int kind,int x,int y,int scale,uint16_t c)  /* 13 x 13, its middle at x, y */
{
    static const uint16_t rows[FX_OWN][13]={
        {0x0,0x1f0,0x60c,0x414,0x822,0x842,0x882,0x902,0xa02,0x404,0x60c,0x1f0,0x0}, /* none */
        {0xe0,0x3f8,0x60c,0xc06,0x8e2,0x19f3,0x1319,0x1209,0x1249,0x12e9,0x12e9,0x1249,0x1fff}, /* room */
        {0x40,0x40,0xffe,0x802,0xb1a,0x1b1b,0x1803,0x802,0xbfa,0xaaa,0xbfa,0x802,0xffe}, /* robot */
        {0x0,0x0,0x600,0xf00,0x1f90,0x1fb9,0x1fb9,0x1f90,0xf00,0x600,0x0,0x0,0x0}, /* echo */
        {0x40,0xe0,0x1f0,0x13f9,0x13f9,0xbfa,0x13f9,0x13f9,0xbfa,0x7fc,0x7fc,0x0,0xe0}, /* shake */
        {0x802,0xc06,0x60c,0x318,0x1b0,0xe0,0x40,0xa0,0x71c,0x9b2,0x8a2,0x912,0x60c}, /* cut */
        {0x1f0,0x60c,0x802,0x8e1,0x1111,0x1249,0x1289,0x1279,0x1102,0x8cc,0xc30,0x300,0xfc}, /* swirl */
        {0x40,0xe0,0xe0,0x444,0xeee,0xeee,0x5f4,0xdf6,0x1eef,0x1eef,0xce6,0xc06,0x0}, /* choir */
        {0x40,0xc0,0xe0,0x1e0,0x5f4,0xdf6,0xffe,0x1f7f,0x1e7f,0x1e3b,0xe16,0x60c,0x1f0}  /* fire */
    };
    if(kind==FX_OWN){bg_glyph(BG_N,x,y,scale,c);return;}
    for(int r=0;r<13;r++)for(int j=0;j<13;j++)
        if(rows[kind][r]>>(12-j)&1u)cv_rect(x+scale*(j-6)-scale/2,y+scale*(r-6)-scale/2,scale,scale,c);
}
static void fx_row(int kind,int y)                         /* all there are; the pink one is heard */
{
    const int own=fx_kind(fx.was)==FX_OWN,n=FX_N+own,w=240/n;
    for(int i=0;i<n;i++){
        const int id=own?(i?i-1:FX_OWN):i,x=w*i+(240-w*n)/2+w/2,on=id==kind;
        if(on)round_box(x-12,y-9,25,19,2,TU_PINK);
        fx_glyph(id,x,y,1,on?BK_BLACK:BK_MID);
    }
}
static int fx_saw(int u) {return (u&31)<16?(u&31)-8:24-(u&31);}   /* up and down between -8 and 8, 32 round */
/* the sound in w x h: pink is the sound itself, c what the effect does to it */
static void fx_wave(int x,int y,int w,int h,uint16_t c)
{
    static const uint8_t gap[]={16,21,32,48,64};           /* the echo's, of 256 a bar */
    const uint8_t *v=fx.v;
    const int kind=fx_kind(v),H=h/2-4,m=y+h/2,mix=v[SL_MIX];
    uint8_t lv[16];
    int last=0,cross=0;                                    /* (a line goes from there to here, however steep) */
    if(kind==FX_CUT)efx_gate_levels(v[SL_K1],0,lv);
    round_box(x,y,w,h,2,BK_WELL);
    for(int i=0;i<w-12;i+=3){
        const int u=i*256/(w-12),hit=u<20?H-H*u/20:0;      /* one short sound */
        int wet=0,dry=H*3/4,at=0;
        switch(kind){
        case FX_NONE:wet=0;dry=hit;break;
        case FX_ECHO:{
            const int g=gap[fx_place(2,v[SL_K1])],n=u/g,in=u-n*g;
            int a=H*(32+mix*3/4)/127;
            for(int j=1;j<n;j++)a=a*(30+v[SL_K2]*5/6)/127;
            dry=hit;
            if(n&&in<20)wet=a-a*in/20;
            break;
        }
        case FX_ROOM:{
            const int len=30+22*fx_place(1,v[SL_X1])+v[SL_K2];
            dry=hit;
            if(u<len)wet=H*(20+mix*5/6)/127*(len-u)/len;
            break;
        }
        case FX_SHAKE:{
            const int s=(8+fx_saw(u<<v[SL_K1]>>3))*mix/16;   /* (one bar round .. 1/32) */
            dry=H-H*s*7/8/127;
            at=(fx_saw(u<<v[SL_K1]>>3)*v[SL_K3])>>8;
            wet=dry;dry=0;
            break;
        }
        case FX_CUT:{
            const int open=lv[u>>4]&&(u&15)*8<=v[SL_K3]+7;
            wet=open?H:0;dry=open?0:H*(127-mix)/127;
            break;
        }
        case FX_ROBOT:{                                    /* steps: fewer and bigger */
            const int s=2+v[SL_K1]/9,q=2+v[SL_K2]/8;
            at=fx_saw(u/s*s/2)*H/10;
            at=at/q*q;
            wet=2;dry=0;
            break;
        }
        case FX_FIRE:                                      /* flat, where it is too much */
            at=clampi(fx_saw(u/2)*H*(12+v[SL_K1]/2)/80,-H*3/4,H*3/4);
            wet=2+v[SL_K2]/16;dry=0;
            break;
        case FX_SWIRL:                                     /* two that cross */
            at=fx_saw(u/2)*H/10;
            {
                const int b=-fx_saw(u/2+u*v[SL_K3]/512)*H/10*mix/127,thick=2+v[SL_X1]/30,p=i?cross:b;
                cv_rect(x+6+i,m+(b<p?b:p)-1,3,(b<p?p-b:b-p)+thick,c);
                cross=b;
            }
            wet=0;dry=2;
            break;
        case FX_CHOIR:                                     /* the same one, a little beside itself */
            at=fx_saw(u/2)*H/14;
            for(int j=-1;j<2;j+=2)
                cv_rect(x+6+i,m+at+j*(3+v[SL_K2]*H/300+fx_saw(u*(1+v[SL_K1]/24)/4)*v[SL_K2]/160)-1,3,1+mix/40,c);
            wet=0;dry=2;
            break;
        default:wet=H*mix/127;break;
        }
        at=clampi(at,-H,H);
        if(kind==FX_ROBOT||kind==FX_FIRE||kind==FX_SWIRL||kind==FX_CHOIR){
            const int p=i?last:at,thick=wet?wet:2;
            cv_rect(x+6+i,m+(at<p?at:p)-thick/2,3,(at<p?p-at:at-p)+thick,wet?c:TU_PINK);
            last=at;
            continue;
        }
        if(wet)cv_rect(x+6+i,m+at-wet,2,2*wet,c);
        if(dry)cv_rect(x+6+i,m+at-dry,2,2*dry,TU_PINK);
    }
}
static void fx_sign(int i,int x,int y,uint16_t c)          /* a knob's tile */
{
    const uint8_t *v=fx.v;
    const int kind=fx_kind(v);
    if(!i){
        if(!fx.learnt)sg_knob(x,y,15,c,(int)(plat_ms()/200u%16u),16);
        else fx_glyph(kind,x,y,2,c);
        return;
    }
    if(!kind){tu_oval(x,y,3,3,0,BK_DIM);return;}           /* (nothing to turn yet) */
    if(i==1){                                              /* a jar: so much of it */
        const int n=v[SL_MIX]*20/127;
        cv_round(x-12,y-12,24,25,5,BK_DIM);
        cv_round(x-10,y+11-n,20,n>2?n:2,n>8?4:1,c);
        return;
    }
    const int a=v[fx_kinds[kind].a],b=v[fx_kinds[kind].b];
    if(i==2)switch(kind){
    case FX_ROOM:sg_draw(SG_SPACE,x,y,1+fx_place(1,a),4,c);break;
    case FX_ECHO:{                                         /* how far apart */
        const int g=6+3*fx_place(2,a);
        for(int j=0;j<3;j++)if(x-16+j*g<x+18)tu_oval(x-15+j*g,y,5-j,5-j,0,j?c:BK_INK);
        break;
    }
    case FX_CUT:{
        uint8_t lv[16];
        efx_gate_levels(a,0,lv);
        for(int j=0;j<16;j++)cv_rect(x-17+2*j+j/4,y+8-lv[j]/16,2,lv[j]/16+1,lv[j]?c:BK_DIM);
        break;
    }
    case FX_ROBOT:                                         /* bigger and bigger dots */
        for(int r=0,s=3+a/16;r<20;r+=s)for(int j=(r/s&1)*s;j<32;j+=2*s)
            cv_rect(x-16+j,y-10+r,j+s>32?32-j:s,r+s>20?20-r:s,c);
        break;
    case FX_FIRE:sg_draw(SG_WAVE,x,y,a,127,c);break;
    default:                                               /* how fast it goes up and down */
        for(int j=0,f=kind==FX_SHAKE?1<<fx_place(3,a):2+a/6;j<34;j++)
            cv_rect(x-17+j,y+fx_saw(j*f/2+8)-1,1,3,c);
    }else switch(kind){
    case FX_ROOM:sg_draw(SG_TAIL,x,y,b,127,c);break;
    case FX_ECHO:for(int j=0;j<5;j++)tu_oval(x-15+8*j,y,5-j*4/5,5-j*4/5,0,j*26<=b?c:BK_DIM);break;
    case FX_SHAKE:cv_rect(x-16,y+7,33,2,BK_DIM);for(int j=-1;j<2;j+=2)tu_shroom(x+j*b/12,y+8,6,j>0?c:BK_MID,TU_CREAM);break;
    case FX_CUT:for(int j=0;j<3;j++){cv_rect(x-17+12*j,y-9,11,18,BK_DIM);cv_rect(x-17+12*j,y-9,2+b*9/127,18,c);}break;
    case FX_CHOIR:sg_draw(SG_COLOR,x,y,1+(b>42)+(b>85),3,c);break;
    case FX_FIRE:sg_draw(SG_FILTER,x,y,b,127,c);break;
    case FX_ROBOT:sg_draw(SG_WAVE,x,y,b,127,c);break;
    default:sg_draw(SG_FORCE,x,y,b,127,c);
    }
}
static const char *fx_word(int i)
{
    static const char *const a[FX_OWN+1]={"-","Size","Dots","Time","Speed","Beat","Speed","Speed","Heat","A"},
                      *const b[FX_OWN+1]={"-","Tail","Grit","Again","Sides","Open","Force","Many","Bright","B"};
    return !i?"Effect":i==1?"Much":(i==2?a:b)[fx_kind(fx.v)];
}
static int fx_number(int i) {const int k=fx_kind(fx.v);return !k?0:fx.v[i==1?SL_MIX:i==2?fx_kinds[k].a:fx_kinds[k].b];}
static uint16_t fx_ink(void) {return cap_ink[bk.turned>1&&bk.turned<5?bk.turned-1:0];}
static uint32_t fx_sig(void)
{
    return hash_u(hash_pair((uint32_t)fx.v[0]|(uint32_t)fx.v[1]<<8|(uint32_t)fx.v[2]<<16|(uint32_t)fx.v[3]<<24,
                            (uint32_t)fx.v[4]|(uint32_t)fx.v[5]<<8|(uint32_t)fx.v[6]<<16|(uint32_t)bk.turned<<24),
                  fx_kind(fx.was)|fx_pending()<<8);
}
static void fx_view(void)
{
    const int kind=fx_kind(fx.v);
    fx_row(kind,42);
    if(!kind){                                             /* the plain sound: turn the blue one */
        sg_track(fx.trk,60,96,BK_MID);
        sg_knob(130,96,24,cap_ink[0],(int)(plat_ms()/200u%16u),16);
        return;
    }
    fx_wave(6,56,228,84,fx_ink());
}
