// SPDX-License-Identifier: MPL-2.0
/* ENV's and LFO's pictures (baukasten_env.c). ENV: the note's hill, each knob's part of it in the knob's colour, the key
 * under it for as long as it is down, and a light that runs along while a note sounds. LFO: what can move, in a row; below
 * them the chosen one, moving as it does in the sound, and the shape it moves in. */
static void lf_glyph(int kind,int x,int y,int scale,uint16_t c)  /* 13 x 13, its middle at x, y */
{
    static const uint16_t rows[LF_OWN][13]={
        {0x0,0x1f0,0x60c,0x414,0x822,0x842,0x882,0x902,0xa02,0x404,0x60c,0x1f0,0x0}, /* nothing */
        {0x0,0xfc0,0xfe0,0xff0,0xff8,0xffc,0xffe,0x0,0x208,0x404,0xffe,0x404,0x208}, /* the filter: open, shut */
        {0x400,0xe1e,0x1f1f,0x411,0x410,0x410,0x410,0x470,0x4f0,0x4f0,0x1f60,0xe00,0x400}, /* the note: up, down */
        {0x0,0x84,0x182,0x392,0xf89,0xf89,0xf89,0xf89,0xf89,0x392,0x182,0x84,0x0}, /* how loud */
        {0x0,0x1001,0x1001,0x10e1,0x11f1,0x11f1,0x11f1,0x10e1,0x1001,0x404,0xffe,0x404,0x0}, /* left, right */
        {0x0,0x604,0x90c,0x914,0x10a4,0x10c4,0x84,0x84,0x10c5,0x8a5,0x916,0x60c,0x4} /* the wave itself */
    };
    if(kind==LF_OWN){bg_glyph(BG_N,x,y,scale,c);return;}
    sg_bits(rows[kind],13,13,x,y,scale,c);
}
static void lf_row(int kind,int y)                         /* all there are; the pink one is heard */
{
    const int own=lf_kind(mo.was)==LF_OWN,n=LF_N+own,w=240/n;
    for(int i=0;i<n;i++){
        const int id=own?(i?i-1:LF_OWN):i,x=w*i+(240-w*n)/2+w/2,on=id==kind;
        if(on)round_box(x-15,y-9,31,19,2,TU_PINK);
        lf_glyph(id,x,y,1,on?BK_BLACK:lf_there(id)?BK_MID:LS_RAIL);
    }
}
static struct { uint32_t t; int far,level; uint8_t on,stage; } ml;   /* what sounds now, so often as an eye sees it */
static void mo_watch(void)
{
    if(bk.module!=6&&bk.module!=7){synth_mod.trk=0xFF;ml.on=0;return;}   /* (the engine writes it for these two alone) */
    mod_take();
    if(plat_ms()-ml.t<66u)return;
    ml.t=plat_ms();
    ml.on=mv.of==mo.trk;
    ml.stage=mv.ast;
    ml.level=clampi((int)(mv.alv*64.0f),0,64);
    ml.far=(int)(mv.loff*32.0f);
}
static int mo_dying(int t,int len) {return t>=len?0:(len-t)*(len-t)*64/(len*len);}   /* 64 falling to 0, fast first */
/* the hill in w x h from x, y: v are ENV's four values; each part in its colour, or all of it in c */
static void mo_hill(int x,int y,int w,int h,const uint8_t *v,uint16_t c)
{
    static const uint16_t part[4]={RGB(66,96,115),RGB(52,109,74),RGB(115,95,18),RGB(115,49,18)};
    const int a=2+v[0]*w*24/12700,d=2+v[1]*w*24/12700,s=v[2]*64/127,r=2+v[3]*w*30/12700,k=w-2-w*78/100,off=a+d+k;
    for(int i=0,was=0;i<w&&i<off+r;i++){
        const int at=i<a?0:i<a+d?1:i<off?2:3;
        const int l=!at?64*i/a:at==1?s+(64-s)*mo_dying(i-a,d)/64:at==2?s:s*mo_dying(i-off,r)/64,tall=l*h/64;
        const int top=tall>was&&i?tall:was>tall&&i?was:tall,low=tall<was&&i?tall:was<tall&&i?was:tall;
        if(!c)cv_rect(x+i,y+h-tall,1,tall,part[at]);
        cv_rect(x+i,y+h-top,1,top-low+(c?1:3),c?c:cap_ink[at]);
        was=tall;
    }
}
static void mo_shape(int x,int y,int w,int h,uint16_t c)   /* ENV's sign */
{
    static const uint8_t plain[4]={50,60,70,80};
    mo_hill(x,y,w,h,plain,c);
}
static void mo_env(int x,int y,int w,int h)                /* the whole picture */
{
    uint8_t v[4];
    const int in=w-16,high=h-28,k=in-2-in*78/100;
    memcpy(v,mo.v,4);
    if(!mo_has(2))v[2]=0;
    round_box(x,y,w,h,2,BK_WELL);
    mo_hill(x+8,y+8,in,high,v,0);
    /* the key: down until the end begins */
    const int a=2+v[0]*in*24/12700,d=2+v[1]*in*24/12700,r=2+v[3]*in*30/12700,off=a+d+k,ky=y+h-14;
    cv_rect(x+8,ky+3,in,2,LS_RAIL);
    cv_round(x+8,ky,off,8,2,TU_PINK);
    cv_rect(x+8+off,y+8,1,high+4,LS_LIP);
    if(!ml.on||!ml.stage)return;                           /* the note that sounds now */
    const int l=ml.level,s=v[2]*64/127;
    int at=0;
    if(ml.stage==1)at=a*l/64;
    else if(ml.stage==2){while(at<d&&s+(64-s)*mo_dying(at,d)/64>l)at++;at+=a;}
    else if(ml.stage==3)at=a+d+k/2;
    else{while(at<r&&s*mo_dying(at,r)/64>l)at++;at+=off;}
    tu_oval(x+8+at,y+8+high-l*high/64,5,5,0,BK_LIGHT);
}
static int lf_curve(int form,int u)                        /* one round is 64: -32..32 */
{
    static const int8_t dice[8]={12,-26,30,-6,-31,20,3,-18};
    const int t=u&63;
    switch(form){
    case 0:{const int j=t&31,b=j*(32-j)/8;return t<32?b:-b;}   /* (round) */
    case 1:return t<32?32:-32;
    case 2:return t-32;
    case 3:return 32-t;
    default:return dice[u>>6&7];
    }
}
static void lf_wave(int x,int y,int w,int h,uint16_t c)
{
    const int kind=lf_kind(mo.v),far=mo_at(1),top=clampi(mo_top(1),1,63),H=h/2-8,m=y+h/2;
    round_box(x,y,w,h,2,BK_WELL);
    if(!kind)return;
    const int room=w>150?54:0,live=ml.on?clampi(ml.far*63/(127*top),-32,32):0;
    if(room){                                              /* the thing itself: up and down, or from side to side */
        const int side=kind==LF_SIDES,px=x+26+(side?live*14/32:0),py=m-(side?0:live*(H-10)/32);
        if(side)cv_rect(x+6,m-1,41,2,LS_LIP);else cv_rect(x+26,y+6,2,h-12,LS_LIP);
        round_box(px-15,py-15,31,31,3,BK_WELL);
        lf_glyph(kind,px,py,2,TU_PINK);
    }
    if(kind==LF_OWN)return;
    const int form=lf_form(),n=form==4&&lf_speed()<2?4:1<<lf_speed(),per=clampi((w-room-10)/n,3,240),wide=clampi(per*n,1,w-room-10);   /* one bar: so many rounds */
    cv_rect(x+room+5,m,wide,1,LS_LIP);
    for(int i=0,was=0;i<wide;i++){
        const int at=m-lf_curve(form,i*64/per)*far*H/(32*top),p=i?was:at;
        cv_rect(x+room+5+i,(at<p?at:p)-1,1,(at<p?p-at:at-p)+3,c);
        was=at;
    }
}
static void mo_sign(int i,int x,int y,uint16_t c)          /* a knob's tile */
{
    if(!mo_lfo()){
        const int q=clampi(mo.v[i]*28/en_tops[i],0,28);
        if(!mo_has(i)){tu_oval(x,y,3,3,0,BK_DIM);return;}
        switch(i){
        case 0:for(int j=0;j<34;j++)cv_rect(x-17+j,y+9-(j<=q?1+18*j/(q+1):19),1,j<=q?1+18*j/(q+1):19,c);break;   /* a wall, a slope */
        case 1:for(int j=0;j<34;j++){                      /* down at once, or little by little */
            const int t=2+19*mo_dying(j,4+q)/64;
            cv_rect(x-17+j,y+11-t,1,t,j<4+q?c:BK_DIM);
        }break;
        case 2:cv_rect(x-17,y-9,34,19,BK_DIM);cv_rect(x-17,y+9-q*17/28,34,1+q*17/28,c);break;   /* so full while the key is down */
        default:sg_draw(SG_TAIL,x,y,mo.v[3],en_tops[3],c);
        }
        return;
    }
    const int kind=lf_kind(mo.v);
    if(!i){
        if(!mo.learnt)sg_knob(x,y,15,c,(int)(plat_ms()/200u%16u),16);
        else lf_glyph(kind,x,y,2,c);
        return;
    }
    if(!mo_has(i)){tu_oval(x,y,3,3,0,BK_DIM);return;}
    if(i==1){                                              /* it swings so far from the middle */
        const int q=clampi(mo_at(1)*15/mo_top(1),0,15);
        for(int j=-1;j<2;j++)tu_oval(x+j*q,y,j?4:5,j?4:5,0,j?c:q>5?BK_DIM:c);
        cv_rect(x-19,y+8,39,2,BK_DIM);cv_rect(x-q-3,y+8,2*q+7,2,c);
    }else if(i==2){                                        /* closer and closer, as ARP's */
        const int n=1<<lf_speed()>16?17:(1<<lf_speed());
        for(int j=0;j<n;j++)cv_rect(x-17+34*j/n,y-9,34/n>8?34/n-3:34/n>2?34/n-1:1,18,c);
    }else if(lf_form()==4)ar_glyph(AR_DICE,x,y,1,c);
    else for(int j=0,was=0;j<33;j++){
        const int at=y-lf_curve(lf_form(),j*2)*9/32,p=j?was:at;
        cv_rect(x-16+j,(at<p?at:p)-1,1,(at<p?p-at:at-p)+3,c);
        was=at;
    }
}
static const char *mo_word(int i)
{
    static const char *const w[2][4]={{"Start","Fall","Hold","Release"},{"Moves","How far","Speed","Shape"}};
    return !mo_has(i)?"-":w[mo_lfo()][i];
}
static const char *mo_value(int i)                         /* in words; 0: a number */
{
    static const char *const kinds[LF_OWN+1]={"Off","Filter","Pitch","Loud","Sides","Wave","Mine"},
                      *const speed[]={"1 bar","1/2","1/4","1/8","1/16","1/32"},*const form[]={"Round","On/off","Up","Down","Dice"};
    if(!mo_lfo())return 0;
    if(!i)return kinds[lf_kind(mo.v)];
    if(!mo_has(i))return "-";
    return i==2?(mo.v[MV_SPEED]>7?"Free":!mo.v[MV_SPEED]?"2 bars":speed[lf_speed()]):i==3?form[lf_form()]:0;
}
static uint16_t mo_ink(void) {return cap_ink[bk.turned>1&&bk.turned<5?bk.turned-1:0];}
static uint32_t mo_sig(void)
{
    return hash_u(hash_pair((uint32_t)mo.v[0]|(uint32_t)mo.v[1]<<8|(uint32_t)mo.v[2]<<16|(uint32_t)mo.v[3]<<24,
                            (uint32_t)mo.v[4]|(uint32_t)mo.v[5]<<8|(uint32_t)bk.turned<<16|(uint32_t)bk.module<<24),
                  (uint32_t)mo.was[0]|(uint32_t)mo_pending()<<8);
}
static uint32_t mo_live(void)                              /* what moves in the picture, as far as it is seen */
{
    if(!ml.on)return 0;
    return mo_lfo()?(uint32_t)(ml.far/32):ml.stage?(uint32_t)ml.stage<<8|(uint32_t)ml.level:0;
}
static void mo_view(void)
{
    if(!mo_lfo()){mo_env(6,34,228,108);return;}
    const int kind=lf_kind(mo.v);
    lf_row(kind,42);
    if(!kind){                                             /* it stays as it is: turn the blue one */
        sg_track(mo.trk,60,96,BK_MID);
        sg_knob(130,96,24,cap_ink[0],(int)(plat_ms()/200u%16u),16);
        return;
    }
    lf_wave(6,56,228,84,mo_ink());
}
