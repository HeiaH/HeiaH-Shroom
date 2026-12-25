// SPDX-License-Identifier: MPL-2.0
/* REC's picture: the whole tape, a field for every bar with the colour of its chord on top. One sees before the first note
 * how long it is, while playing how much is left, and when it goes round and the next notes come on top. */
static void ta_sign(int i,int x,int y,uint16_t c)          /* K1 the grid, K2 the pull, K3 the bars */
{
    if(!i){                                                /* a beat, cut in so many; or notes wherever they fall */
        static const uint8_t cut[TA_GRIDS]={0,1,2,3,4,6};
        static const int8_t any[5][2]={{-15,3},{-9,-4},{0,2},{4,-5},{14,1}};
        const int n=cut[ta_grid()];
        for(int j=0;j<n;j++)cv_round(x-17+36*j/n,y-9,36/n-2,18,1,j?c:BK_INK);
        for(int j=0;j<5&&!n;j++)cv_round(x+any[j][0]-2,y+any[j][1]-2,5,5,1,c);
    }else if(i==1){                                        /* notes beside their lines, or on them */
        static const int8_t off[3]={5,-5,4};
        for(int j=0;j<3;j++){
            const int at=x-13+13*j;
            cv_rect(at,y-10,1,21,BK_MID);
            cv_round(at-3+off[j]*(100-ta_pull())/100,y-8+6*j,7,5,1,c);
        }
    }else{
        const int n=clampi(ta_long(sel_trk(),cur_pat(sel_trk())),1,16),cols=n>8?8:n,w=36/cols;
        for(int j=0;j<n;j++)cv_round(x-w*cols/2+w*(j%8),y-(n>8?9:6)+10*(j/8),w-1,n>8?8:12,1,c);
    }
}
static void ta_name(int bar,int x,int y,int w)             /* the chord a bar begins with */
{
    const hm_block_t b=ta_chords();
    int n=0,at=-1,want=0;
    char a[16];
    for(int i=0;i<8;i++)n+=(b.degrees>>4*i&15u)!=0;
    if(!n)return;
    want=bar*(int)seq_bar_six(&pats)/ta_six(b)%n;
    while(want>=0&&++at<8)if(b.degrees>>4*at&15u)want--;
    hm_block_t plain=b;plain.color=1;
    const uint8_t ch=hm_chord(plain,(unsigned)at);
    a[0]=0;
    s_cat(s_cat(a,NOTE_NAME[ch&15]),(ch>>4)==13?"o":ui_label(hm_suffix,ch>>4));
    bk_fit_xs(x,y,a,w,LS_HOLE);
}
static void ta_view(void)
{
    const int t=sel_trk(),kit=is_drum(t);
    const tpat_t *tp=tpat(t);
    const hm_block_t chords=ta_chords();
    const int per=ta_per(tp)?ta_per(tp):16,bars=(tp_len(tp)+per-1)/per,round=ta_round(chords);
    const int all=!kit&&round>bars?round:bars,cols=all<=4?all:all<=8?(all+1)/2:8,rows=(all+cols-1)/cols;
    const int wide=(236+3)/cols,tall=rows>1?46:95;
    const int wait=seq.rec_wait,at=playing()&&!wait?eng_step[t]:0,now=at/per,beat=playing()&&!wait?seq.bar16/4&3:-1;
    const int blink=plat_ms()/250u&1u;
    int lo=127,hi=0;
    char a[12];
    for(int i=0;i<tp_len(tp);i++){
        const step_t *s=ui_step(tp,i);
        for(int j=0;j<SN&&!kit&&s->note[j];j++){if(s->note[j]<lo)lo=s->note[j];if(s->note[j]>hi)hi=s->note[j];}
    }
    if(kit)lo=1,hi=NDRUM;
    else if(hi-lo<7)hi=lo+7;
    /* the line above: bar so many of so many, the beat, and how often it went round */
    num_s((uint32_t)bars,s_cat(num_s((uint32_t)now+1u,a),"/"));
    cv_text(5,31,&FONT_B,a,BK_INK);
    for(int i=0;i<4;i++)sg_beat(92+20*i,39,i,i==beat,i?4:5);
    if(ta.turn){                                           /* on top of what there is */
        for(int i=2;i>=0;i--){cv_round(196+5*i,42-5*i,24,5,1,LS_CASE);cv_round(196+5*i,41-5*i,24,5,1,i?LS_QUIET:TU_PINK);}
    }
    for(int i=0;i<all;i++){
        const int x=2+wide*(i%cols),y=50+49*(i/cols),w=wide-3,in=i<bars,on=in&&i==now,deg=round?ta_degree(chords,i):0;
        const int top=y+(round?rows>1?9:15:4),end=y+tall-3;
        if(on)round_box(x-1,y-1,w+2,tall+2,3,wait&&!blink?LS_BED:TU_PINK);
        round_box(x,y,w,tall,2,on?LS_BED:in?i&1?LS_RAIL:LS_TAPE:LS_PANEL);
        if(round){
            const int h=in?rows>1?7:13:3;
            cv_rect(x+2,y+2,w-4,h,bk_degree[deg]);
            if(in&&rows==1&&w>24)ta_name(i,x+w/2,y+2,w-6);
        }else ls_feed(x+3,y+2,w-6);
        if(!in){                                           /* chords go on, the tape doesn't: K3 makes it longer */
            if(i==bars&&rows==1)sg_knob(x+w/2,y+55,w>50?17:13,cap_ink[2],(int)(plat_ms()/200u%16u),16);
            continue;
        }
        for(int j=1;j<4;j++)cv_rect(x+w*j/4,top,1,end-top,on?TU_PINK_DIM:LS_KEY);   /* its beats */
        const int g=ta_grids[ta_grid()];
        for(int j=0;g&&on&&j*g<(int)seq_bar_six(&pats)*48;j++)cv_rect(x+w*j*g/((int)seq_bar_six(&pats)*48),end-3,1,3,BK_LIGHT);
        if(on&&!wait&&playing())cv_rect(x+w*(at%per)/per,top,3,end-top,BK_LIGHT);
        for(int k=0;k<per&&i*per+k<tp_len(tp);k++){
            const step_t *s=ui_step(tp,i*per+k);
            if(step_empty(s))continue;
            const int from=x+clampi(w*(24*k+s->nudge)/(24*per),0,w-3);
            const int len=clampi(w*step_len_q(s->len?s->len:2)/(4*per),3,x+w-from);
            for(int j=0;j<(kit?NDRUM:SN);j++){
                if(kit?!kit_has(s,j+1):!s->note[j])continue;
                const int n=kit?j+1:s->note[j],high=rows>1?4:7,py=end-4-high-(end-8-high-top)*(n-lo)/(hi-lo);
                cv_rect(from,py,len,high,on?BK_LIGHT:TU_PINK);
            }
        }
    }
    if(wait){                                              /* it starts with the first key */
        tu_oval(2+(wide-3)/2,96,9,9,0,blink?BK_RED:RGB(132,33,41));
        tu_hand(2+(wide-3)/2+(wide>60?14:8),104+(blink?0:7));
    }
}
static void ta_ask_view(void)                              /* one bar again and again, or a tape as long as the chords */
{
    const hm_block_t b=ta_chords();
    const int n=clampi(ta_round(b),1,16);
    for(int k=0;k<2;k++){
        const int x=k?124:4;
        for(int i=0;i<n;i++){
            const int l=x+112*i/n,w=112/n-(n>8?1:2);
            cv_rect(l,34,w,14,bk_degree[ta_degree(b,i)]);
            if(k||!i)round_box(l,52,k?w+(i<n-1?2:0):w,46,2,k?LS_BED:LS_TAPE);
            for(int j=0;j<2;j++)if(k||!i)cv_round(l+2+(w-4)*j/2,84-(k?(i*7+j*4)%27:j*8),w/2>8?w/2-3:3,8,1,k?TU_PINK:BK_LIGHT);
        }
        if(!k){                                            /* round and round */
            const int e=x+112/n+6;
            sg_back(e+8,76,-1,BK_NO);
            for(int i=0;i<3;i++)cv_round(e+24+18*i,72,12,8,1,LS_RAIL);
        }
    }
}
