// SPDX-License-Identifier: MPL-2.0
/* Melody's pictures (baukasten_melody.c): what one played is cream, what MYCEL adds is lilac, and one sees on one tape how
 * it goes on under the chords. */
static void ml_glyph(int kind,int x,int y,int k,uint16_t c,uint16_t mine)   /* 13 x 13: two notes, and the two after them */
{
    static const int8_t to[ML_DICE][2]={{0,0},{3,0},{10,7},{4,7},{7,4}};
    if(kind==ML_NONE||kind==ML_DICE){ar_glyph(kind?AR_DICE:AR_NONE,x,y,k,c);return;}
    for(int i=0;i<4;i++){
        const int row=i<2?7-3*i:to[kind][i-2],small=kind==ML_ECHO&&i>1;
        cv_rect(x+k*(i*3+(i>1)-6)+small*k/2,y+k*(row-6)+small*k/2,small?2*k:3*k,small?2*k:3*k,i<2?mine:c);
    }
}
static void ml_icon(int x,int y,int k,uint16_t plus,uint16_t note)   /* the module's: a tune, and more of it (stairs would be ARP) */
{
    static const uint16_t rows[2][13]={
        {0x300,0x380,0x3c0,0x360,0x320,0x300,0x300,0x300,0xf00,0x1f00,0x1f00,0xe00,0x0},
        {0x0,0x0,0x0,0x0,0x0,0xc,0xc,0x3f,0x3f,0xc,0xc,0x0,0x0}
    };
    sg_bits(rows[0],13,13,x,y,k,note);sg_bits(rows[1],13,13,x,y,k,plus);
}
static void ml_row(int kind,int y)                         /* all there are; the pink one is heard */
{
    const int w=240/ML_N;
    for(int i=0;i<ML_N;i++){
        const int x=w*i+w/2,on=i==kind;
        if(on)round_box(x-15,y-10,31,20,2,TU_PINK);
        ml_glyph(i,x,y,1,on?BK_BLACK:BK_MID,on?BK_BLACK:LS_LIP);
    }
}
static int ml_new(int bar) {return mel.kind&&bar>=mel.own&&bar/mel.own&1;}
static void ml_tape(int x,int y,int w,int h)               /* all its bars, the chords on top */
{
    const tpat_t *tp=ml_tp();
    const hm_block_t chords=ta_chords();
    const int per=mel.per?mel.per:16,n=clampi(tp_len(tp)/per,1,16),round=ta_round(chords),top=round?8:2;
    const int at=playing()?eng_step[mel.trk]:mel.aud?mel.at-1:-1;
    int lo=127,hi=0;
    for(int i=0;i<n*per;i++){
        const step_t *s=ui_step(tp,i);
        for(int j=0;j<SN&&s->note[j];j++){if(s->note[j]<lo)lo=s->note[j];if(s->note[j]>hi)hi=s->note[j];}
    }
    if(hi-lo<7)hi=lo+7;
    for(int b=0;b<n;b++){
        const int l=x+w*b/n,wide=x+w*(b+1)/n-l-(n>8?1:2),fresh=ml_new(b),on=at>=0&&at/per==b;
        if(round)cv_rect(l,y,wide,5,bk_degree[ta_degree(chords,b)]);
        round_box(l,y+top,wide,h-top,2,fresh?LS_BED:on?LS_RAIL:LS_TAPE);
        if(on)cv_rect(l+(wide-3)*(at%per)/per,y+top,3,h-top,BK_LIGHT);
        for(int i=0;i<per;i++){
            const step_t *s=ui_step(tp,b*per+i);
            if(step_empty(s))continue;
            const int from=l+wide*i/per,len=clampi(wide*step_len_q(s->len?s->len:2)/(4*per),n>8?2:4,x+w-from),high=h>60?7:4;
            for(int j=0;j<SN&&s->note[j];j++)
                cv_round(from,y+h-3-high-(h-top-6-high)*(s->note[j]-lo)/(hi-lo),len,high,1,
                         on&&at%per==i?LS_LINE:fresh?TU_PINK:BK_LIGHT);
        }
    }
}
static void ml_sign(int i,int x,int y,uint16_t c)          /* a knob's tile */
{
    if(!i){
        if(!mel.learnt)sg_knob(x,y,15,c,(int)(plat_ms()/200u%16u),16);
        else ml_glyph(mel.kind,x,y,2,c,BK_LIGHT);
    }else if(i==1){                                        /* its bars, mine and the new ones */
        const int n=mel.total,cols=n>8?8:n,w=36/cols;
        for(int j=0;j<n;j++)cv_round(x-w*cols/2+w*(j%8),y-(n>8?9:6)+10*(j/8),w-1,n>8?8:12,1,ml_new(j)?c:BK_LIGHT);
    }else if(i==2){                                        /* the end of it, half, all */
        const int w=mel.part>1?34:mel.part?17:9;
        cv_round(x-17,y-7,34,14,2,BK_DIM);
        cv_round(x+17-w,y-7,w,14,2,c);
    }else{
        const int n=mel.beat==ML_FEWER?2:mel.beat==ML_MORE?7:4,late=mel.beat==ML_LATER?5:0;
        for(int j=0;j<=4;j++)cv_rect(x-17+9*j-(j==4),y+9,1,3,BK_MID);   /* (the beats) */
        for(int j=0;j<n;j++)cv_round(x-17+36*j/n+late,y-7,n>4?3:6,13,1,c);
    }
}
static const char *ml_word(int i)
{
    static const char *const w[4]={"Idea","Bars","New","Rhythm"};
    return w[i];
}
static const char *ml_value(int i)                         /* in words; 0: ml_number */
{
    static const char *const kinds[ML_N]={"Off","Up","Down","Turned","Echo","Dice"},*const part[]={"End","Half","All"},
                      *const beat[ML_BEATS]={"Fewer","Same","Later","More"};
    return !i?kinds[mel.kind]:i==1?0:i==2?part[mel.part]:beat[mel.beat];
}
static uint32_t ml_sig(void)
{
    return hash_u(hash_pair((uint32_t)mel.kind|(uint32_t)mel.part<<8|(uint32_t)mel.beat<<16|(uint32_t)mel.seed<<24,
                            (uint32_t)mel.total|(uint32_t)mel.own<<8|(uint32_t)mel.trk<<16|(uint32_t)mel.pat<<24),
                  (uint32_t)tp_len(ml_tp())|(uint32_t)undo.redo<<16);
}
static uint32_t ml_live(void) {return playing()?(uint32_t)eng_step[mel.trk]+1u:mel.aud?0x1000u+mel.at:0u;}   /* where it plays */
static void ml_view(void) {ml_row(mel.kind,43);ml_tape(6,58,228,84);}
/* ---- in the tutorial */
static int tu_turns(const tu_hint_t *h);
static void tu_beside(void);
static void tu_middle_ml(void)
{
    const tu_hint_t *h=&tu.h;
    if(tu_lesson()==TU_IDKEEP&&h->kind==TU_BTN&&h->id==B_SEL){   /* keep it, or not: both are right */
        const int left=(tu_ph&15u)>=12u,right=(tu_ph&15u)>=4u&&(tu_ph&15u)<8u;
        ml_tape(4,28,232,34);
        tu_button(54,90,B_HOME,left);sg_cross(110,92,9,BK_NO);
        tu_button(174,90,B_SEL,right);sg_tick(229,90,8,TU_GREEN);
        return;
    }
    if(tu_turns(h)||(h->kind==TU_BTN&&h->id==B_PLAY)){
        const int step=tu_lesson();
        if(step==TU_IDEA)ml_row(mel.kind,37);
        else if(step<TU_IDKEEP)ml_sign(step-TU_IDEA,50,40,cap_ink[(step-TU_IDEA)&3]);
        ml_tape(4,54,94,70);
        tu_beside();
        return;
    }
    ml_tape(4,30,232,84);                                  /* mine, and how it goes on */
}
