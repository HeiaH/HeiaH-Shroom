// SPDX-License-Identifier: MPL-2.0
/* Song's pictures (baukasten_song.c). A part has a sign, the same one everywhere, and a height: the more is going on, the
 * higher. The page is the keys themselves: left the eight parts there are, right the song, a place each, and on top the
 * instruments that play in this one. */
/* the upper keys' middles where all of them have to fit: fanned out a little, same order, same groups */
static const uint8_t bk_fan[11]={11,31,51,75,95,119,139,159,183,203,227};
static void bk_yes_no(int y);
static void lv_glyph(int kind,int x,int y,int k,uint16_t c);
static void ls_key(int x,int y,int w,int bottom,uint16_t c);
static void ls_tab(int x,int y,int h,uint16_t c);
static void so_glyph(int kind,int x,int y,int k,uint16_t c)   /* 13 x 13: steps up, round and round, a ramp, a fall, a pause, a tune, a star, the flag */
{
    static const uint16_t rows[SK_KINDS][13]={
        {0x0,0x7,0x7,0x7,0x77,0x77,0x77,0x777,0x777,0x777,0x1fff,0x1fff,0x0},
        {0x40,0x70,0x7f8,0xf74,0xc46,0x1803,0x1803,0x1803,0xc06,0xf1e,0x7fc,0x1f0,0x0},
        {0x3,0x7,0xf,0x1f,0x3f,0x7f,0xff,0x1ff,0x3ff,0x7ff,0xfff,0x1fff,0x0},
        {0x1f0,0x1f0,0x1f0,0x1f0,0x1f0,0xffe,0x7fc,0x3f8,0x1f0,0xe0,0x40,0x1fff,0x1fff},
        {0x0,0x7bc,0x7bc,0x7bc,0x7bc,0x7bc,0x7bc,0x7bc,0x7bc,0x7bc,0x7bc,0x7bc,0x0},
        {0x0,0x78,0x7e,0x6e,0x66,0x64,0x60,0x60,0x7e0,0xfe0,0xfe0,0x7c0,0x0},
        {0x40,0x40,0xe0,0xe0,0x1fff,0xffe,0x7fc,0x3f8,0x3f8,0x7fc,0x7bc,0xe0e,0x802},
        {0x1800,0x1e67,0x199b,0x199b,0x1e67,0x1e67,0x199b,0x199b,0x1e67,0x1800,0x1800,0x1800,0x1800}
    };
    sg_bits(rows[kind&7],13,13,x,y,k,c);
}
static void sg_song(int x,int y,uint16_t c)                /* the module's: a row of parts */
{
    static const uint8_t tall[4]={5,9,14,7};
    for(int i=0;i<4;i++)cv_rect(x-8+4*i+(i>1),y+7-tall[i],3,tall[i],c);
}
/* how much is going on in it, i of w columns from its start: up to 100 */
static int so_force(int kind,int i,int w)
{
    switch(kind){
    case SK_INTRO:return 18+(i*3/w)*9;
    case SK_LOOP:return 58;
    case SK_BUILD:return 22+58*i/w;
    case SK_DROP:return 86;
    case SK_BREAK:return 28;
    case SK_INTER:return 42;
    case SK_CLIMAX:return i*4/w&1?88:100;                  /* (with teeth) */
    default:return 46-30*i/w;
    }
}
static void so_hill(int kind,int x,int y,int w,int h,uint16_t c)   /* that, standing on y */
{
    for(int i=0;i<w;i++){const int t=so_force(kind,i,w)*h/100;cv_rect(x+i,y-t,1,t,c);}
}
/* where the part is, in w columns of it; -1: it isn't on */
static int so_place(int i,int w)
{
    const int bar=(int)seq_bar_six(&pats);
    if(!playing()||!seq.sg_n||seq.sg_hold||seq.sg_try||seq.sg_at!=i)return -1;
    const int all=so_bars(so.v.p[i])*bar;
    return clampi((all-seq.sg_left*bar+seq.bar16)*w/all,0,w-1);
}
/* the whole song in a line, each part as wide as it is long, a light where it is */
static void so_sky(int x,int y,int w,int h,int signs)
{
    const int n=so_n(),cur=so_cur();
    int all=0,at=0;
    for(int i=0;i<n;i++)all+=so_bars(so.v.p[i]);
    round_box(x,y,w,h,2,BK_WELL);
    for(int i=0;i<n;i++){
        const int kind=so_kind(so.v.p[i]),a=x+3+(w-6)*at/all,b=x+3+(w-6)*(at+so_bars(so.v.p[i]))/all-1,p=so_place(i,b-a),room=signs&&b-a>14?17:0;
        at+=so_bars(so.v.p[i]);
        so_hill(kind,a,y+h-3-room,b-a,h-6-room,i==cur?TU_PINK:LS_QUIET);
        if(p>=0)cv_rect(a+p,y+3,2,h-6-room,BK_LIGHT);
        if(room)so_glyph(kind,(a+b)/2,y+h-10,1,i==cur?TU_PINK:BK_LIGHT);
    }
}
enum { SO_TOP = 66, SO_LOW = 160 };                        /* the white keys, from under the black ones to their end */
static void so_view(void)
{
    const int n=so_n(),cur=so_cur(),beat=(int)(plat_ms()/250u&1u);
    for(int i=0;i<NTRK;i++){                               /* who plays in this part: a key each takes it out, or in */
        const int x=bk_fan[i],here=n&&so_notes[0]>>i&1u,plays=here?so_plays(cur,i):0;
        ls_tab(x,33,31,!here?LS_CASE:plays?LS_HOLE:LS_PANEL);
        if(here)cv_rect(x-8,33,17,3,plays?TU_PINK:LS_LIP);
        sg_role(sg_role_of(i),x,46,15,!here?LS_RAIL:plays?BK_LIGHT:LS_QUIET,plays?LS_HOLE:LS_PANEL);
        if(here&&!plays)sg_slash(x,46,9,LS_PANEL);
    }
    for(int i=0;i<16;i++){
        const int x=15*i,in=i-8;
        if(i<8){                                           /* to choose from */
            const int down=so.held==i+1,on=down||(!so.held&&n&&so_kind(so.v.p[cur])==i);
            ls_key(x,SO_TOP,15,SO_LOW+4,on?LS_BED:LS_KEY);
            if(down)round_box(x,SO_TOP,15,SO_LOW-SO_TOP,2,TU_PINK);
            so_hill(i,x+2,138,11,62,down?LS_HOLE:on?TU_PINK:LS_LINE);
            so_glyph(i,x+7,148,1,down?LS_HOLE:BK_LIGHT);
            continue;
        }
        const int on=in==cur&&in<n;
        ls_key(x,SO_TOP,15,SO_LOW+4,on?LS_BED:in<n?LS_TAPE:LS_PANEL);
        if(so.held&&in<=n)                                 /* (where does it go?) */
            for(int j=0;j<5;j++)cv_rect(x+3+j,SO_TOP+3+j+3*beat,9-2*j,1,BK_LIGHT);
        if(in>=n){
            if(in==n)ls_hole(x+3,143,9,10,so.held&&beat?BK_LIGHT:LS_LIP);
            continue;
        }
        const so_part_t p=so.v.p[in];
        const int at=so_place(in,11);
        if(on)cv_rect(x,SO_LOW-1,15,3,TU_PINK);
        so_hill(so_kind(p),x+2,138,11,62,on?TU_PINK:LS_QUIET);
        if(at>=0)cv_rect(x+2+at,76,2,62,BK_LIGHT);
        so_glyph(so_kind(p),x+7,148,1,BK_LIGHT);
    }
    cv_rect(118,SO_TOP,3,SO_LOW+4-SO_TOP,LS_CASE);
    if(so_pending())bk_yes_no(172);
    else if(n)so_sky(4,165,232,17,0);
    if(!n)return;
    static const char *const names[SK_KINDS]={"Intro","Loop","Build","Drop","Break","Interlude","Climax","Outro"};
    const int bars=so_bars(so.v.p[cur]),w=60/bars<12?60/bars:12;   /* its name, small, and its bars */
    text_center_xs(204,37,names[so.held?so.held-1:so_kind(so.v.p[cur])],BK_INK);
    for(int i=0;i<bars&&!so.held;i++)cv_rect(204-w*bars/2+w*i,53,w>4?w-2:w-1,7,playing()&&seq.sg_at==cur&&i==bars-seq.sg_left?BK_LIGHT:TU_PINK_DIM);
}
static void so_sign(int i,int x,int y,uint16_t c)          /* a knob's tile */
{
    if(!i){                                                /* the song's line */
        const int n=so_n();
        if(!so.learnt&&!n){sg_knob(x,y,15,c,(int)(plat_ms()/200u%16u),16);return;}
        if(!n){so_glyph(SK_LOOP,x,y,1,c);return;}
        if(so.song==SN_DICE){                              /* (the dice) */
            cv_round(x-10,y-10,21,21,4,c);
            for(int j=0;j<5;j++)cv_rect(x-6+5*(j==4?1:j&1?2:0),y-6+5*(j==4?1:j>>1?2:0),3,3,LS_PANEL);
            return;
        }
        for(int j=0;j<n;j++)so_hill(so_kind(so.v.p[j]),x-22+5*j+(8-n)*5/2,y+9,4,19,c);
        return;
    }
    const so_part_t p=so.v.p[so_cur()];
    if(i==1){                                              /* who plays: the drums, the bass, chords, tunes from below; first half, second */
        sg_part_t o;
        so_real(p,&o);
        const int more=o.x&(SX_TIGHT|SX_HATS|SX_FLOOR),wide=more?12:17;   /* (and beside them how it gets tight, or what comes on top) */
        if(o.x&SX_TIGHT)lv_glyph((o.x&SX_TIGHT)-1,x+14,y,1,c);
        else if(more)sg_kit(o.x&SX_HATS?3:0,x+14,y,1,c);
        for(int h=0;h<2;h++){
            unsigned who=0;
            for(int t=0;t<NTRK;t++)if(so_hears(&o,h)>>t&1u)who|=(unsigned)so_role(t);
            for(int r=0;r<4;r++){
                const int px=x-(more?22:18)+(wide+2)*h,py=y+6-6*r;
                if(!(who>>r&1u))cv_rect(px,py+1,wide,1,LS_LIP);
                else if(!r&&o.kit[h])for(int j=0;j<3;j++)cv_rect(px+1+(wide+1)/3*j,py,wide/5,4,c);   /* (not all of the kit) */
                else cv_rect(px,py,wide,4,c);
            }
        }
        return;
    }
    if(i==3){
        const int l=so_lead(p);
        if(l==4){for(int j=0;j<4;j++)cv_rect(x-18+8*j,j<3?y-3:y+7,5,j<3?12:2,j<3?c:BK_MID);cv_rect(x+14,y-9,5,18,c);return;}   /* a beat of nothing */
        if(!l){cv_rect(x-17,y+3,15,3,c);cv_rect(x+2,y-9,15,15,c);return;}   /* at once */
        if(l&2)for(int j=0;j<34;j++)cv_rect(x-17+j,y+9-18*j/33,1,1+18*j/33,c);
        if(l&1)for(int j=0,u=-17;u<15;j++,u+=j<4?6:4)cv_rect(x+u,y+(l&2?6:-4),3,l&2?3:9,l&2?BK_BLACK:c);
        return;
    }
    const int n=so_bars(p),w=34/n<8?34/n:8;                /* so many bars */
    for(int j=0;j<n;j++)cv_rect(x-w*n/2+w*j,y-6,w>2?w-1:1,13,c);
}
static const char *so_word(int i)
{
    static const char *const w[4]={"Song","Who","Bars","Into it"};
    return w[i];
}
static const char *so_value(int i)
{
    static const char *const songs[SN_N]={"Off","Mine","Classic","Short","Club","Calm","Big","Dice"},*const leads[]={"Cut","Roll","Rise","Both","Silence"},
                      *const ways[SO_WAYS]={"1","2","3","4","5"},*const bars[]={"-","1 bar","2 bars","4 bars","8 bars","16 bars"};
    return !i?songs[so.song]:i==3?leads[so_at(3)]:i==1?so.v.p[so_cur()].own?"Mine":ways[so_at(1)]:bars[so_at(2)];
}
static uint32_t so_sig(void)
{
    uint32_t h=(uint32_t)so_pending()|(uint32_t)so.learnt<<1|(uint32_t)so.held<<2|(uint32_t)so_cur()<<6|(uint32_t)so.song<<10|(uint32_t)so_notes[0]<<16;
    for(int i=0;i<SG_PARTS;i++)h=hash_u(h,(uint32_t)so.v.p[i].what|(uint32_t)so.v.p[i].how<<8|(uint32_t)so.v.p[i].own<<16);
    return hash_u(h,(uint32_t)so_notes[1]|(uint32_t)so_notes[2]<<8);
}
static uint32_t so_live(void)                              /* what moves in it */
{
    return (playing()?1u+seq.sg_at+16u*seq.sg_left+(uint32_t)(seq.bar16/2)*1024u:0u)+(so.held?plat_ms()/250u%2u<<20:0u);
}
