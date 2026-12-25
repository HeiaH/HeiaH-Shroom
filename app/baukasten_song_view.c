// SPDX-License-Identifier: MPL-2.0
/* Song's pictures (baukasten_song.c): the quiet parts there are, and below them the song as a tape, one round of it: a row
 * for each instrument, its holes where it is heard, low in the quiet part and high in the whole one, a light where it is. */
static void so_glyph(int kind,int x,int y,int k,uint16_t c)   /* 13 x 13 */
{
    static const uint16_t rows[SQ_N][13]={
        {0x0,0x1f0,0x60c,0x414,0x822,0x842,0x882,0x902,0xa02,0x404,0x60c,0x1f0,0x0}, /* no song */
        {0x1f1,0x603,0x806,0x9ec,0x1218,0x1231,0x1261,0x12c1,0x1982,0x1302,0x60c,0xdfa,0x1803}, /* the kick crossed out */
        {0x1801,0xc03,0x606,0x30c,0xff8,0x1871,0x1c71,0x1ed1,0x1b99,0x1b0d,0x1e07,0xffe,0x1803}, /* the drum crossed out */
        {0x0,0xe0,0x110,0x110,0x110,0xe0,0x0,0xe0e,0x1111,0x1111,0x1111,0xe0e,0x0}, /* the chords: three rings */
        {0x7,0x3f,0x1f9,0x1c1,0x101,0x101,0x101,0x107,0x10f,0x70f,0xf06,0xf00,0x600}, /* the melody: notes */
        {0x1803,0xc06,0x60c,0x318,0xffe,0x1001,0x1fff,0x1249,0x1249,0x1249,0x1249,0x1fff,0xffe} /* only the drums */
    };
    sg_bits(rows[kind],13,13,x,y,k,c);
}
static void sg_song(int x,int y,uint16_t c)                /* the module's: low, high, low, high */
{
    for(int i=0;i<4;i++){const int h=i&1?14:5;cv_rect(x-8+4*i+(i>1),y+7-h,3,h,c);}
}
static void so_row(int y)                                  /* all there are; the pink one is heard */
{
    const unsigned can=so_can();
    for(int i=0;i<SQ_N;i++){
        const int x=20+40*i,on=i==so.v[0];
        if(on)round_box(x-15,y-9,31,19,2,TU_PINK);
        so_glyph(i,x,y,1,on?BK_BLACK:can>>i&1u?BK_MID:LS_RAIL);
    }
}
/* where it is in that round, 0..n sixteenths; -1 not running */
static int so_place(void)
{
    const int bar=(int)seq_bar_six(&pats);
    if(!playing()||!seq.sg_soft||seq.sg_hold)return -1;
    const int gone=(seq.sg_part?seq.sg_soft:seq.sg_soft+seq.sg_full)-seq.sg_left;
    return clampi(gone,0,31)*bar+seq.bar16;
}
static void so_strip(int x,int y,int w,int h,int lines)
{
    const int soft=so_bars(SV_SOFT),full=so_bars(SV_FULL),all=soft+full,mid=x+clampi(w*soft/all,w/8,w*7/8),bar=(int)seq_bar_six(&pats);
    const int at=so_place(),lead=so.v[SV_LEAD],low=h/4;
    int n=0,trk[NTRK];
    for(int t=0;t<NTRK;t++)if((!pat_none(t)&&home_filled(1u<<BLACK_K[t]))||(proj.local[cur_scene()].degrees&&(proj.hm_out==t+1||proj.band.bass==t+1)))trk[n++]=t;
    if(!so.v[0]){round_box(x,y,w,h,2,BK_WELL);return;}
    for(int part=0;part<2;part++){                         /* the quiet one low, the whole one high */
        const int a=part?mid+1:x,b=part?x+w:mid-1,top=part?y:y+low,now=at>=0&&seq.sg_part!=part;
        round_box(a,top,b-a,y+h-top,2,now?LS_BED:part?LS_RAIL:LS_TAPE);
        for(int i=0,bars=part?full:soft;i<=bars;i++)       /* its bars */
            if(i&&i<bars)cv_rect(a+(b-a)*i/bars,y+h-7,1,7,LS_HOLE);
        for(int i=0;i<n&&i<8;i++){
            const int t=trk[i],y0=y+low+4+(h-low-13)*i/n,mine=so.mute>>t&1u,step=w>150?9:7;
            if(lines&&(h-low-13)/n>14&&!part)sg_role(sg_role_of(t),x-10,y0+3,15,!mine?BK_INK:LS_LIP,BK_BG);
            for(int u=a+4;u+4<b;u+=step){
                if(!part&&mine)cv_rect(u,y0+2,4,1,LS_LIP);
                else cv_rect(u,y0,4,(h-low-13)/n>5?5:3,so.kit&&!part&&is_drum(t)?(u-a)/step&1?BK_LIGHT:LS_LIP:now?TU_PINK:BK_LIGHT);
            }
        }
    }
    if(lead){                                              /* what leads over */
        const int len=clampi((mid-x)/(soft>1&&lead&2?soft/2:soft),10,mid-x);
        if(lead&2)for(int i=0;i<len;i++){const int k=i*(low+10)/len;cv_rect(mid-1-len+i,y+low-k*low/(low+10)+(low-low),1,k*low/(low+10)+2,cap_ink[3]);}
        if(lead&1)for(int i=0,u=mid-len;u<mid-2;i++,u+=i<4?5:3)cv_rect(u,y+low-1,2,lead&2?3:5,lead&2?LS_HOLE:cap_ink[3]);
    }
    if(at>=0){
        const int s=soft*bar,u=at<s?x+(mid-x)*at/s:mid+(x+w-mid)*(at-s)/(full*bar);
        cv_rect(clampi(u,x,x+w-3),y,3,h,BK_LIGHT);
    }
}
static void so_view(void)
{
    so_row(42);
    if(!so.v[0]){                                          /* only the loop: turn the blue one */
        sg_song(60,98,BK_MID);
        sg_knob(130,98,24,cap_ink[0],(int)(plat_ms()/200u%16u),16);
        return;
    }
    so_strip(22,56,212,86,1);
}
static void so_sign(int i,int x,int y,uint16_t c)          /* a knob's tile */
{
    if(!i){
        if(!so.learnt)sg_knob(x,y,15,c,(int)(plat_ms()/200u%16u),16);
        else so_glyph(so.v[0],x,y,2,c);
        return;
    }
    if(i==3){
        const int l=so.v[SV_LEAD];
        if(!l){cv_rect(x-17,y+3,15,3,c);cv_rect(x+2,y-9,15,15,c);return;}   /* at once */
        if(l&2)for(int j=0;j<34;j++)cv_rect(x-17+j,y+9-18*j/33,1,1+18*j/33,c);
        if(l&1)for(int j=0,u=-17;u<15;j++,u+=j<4?6:4)cv_rect(x+u,y+(l&2?6:-4),3,l&2?3:9,l&2?BK_BLACK:c);
        return;
    }
    const int n=so_bars(i),w=34/n<8?34/n:8,h=i==1?8:19;    /* so many bars, low ones and high ones */
    for(int j=0;j<n;j++)cv_rect(x-w*n/2+w*j,y+9-h,w>2?w-1:1,h,c);
}
static const char *so_word(int i)
{
    static const char *const w[4]={"Quiet","Quiet","Whole","Into it"};
    return i&&!so.v[0]?"-":w[i];
}
static const char *so_value(int i)
{
    static const char *const kinds[SQ_N]={"Off","No kick","No drums","Chords","Melody","Drums"},*const leads[]={"Cut","Roll","Rise","Both"},
                      *const bars[]={"1 bar","2 bars","4 bars","8 bars","16 bars"};
    return !i?kinds[so.v[0]]:i==3?leads[so.v[3]]:bars[so.v[i]];
}
static uint32_t so_sig(void)
{
    return hash_u(hash_pair((uint32_t)so.v[0]|(uint32_t)so.v[1]<<8|(uint32_t)so.v[2]<<16|(uint32_t)so.v[3]<<24,(uint32_t)so_pending()|(uint32_t)so.learnt<<1),
                  (uint32_t)so.mute|(uint32_t)so.kit<<8);
}
static uint32_t so_live(void) {const int at=so_place();return at<0?0:(uint32_t)(at/2+1);}
