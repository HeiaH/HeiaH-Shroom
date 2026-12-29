// SPDX-License-Identifier: MPL-2.0
/* Native 240x240. Each band uses the existing 60-row canvas. Nothing here has to be read: the signs
 * (baukasten_signs.c) say what a page is, what a knob does and what comes next. Words and numbers are small, beside
 * them, for those who want them. Tracks stand where their black keys are, so the picture says which key to press. */
static const char *const bk_controls[][4]={
    {"Beat","Bass","Melody","Harmony"},{"Tempo","Length","Swing","Level"},
    {"Pattern","Length","Divide","Swing"},{"Filter","Release","Shape","Space"},
    {"Pan","Space","Send 1","Level"},{"","","",""},
    {"Key","Phrase","Color","Scale"},{"Force","Length","Chance","Pitch"}
};
static void bk_num(int x,int y,int n,uint16_t c)
{
    char a[14];num_i(n,a);text_center_xs(x,y,a,c);
}
static void bk_fit(int x,int y,const char *s,int width,uint16_t c)
{
    char a[32];int n=0;
    while(n<31 && s[n]){a[n]=s[n];n++;}
    a[n]=0;
    while(n && text_w(&FONT_XS,a)>width)a[--n]=0;
    if(text_w(&FONT_B,a)<=width)text_center_b(x,y,a,c);
    else text_center_xs(x,y+1,a,c);
}
static int bk_slot(void)
{
    int i=seq.hm.pos;
    return playing() && seq.hm.active==HM_MOVE && i<8 && bh_at(i) ? i : bh.slot;
}
static int bk_in_use(void)
{
    if(proj.harmony.count)return 1;
    for(int i=0;i<NSCENE;i++)if(proj.local[i].degrees)return 1;
    return 0;
}
/* What a message is about: its sign, and the control that helps, which blinks on the panel while it shows. */
enum { MS_NO, MS_YES, MS_WAY, MS_BOX, MS_HAND, MS_SLEEP, MS_REC, MS_UNDO, MS_REDO, MS_TRASH, MS_COPY, MS_SOUND,
       MS_KNOB, MS_EMPTY, MS_CARD };
static const struct { const char *text; uint8_t sign, button; } bk_msgs[]={
    {"STOP REC",MS_WAY,B_REC},{"TURN RHYTHM",MS_KNOB,EN_K1},{"TURN EFFECT",MS_KNOB,EN_K1},{"TURN SHAPE",MS_KNOB,EN_K1},{"DIVIDE",MS_KNOB,EN_K3},{"NO PATTERN",MS_KNOB,EN_K1},{"PAST END",MS_KNOB,EN_K2},{"EMPTY SLOT",MS_EMPTY,NB},
    {"CARD NEEDED",MS_CARD,NB},{"NOT SAVED",MS_NO,NB},{"STOP /",MS_WAY,B_PLAY},{"CHECK",MS_WAY,B_REC},{"OPEN GRID",MS_WAY,B_SEQ},
    {"USE GRID",MS_WAY,B_SEQ},{"PREVIEW",MS_WAY,B_SEL},{"RETURN KEYS",MS_WAY,B_HOME},{"RELEASE",MS_HAND,NB},
    {"HOLD W1",MS_HAND,NB},{"PLAY FIRST",MS_REC,NB},{"REC ON",MS_REC,NB},{"SLEEPS",MS_SLEEP,NB},{"SAVED",MS_BOX,NB},{"PRESET SAVED",MS_BOX,NB},
    {"UNDO",MS_UNDO,NB},{"REDO",MS_REDO,NB},{"REMOVED",MS_TRASH,NB},{"CLEARED",MS_TRASH,NB},{"COPIED",MS_COPY,NB},
    {"TAKEN",MS_YES,NB},{"PASTED",MS_YES,NB},{"DUP",MS_YES,NB},{"DOUBLED",MS_YES,NB},{"REC OFF",MS_YES,NB}
};
static int bk_saying(void) {return (int32_t)(ui.msg_until-plat_ms())>0;}
static int bk_msg(int *button)                             /* its sign */
{
    *button=NB;
    for(unsigned i=0;i<sizeof bk_msgs/sizeof *bk_msgs;i++){
        const char *a=bk_msgs[i].text,*b=ui.msg[0];
        while(*a&&*a==*b)a++,b++;
        if(*a)continue;
        *button=bk_msgs[i].button;
        if(bk_msgs[i].sign==MS_KNOB)return MS_KNOB;
        if(*button==B_PLAY&&!playing()){*button=NB;return MS_HAND;}   /* (only keys are down) */
        if(*button==B_REC&&!recording()&&pat_none(sel_trk())){*button=EN_K1;return MS_KNOB;}
        return bk_msgs[i].sign;
    }
    return ui.msg_no?MS_NO:ui.msg_kind==AL_DONE?MS_YES:MS_SOUND;
}
/* Nothing touched for a while, and nothing sounds: the light offers one thing to go on with. */
static int bk_offer(void)
{
    if(playing()||ui.btn||ui.keys||bk.menu||ui.ask||bk.module>1||bg_pending()||bk.loan||bk_map()||bk_saying())return NB;
    if(plat_ms()-ui.act_t<6000||bk.page==BK_START||bk.page==BK_PROJECT)return NB;
    return home_filled((1u<<NKEYS)-1)?B_PLAY:B_REC;
}
/* Exactly one level per key. Active beats pattern activity, mute beats data. */
static int bk_light(int k,unsigned mode,unsigned filled,unsigned heard)
{
    int b=ordinal(BLACK_K,11,k), w=ordinal(WHITE_K,16,k);
    if(ui.keys>>k&1u)return 3;
    if(mode==BK_HOME){
        if(b>=0 && b<NTRK)return b==sel_trk()?3:(filled>>k&1u)?2:1;
        if(b>=8)return b==9&&!quick_clip.kind?0:1;
        if(!w)return bk.module==1?3:(filled>>BLACK_K[0]&1u)?2:1;
        if(w!=1)return 0;                                /* (the others aren't built yet) */
        return bk.module==2?3:bk_in_use()?2:1;
    }
    if(mode==BK_DEGREES){
        if(w<0)return 0;
        int pos=bk_slot();
        if(w<8)return (unsigned)(w+1)==(bh.held?bh.degree:bh_at(pos))?3:1;
        return w-8==pos?3:bh_at(w-8)?2:1;
    }
    if(mode==BK_MUTES)return b<0||b>=NTRK?0:(seq.mute>>b&1u)?1:3;
    if(mode==BK_PLACES)return w<0||w>=NPROJ?0:w==bk.place?3:project_exists(w)?2:1;
    if(mode==BK_STEPS){
        if(pat_none(sel_trk()))return 0;
        if(b>=0)return sel_drum()?(b==sel_dsound()?3:1):0;
        int s=step_shown(w);
        if(playing()&&eng_step[sel_trk()]==s)return 3;
        const step_t *st=ui_step(sel_tpat(),s);
        if(sel_drum()?kit_has(st,sel_dsound()+1):!step_empty(st))return 2;
        return s<tp_len(sel_tpat())?1:0;
    }
    if(heard>>k&1u)return 3;
    const int fits=bk_fits(sel_trk(),k);                   /* the key's own notes glow, its home a little brighter */
    return sel_drum()?1:fits;
}
static void bk_lights(uint8_t *level)
{
    int mode=bk_mode(),bar;
    unsigned pulse=play_pulse(&bar), seen=keys_note_lights(mode==BK_PLAY?sel_trk():-1);
    unsigned filled=mode==BK_HOME ? home_filled((1u<<NKEYS)-1) : 0, masks[4]={0};
    for(int i=0;i<NKEYS;i++){
        level[i]=bk_light(i,mode,filled,seen);
        masks[level[i]]|=1u<<i;
    }
    unsigned guide=(playing()?0:1u<<B_PLAY)|HOME_BIT|1u<<B_EDIT|1u<<B_SEL|1u<<B_GLO|1u<<B_SEQ|1u<<B_REC|1u<<B_FX|1u<<B_ARP;
    unsigned bright=ui.btn | (pulse&&playing()?1u<<B_PLAY:0) | (ui.dirty?1u<<B_SAVE:0);
    if(seq.rec && (!seq.rec_wait||pulse))bright|=1u<<B_REC;
    /* (stopped, PLAY only glows: what blinks on this panel is always what to press next) */
    if(bk.module>7&&!bk_map()){                            /* (nothing tried: nothing to keep) */
        bright|=1u<<(bk.module==9?B_FX:B_ARP);
        if(!bk_pending())guide&=~(1u<<B_SEL);
    }
    if(bk_map())bright|=HOME_BIT;
    else if(ui.ask||bk.menu||bk_pending())bright|=1u<<B_SEL;
    else if(!bk.module){
        if(bk.page==BK_SOUND)bright|=1u<<B_EDIT;
        if(bk.page==BK_MIX)bright|=1u<<B_GLO;
        if(bk.page==BK_PROJECT)bright|=1u<<B_SAVE;
    }
    int next=NB,say_on=bk_saying(),blink=plat_ms()%500<280;
    if(say_on){if(bk_msg(&next)==MS_KNOB)next=NB;}
    else if((next=bk_offer())<NB)blink=plat_ms()%2000<400;
    if(ui.ask&&!say_on){                                 /* yes or no */
        guide=HOME_BIT|1u<<B_SEL;bright&=~guide;
        if(blink)bright|=guide;
    }else if(next<NB){
        if(blink)bright|=1u<<next;
        else bright&=~(1u<<next&~ui.btn);
    }
    int seqlevel=bk.page==BK_GRID&&!bk.module?(bk.loan?3:bar):-1;
    if(!proj.lights){masks[1]=masks[2]=masks[3]=0;guide=0;seqlevel=-1;}
    loom_lights(bright,masks[3],0,masks[1]|masks[2],proj.lights!=0,seqlevel,guide);
    plat_lights_mid(seqlevel==2?1u<<B_SEQ:0,masks[2]);
}
/* Every view has a paper of its own, so that one sees at once that it is another one. Cold colours: the keys play. Warm ones:
 * the keys do something else now (HOME twice: the map, SEQ twice: steps, GLO twice: mutes, SAVE: places, Harmony: chords). */
static void bk_colour(void)
{
    static const uint16_t warm[][2]={                      /* paper, bars: -, steps, mutes, places, chords, HOME's map */
        {0,0},{RGB(92,42,0),RGB(150,74,6)},{RGB(96,14,20),RGB(158,32,38)},{RGB(74,56,0),RGB(124,96,8)},
        {RGB(74,56,0),RGB(124,96,8)},{RGB(88,10,64),RGB(146,26,108)}},
        cold[][2]={                                        /* start, overview, grid, sound, mixer, project */
        {RGB(8,13,19),RGB(22,29,39)},{RGB(8,30,70),RGB(20,58,122)},{RGB(4,50,30),RGB(10,88,54)},
        {RGB(24,28,84),RGB(48,56,142)},{RGB(8,46,44),RGB(20,84,80)},{RGB(48,46,44),RGB(84,80,76)}},
        module[][2]={                                      /* Groove, Harmony, ARP, FX */
        {RGB(34,58,4),RGB(62,102,12)},{RGB(50,16,86),RGB(88,34,144)},{RGB(0,70,96),RGB(6,114,152)},{RGB(32,48,68),RGB(62,92,126)}};
    const int mode=bk_map()?BK_HOME:!bk.loan||ui.ask||bk.menu?BK_PLAY:bk.module?bk.module==2?BK_DEGREES:BK_PLAY:   /* (a tap on HOME: no other view yet) */
                   bk.page==BK_GRID?BK_STEPS:bk.page==BK_MIX?BK_MUTES:bk.page==BK_PROJECT?BK_PLACES:BK_PLAY;
    const uint16_t *c=mode!=BK_PLAY?warm[mode]:!bk.module?cold[bk.page]:module[bk.module==1?0:bk.module==2?1:bk.module==8?2:3];
    bk_paper=c[0];bk_strip=c[1];
}
/* B1..B11's middles, at a white key's width w from x (their left one's edge) */
static int bk_black(int i,int x,int w) {return x+w*(BLACK_K[i]-i);}
static void bk_keys(const uint8_t *level)
{
    const uint16_t led[]={BK_BG,RGB(90,103,117),BK_MID,BK_INK};
    cv_rect(0,144,240,36,bk_strip);
    int mode=bk_mode();
    if(bk.module!=2&&bk_pending()&&mode==BK_PLAY&&!ui.ask){   /* a groove, an effect tried out: keep it, or not */
        sg_button(52,162,B_SEL,BK_INK);sg_tick(86,161,8,BK_GREEN);
        sg_button(150,162,B_HOME,BK_INK);sg_cross(184,161,6,BK_RED);
        return;
    }
    switch(mode){                                          /* what the keys do now */
    case BK_PLAY:tu_hand(21,151);break;
    case BK_STEPS:for(int i=0;i<4;i++)cv_round(8+7*i,155,6,14,2,i%2?BK_EDGE:TU_PINK);break;
    case BK_MUTES:sg_speaker(21,162,3,BK_INK);cv_linef(9,151,33,173,BK_RED,3.0f);break;
    case BK_PLACES:sg_box(21,171,11,BK_INK);tu_shroom(21,167,7,TU_PINK,TU_CREAM);break;
    case BK_DEGREES:start_icon(3,15,156,BK_INK,1);break;
    default:sg_button(21,162,B_HOME,BK_INK);
    }
    for(int i=0;i<16;i++){
        uint16_t c=led[level[WHITE_K[i]]];
        if(mode==BK_DEGREES){                              /* eight chords to pick up, eight places to put them */
            int d=i<8?i+1:(int)bh_at(i-8);
            c=d?bk_degree[d]:BK_EDGE;
        }
        cv_rect(44+12*i,149,10,26,c);
        if(mode==BK_DEGREES&&level[WHITE_K[i]]==3)cv_rect(44+12*i,170,10,5,BK_INK);
    }
    for(int i=0;i<11;i++){
        int x=bk_black(i,39,12);
        cv_rect(x,148,9,17,BK_BG);cv_rect(x+1,148,7,16,led[level[BLACK_K[i]]]);
    }
}
/* K1..K4 on a held step, what they turn (ui.c step_knob): a kit's velocity, chance and pitch are the shown sound's.
 * name: what to write instead of the number, left empty for the number */
static int bk_step_value(int i,int *max,char *name)
{
    const int t=sel_trk(),sh=held_step_index();
    const step_t *st=ui_step(tpat(t),sh);
    const int own=sel_drum()&&kit_has(st,sel_dsound()+1);
    hit_t h;
    *max=127;
    if(!i){
        const int vel=own?step_vel(pats.lane,t,sel_pat(),sh,sel_dsound()):0;
        return vel?vel:st->vel;
    }
    if(i==1)return step_len_q(st->len);
    if(i==2){
        hit_view(t,sh,&h);
        *max=100;
        if(h.cond>=COND_AB){cond_text(h.cond,name);return 100;}
        return h.cond?h.cond:100;
    }
    if(!sel_drum()){
        if(st->note[0])note_name(st->note[0],name);
        return st->note[0];
    }
    const int tune=own?step_tune_own(pats.lane,t,sel_pat(),sh,sel_dsound()):LOCK_NONE;
    const int semi=tune!=LOCK_NONE?tune-TUNE_0:step_tune(pats.lane,t,sel_pat(),sh);
    num_i(semi,semi>0?s_chr(name,'+'):name);
    *max=2*TUNE_MAX;
    return semi+TUNE_MAX;
}
/* a sound's own knob, by its name */
static int bk_sound_sign(const char *s)
{
    static const struct { char a,b; uint8_t sign; } by[]={{'P','i',SG_PITCH},{'T','u',SG_PITCH},{'L','e',SG_TAIL},
        {'T','a',SG_TAIL},{'R','e',SG_TAIL},{'D','e',SG_TAIL},{'T','o',SG_FILTER},{'C','o',SG_FILTER},{'B','r',SG_FILTER}};
    for(unsigned i=0;i<sizeof by/sizeof *by;i++)
        if((s[0]&~32)==by[i].a&&(s[1]|32)==by[i].b)return by[i].sign;
    return SG_WAVE;
}
static int bk_showing(int i) {return bk.turned==i+1&&plat_ms()-bk.turned_at<1200;}
static void bk_tiles(void)
{
    static const char *const label[][4]={
        {"","","",""},{"Tempo","Length","Swing","Level"},{"Pattern","Length","Speed","Swing"},
        {"Filter","Release","Shape","Space"},{"Pan","Space","Echo","Level"},{"","","",""},
        {"Key","Phrase","Notes","Scale"},{"Force","Length","Chance","Pitch"},
        {"Rhythm","More","Swing","Fill"},{"","","",""},{"","","",""}
    };
    static const uint8_t sign[][4]={
        {SG_NONE,SG_NONE,SG_NONE,SG_NONE},{SG_TEMPO,SG_LENGTH,SG_SWING,SG_LEVEL},
        {SG_PATTERN,SG_LENGTH,SG_DIVIDE,SG_SWING},{SG_FILTER,SG_TAIL,SG_WAVE,SG_SPACE},{SG_PAN,SG_SPACE,SG_ECHO,SG_LEVEL},
        {SG_NONE,SG_NONE,SG_NONE,SG_NONE},{SG_KEY,SG_PHRASE,SG_COLOR,SG_SCALE},{SG_FORCE,SG_LENGTH,SG_CHANCE,SG_PITCH},
        {SG_GROOVE,SG_GROOVE,SG_GROOVE,SG_GROOVE},{SG_FX,SG_FX,SG_FX,SG_FX},{SG_ARP,SG_ARP,SG_ARP,SG_ARP}
    };
    int t=sel_trk(),row=bk.module==2?6:bk.module==9?9:bk.module==8?10:bk.module?8:ui.held?7:bk.page;
    if(bk.menu||ui.ask||bk_map())row=BK_PROJECT;           /* (the knobs do nothing there) */
    const uint8_t *p=proj.trk[t].par;
    tpat_t *tp=tpat(t);
    for(int i=0;i<4;i++){
        char a[32]={0};
        int x=60*i+1,cx=x+29,v=0,max=127,id=sign[row][i],arg;
        const char *name=label[row][i],*value=a;
        uint16_t c=cap_ink[i];
        if(row==BK_START){
            round_box(x,181,58,59,8,BK_WELL);
            sg_knob(cx,221,14,c,8,16);
            start_icon(i,cx-6,188,c,1);
            continue;
        }
        if(id==SG_NONE){cv_rect(x,181,58,59,BK_BG);sg_knob(cx,210,8,BK_EDGE,8,16);continue;}
        if(row==BK_SOUND||row==BK_MIX){
            int param=bk_param(i);
            const tp_info_t *info=tp_info_par(param,p);
            if(row==BK_SOUND&&(sel_drum()||i==2||is_midi(t)||(is_acid(t)&&i==1))){
                name=info->name;
                if(i!=2||sel_drum())id=bk_sound_sign(name);
            }
            v=p[param];max=info->hi;
        }else if(row==BK_OVERVIEW){
            v=i==0?proj.tempo_x10/10:i==1?tp_len(tp):i==2?tp->groove:p[TP_LEVEL];
            max=i==0?220:i==1?256:i==2?99:127;
        }else if(row==BK_GRID){
            const int two=bk_pair(t),first=pats.scene[cur_scene()].pat[t]+1;
            v=!i?(two?first+16:cued_pat(t)+1):i==1?tp_len(tp):i==2?tp->scale:tp->groove;
            max=!i?8:i==1?256:i==2?NTS-1:99;
            if(i==2){static const char *const divs[NTS]={"1/32","1/16","1/8","3/16","1/4","5/16","3/8","1/2","1 bar"};value=divs[tp->scale%NTS];}
            if(!i&&two)num_i(first+1,s_chr(num_s((uint32_t)first,a),'+'));
            if(pat_none(t)){value="-";if(!i)v=0;}
        }else if(row==6){
            if(!i){v=bh.edit.root+12*hm_moves[bh.edit.move].minor;max=23;s_cat(s_cat(a,NOTE_NAME[v%12]),v>=12?"m":"");}
            if(i==1){v=bh.phrase;max=5;value=bh_names[v];}
            if(i==2){v=bh.edit.color;max=5;value=bh_colors[v];}
            if(i==3){v=bh.keys==BK_KEYS_FIVE?5:bh.keys?7:12;max=12;}
        }else if(row==7)v=bk_step_value(i,&max,a);
        else if(row==8){
            const bg_set_t *s=&bg.set;
            if(!i)value=s->rhythm<0?"Mine":bg_styles[s->rhythm].name;
            if(i==1)v=s->rhythm<0?0:s->more+1;
            if(i==2)v=s->swing;
            if(i==3)value=bg_often[s->fill];
        }else if(row==9){
            name=fx_word(i);
            if(!i)value=fx_kinds[fx_kind(fx.v)].name;
            else v=fx_number(i);
        }else if(row==10){
            name=ar_word(i);
            v=ar_number(i);
            if(ar_value(i))value=ar_value(i);
        }
        if(!a[0]&&value==a)num_i(v,a);
        arg=id==SG_PHRASE?(int)(bh.edit.degrees&0x7fffffff):id==SG_LENGTH&&row!=7?clampi((v+3)/4,1,64):v;
        cv_rect(x,181,58,59,BK_WELL);
        cv_round(x+4,183,50,3,1,c);                        /* its knob's colour, dots for the colour-blind */
        for(int j=0;j<=i;j++)cv_rect(cx-1-4*i+8*j,188,3,3,c);
        if(id==SG_GROOVE)bg_sign(i,cx,205,c);
        else if(id==SG_FX)fx_sign(i,cx,205,c);
        else if(id==SG_ARP)ar_sign(i,cx,205,c);
        else sg_draw(id,cx,205,arg,id==SG_LENGTH&&row!=7?clampi(arg,16,64):max,c);
        if(bk_showing(i)||ui.held)bk_fit(cx,222,value,54,BK_INK);
        else text_center_xs(cx,223,name,BK_EDGE);
    }
}
static void bk_chords(void)
{
    int pos=bk_slot(),pending=bh_pending();
    char a[32];
    for(int i=0;i<8;i++){                                  /* eight places, each its chord's colour */
        int x=3+i*30+(i>3),deg=bh_at(i),on=i==pos;
        if(on)round_box(x-2,38,29,62,8,BK_INK);
        round_box(x,40,25,58,6,deg?bk_degree[deg]:BK_WELL);
        if(!deg)continue;
        hm_block_t b=bh.edit;b.color=1;
        uint8_t ch=hm_chord(b,i);
        for(int j=0;j<3;j++)tu_shroom(x+12,(on&&playing()?62:65)+14*j,5,BK_BG,BK_BG);
        s_cat(s_cat(a,NOTE_NAME[ch&15]),(ch>>4)==13?"o":ui_label(hm_suffix,ch>>4));
        bk_fit(x+12,41,a,21,BK_BG);
    }
    if(bh.held){                                           /* this one, into one of the places */
        round_box(20,106,28,30,6,bk_degree[bh.degree]);
        sg_arrow(70,121,1,BK_INK);
        for(int i=0;i<8;i++)cv_round(96+16*i,112,13,18,4,bh_at(i)?bk_degree[bh_at(i)]:BK_EDGE);
    }else if(pending){                                     /* keep it, or not */
        sg_button(52,121,B_SEL,BK_INK);sg_tick(84,120,8,BK_GREEN);
        sg_button(152,121,B_HOME,BK_INK);sg_cross(184,120,6,BK_RED);
    }else if(!bk.loan){                                    /* the keys can choose the chords */
        sg_button(76,121,B_HOME,BK_INK);
        cv_round(112,108,11,27,4,BK_EDGE);cv_round(125,108,11,27,4,BK_INK);cv_round(138,108,11,27,4,BK_EDGE);
        start_icon(3,164,115,BK_MID,1);
    }
}
/* The upper keys' eight tracks, on a page: 20 wide each, at their key's place */
static int bk_col(int i) {return bk_black(i,5,21);}
static void bk_map_view(void)
{
    /* the keyboard itself, its signs on the keys */
    for(int i=0;i<11;i++){
        int x=10+20*i+(i>9?1:0);
        cv_round(x-5,30,19,83,4,i<2?bk.module==i+1?BK_INK:BK_MID:BK_WELL);
        if(!i)bg_icon(x+4,101,BK_BG);
        else if(i==1)start_icon(3,x-2,95,BK_BG,1);
        else if(i<5)sg_sleep(x+4,107,6);
    }
    for(int i=0;i<NTRK;i++){
        int cx=bk_black(i,4,20),on=i==sel_trk();
        round_box(cx-9,28,19,59,5,BK_BG);
        round_box(cx-8,28,17,57,4,on?TU_PINK:TU_CAP);
        sg_track(i,cx,68,on?BK_BG:seq.mute>>i&1u?BK_EDGE:BK_INK);
        if(on)tu_shroom(cx,50,6,BK_BG,BK_BG);
    }
    /* what else HOME does: a step back, forth; and in the grid copy, put down, twice as long */
    if(undo.valid){
        int redo=!!undo.redo;
        sg_button(23,129,redo?B_PLAY:B_REC,BK_MID);sg_back(52,129,redo?-1:1,BK_INK);
    }
    if(bk.page==BK_GRID&&!bk.module){
        for(int i=0;i<3;i++){
            int x=bk_black(8+i,39,12)+4;
            uint16_t c=i==1&&!quick_clip.kind?BK_EDGE:BK_INK;
            cv_rect(x,138,1,6,c);
            if(i==0){cv_rect(x-5,122,7,9,BK_MID);cv_rect(x-3,125,7,10,c);}
            if(i==1){cv_rect(x-3,121,8,3,BK_MID);cv_rect(x-4,125,10,10,c);}
            if(i==2){cv_rect(x-6,125,6,10,c);cv_rect(x+2,125,6,10,TU_PINK);}
        }
    }else{
        sg_button(196,129,B_FX,BK_MID);fx_glyph(FX_SWIRL,227,129,1,BK_INK);   /* (the modules with a button of their own) */
        sg_button(124,129,B_ARP,BK_MID);ar_glyph(AR_UP,155,129,1,BK_INK);
        sg_button(undo.valid?83:28,129,B_SEL,BK_EDGE);
        if(!undo.valid)for(int i=0;i<3;i++)tu_oval(58+9*i,129,3,3,0,BK_EDGE);
    }
}
enum { BK_LINES = 6 };                                       /* of the kit's eleven at once: big enough to tell apart */
static void bk_grid_view(void)
{
    int t=sel_trk(),kit=sel_drum(),bars=bar_last()+1;
    const tpat_t *tp=sel_tpat();
    if(pat_none(t)){                                       /* no page open: K1 opens one */
        sg_knob(88,84,26,cap_ink[0],(int)(plat_ms()/200u%16u),16);
        sg_draw(SG_PATTERN,160,84,1,8,cap_ink[0]);
        return;
    }
    for(int i=0;i<bars&&i<16;i++)cv_round(5+9*i,31,7,7,2,i==ui.bar?BK_INK:BK_EDGE);   /* this bar of so many */
    if(bk_pair(t))for(int i=0;i<2;i++){                    /* the two that take turns, the one it is now */
        const int x=164+22*i,on=(cur_pat(t)&1)==i;
        cv_round(x,29,18,11,3,on?TU_PINK:BK_EDGE);
        for(int j=0;j<=i;j++)cv_rect(x+(i?5:8)+6*j,33,3,3,on?BK_BG:BK_MID);
    }
    if(kit){                                               /* a line for each sound: its sign, its sixteen boxes */
        const int me=sel_dsound(),first=clampi(me-2,0,NDRUM-BK_LINES);
        if(!bk_pair(t))text_r(236,29,&FONT_XS,sel_dsound_name(),BK_INK);
        for(int r=0;r<BK_LINES;r++){
            const int d=first+r,y=44+16*r,mine=d==me;
            if(mine)round_box(0,y-1,240,15,3,BK_EDGE);
            sg_kit(d,9,y+6,1,mine?BK_INK:BK_MID);
            for(int i=0;i<16;i++){
                const int sh=step_shown(i),x=20+13*i+i/4*4,now=playing()&&eng_step[t]==sh,set=kit_has(ui_step(tp,sh),d+1);
                if(sh>=tp_len(tp)){cv_rect(x+4,y+5,3,3,BK_EDGE);continue;}
                cv_round(x,y,11,13,2,now?(set?TU_GREEN:BK_INK):set?(mine?TU_PINK:BK_MID):mine?(i%4?BK_WELL:BK_BG):i%4?BK_WELL:BK_DIM);
            }
        }
        for(int i=0;i<4;i++){                              /* more of them above, below */
            if(first)cv_rect(9-i,38+i,2*i+1,1,BK_MID);
            if(first<NDRUM-BK_LINES)cv_rect(9-i,142-i,2*i+1,1,BK_MID);
        }
        return;
    }else sg_track(t,226,37,BK_INK);
    int lo=127,hi=0;
    for(int i=0;i<16;i++){
        const step_t *s=ui_step(tp,step_shown(i));
        for(int j=0;j<SN&&s->note[j];j++){if(s->note[j]<lo)lo=s->note[j];if(s->note[j]>hi)hi=s->note[j];}
    }
    const int top=53,tall=85;
    for(int i=0;i<16;i++){
        int sh=step_shown(i),x=2+14*i+i/4*4,now=playing()&&eng_step[t]==sh,off=sh>=tp_len(tp);
        const step_t *s=ui_step(tp,sh);
        if(off){cv_rect(x+5,100,3,3,BK_EDGE);continue;}
        round_box(x,top,13,tall,3,now?BK_MID:i%4?BK_WELL:i?BK_EDGE:TU_PINK_DIM);
        for(int j=0;j<SN&&s->note[j];j++)                  /* boxes too, the higher the note the higher up */
            cv_round(x+1,hi>lo?top+tall-13-(tall-15)*(s->note[j]-lo)/(hi-lo):top+tall/2-5,11,11,2,TU_PINK);
    }
}
/* HOME no, SEL yes */
static void bk_yes_no(void)
{
    sg_button(44,120,B_HOME,BK_INK);sg_cross(80,119,8,BK_RED);
    sg_button(158,120,B_SEL,BK_INK);sg_tick(194,118,10,BK_GREEN);
}
static void bk_menu_sign(int i,int x,int y,uint16_t c)     /* one thing to choose */
{
    if(bk.menu==BK_MODULES){
        if(i)start_icon(3,x-13,y-13,(bk.hidden&2)?BK_EDGE:c,2);
        else bg_icon(x,y,(bk.hidden&1)?BK_EDGE:c);
    }else if(bk.menu==BK_SLOT){
        sg_box(x,y+20,16,c);
        tu_shroom(x,y+(i?12:-4),9,TU_PINK,TU_CREAM);
        sg_arrow(x+28,y,i?1:-1,c);                         /* in, or out */
    }else if(bk.menu==BK_DETAILS){
        if(bk.module==2&&!i){                              /* the bass along with the chords, or no more */
            start_icon(1,x-19,y-13,c,2);
            if(bh_along())cv_linef(x-20,y+13,x+8,y-15,BK_RED,4.0f);
            else{cv_rect(x+13,y-2,17,5,BK_GREEN);cv_rect(x+19,y-8,5,17,BK_GREEN);}
        }else if(i==2){                                    /* away with it */
            sg_box(x,y+18,11,c);cv_rect(x-14,y-1,29,3,c);cv_rect(x-4,y-5,9,3,c);sg_cross(x,y+9,4,BK_RED);
        }else sg_sleep(x-6,y+14,12);
    }else switch(i){
    case 0:start_icon(3,x-6,y-6,c,1);break;
    case 1:sg_button(x,y,B_SEQ,c);break;
    case 2:sg_button(x,y,B_EDIT,c);break;
    case 3:sg_button(x,y,B_GLO,c);break;
    default:                                               /* this bar swept empty */
        cv_linef(x+9,y-12,x-2,y+2,c,3.0f);
        for(int j=0;j<4;j++)cv_linef(x-3,y+2,x-13+4*j,y+11,c,2.0f);
    }
}
static void bk_menu_view(void)
{
    if(ui.ask){
        if(ui.ask_yes==quick_apply){                       /* the sixteen as they are, as they would be */
            int inc=14;
            for(int r=0;r<2;r++)for(int i=0;i<16;i++){
                int x=8+inc*i;
                cv_round(x,34+36*r,12,20,4,r?BK_EDGE:BK_WELL);
                if((r?quick.after:quick.before)>>i&1u)tu_shroom(x+6,49+36*r,5,TU_PINK,TU_CREAM);
            }
            sg_arrow(120,62,0,BK_BG);
            for(int i=0;i<5;i++)cv_rect(120-i,66-i,2*i+1,1,BK_INK);
        }else if(ui.ask_yes==bk_load){                     /* what isn't saved is lost */
            sg_box(120,92,20,BK_INK);tu_shroom(120,80,11,TU_PINK,TU_CREAM);sg_arrow(160,62,1,BK_RED);
            tu_shroom(192,90,9,TU_PINK_DIM,BK_EDGE);
        }else if(ui.ask_yes==bh_take){
            start_icon(3,84,48,BK_INK,3);sg_draw(SG_BASS,160,72,bh.bass,2,BK_INK);
        }else{                                             /* one mushroom takes the other's box */
            sg_box(120,94,20,BK_INK);tu_shroom(120,84,11,TU_PINK_DIM,BK_EDGE);
            tu_shroom(76,58,11,TU_PINK,TU_CREAM);sg_arrow(100,56,1,BK_INK);
        }
        bk_yes_no();
        return;
    }
    if(bk.menu==BK_ADD){
        if(bk.pending==1)bg_icon(112,62,BK_INK);
        else start_icon(3,88,40,BK_INK,4);
        cv_rect(160,62,20,5,BK_GREEN);cv_rect(168,54,5,20,BK_GREEN);
        bk_yes_no();
        return;
    }
    int n=bk_rows(),w=n>3?39:74;
    for(int i=0;i<n;i++){
        int x=120+(2*i+1-n)*w/2,on=i==bk.row;
        cv_frame(x-w/2+2,34,w-4,64,8,on?BK_INK:BK_EDGE,on?RGB(44,56,70):BK_BG);
        bk_menu_sign(i,x-(bk.menu==BK_SLOT?8:0),64,on?BK_INK:BK_MID);
    }
    if(n>1){                                               /* turn SELECT, then SEL */
        sg_knob(76,121,13,BK_EDGE,n>1?bk.row*(16/(n-1)):0,16);
        text_r(56,115,&FONT_XS,"SELECT",BK_MID);
    }
    sg_button(120,121,B_SEL,BK_INK);sg_tick(150,120,8,BK_GREEN);
}
static void bk_say_view(void)
{
    int b,id=bk_msg(&b),blink=plat_ms()/250u&1u;
    if(id==MS_WAY){                                        /* not now: first this button */
        sg_cross(64,64,14,BK_RED);
        tu_button(152,60,b,blink);tu_hand(152,84+(blink?0:8));
        return;
    }
    switch(id){
    case MS_YES:sg_tick(120,68,24,BK_GREEN);break;
    case MS_BOX:sg_box(108,96,24,BK_INK);tu_shroom(108,88,16,TU_PINK,TU_CREAM);sg_tick(160,66,14,BK_GREEN);break;
    case MS_HAND:                                          /* hands off the keys; or one on them */
        for(int i=0;i<4;i++)cv_round(78+22*i,72,19,40,6,ui.msg_no||i>1?BK_EDGE:BK_INK);
        tu_hand(110,ui.msg_no?44-(blink?6:0):68);
        break;
    case MS_SLEEP:sg_sleep(106,104,28);break;
    case MS_KNOB:sg_knob(120,70,28,cap_ink[b-EN_K1],(int)(plat_ms()/200u%16u),16);break;
    case MS_EMPTY:sg_box(120,98,26,BK_MID);break;
    case MS_CARD:cv_round(102,40,38,58,5,BK_INK);for(int i=0;i<4;i++)cv_rect(107+8*i,45,5,13,BK_BG);sg_cross(152,84,9,BK_RED);break;
    case MS_REC:
        tu_oval(64,72,16,16,0,blink?BK_RED:RGB(120,30,30));
        for(int i=0;i<4;i++)cv_round(108+22*i,52,19,46,6,i==1&&blink?BK_INK:TU_PINK);
        tu_hand(139,64+(blink?0:8));
        break;
    case MS_UNDO:case MS_REDO:
        for(int i=0;i<3;i++)sg_back(94+26*i,72,id==MS_UNDO?1:-1,i==(id==MS_UNDO?0:2)?BK_INK:BK_MID);
        break;
    case MS_TRASH:sg_box(120,104,20,BK_INK);cv_rect(94,62,53,5,BK_INK);cv_rect(112,55,17,5,BK_INK);break;
    case MS_COPY:cv_round(92,44,36,44,5,BK_MID);cv_frame(110,56,36,44,5,BK_BG,BK_INK);tu_shroom(128,88,10,TU_PINK,TU_CREAM);break;
    case MS_SOUND:                                         /* another sound: its instrument and its name */
        home_glyph(role_glyph[role_at(sel_trk())],99,40,6,cap_ink[(ui.preset_i+role_at(sel_trk()))&3]);
        break;
    default:sg_cross(120,70,20,BK_RED);
    }
    bk_fit(120,118,ui.msg[0],220,id==MS_SOUND?BK_INK:BK_MID);
}
static void bk_page_sign(void)                             /* the button this page belongs to */
{
    int b=bk.page==BK_GRID?B_SEQ:bk.page==BK_SOUND?B_EDIT:bk.page==BK_MIX?B_GLO:bk.page==BK_PROJECT?B_SAVE:B_HOME;
    if(bk.module||bk_map())b=bk_map()||bk.module<8?B_HOME:bk.module==9?B_FX:B_ARP;
    sg_button(58,13,b,BK_MID);
    if(bk.module==2&&!bk_map())start_icon(3,82,7,BK_INK,1);
    if(bk.module==1&&!bk_map())bg_icon(90,13,BK_INK);
}
static void bk_main(void)
{
    int t=sel_trk(),map=bk_map(),saying=bk_saying();
    char a[32];
    cv_rect(0,0,240,26,bk_strip);
    if(bk.page){
        round_box(6,2,24,22,6,TU_PINK);sg_track(t,18,13,BK_BG);   /* who plays, on pink as on HOME's keys */
        bk_page_sign();
    }else cv_text(7,5,&FONT_B,"MYCEL",BK_INK);
    num_s(proj.tempo_x10/10,a);
    text_r(166,7,&FONT_XS,a,BK_MID);
    for(int i=0;i<4;i++)                                   /* the beat walks */
        sg_beat(176+9*i,13,i,playing()&&(seq.bar16/4&3)==i,i?2:4);
    if(playing())for(int i=0;i<7;i++)cv_rect(212+i,6+i,1,14-2*i,BK_GREEN);
    else cv_rect(211,9,8,8,BK_MID);
    tu_oval(229,13,4,4,0,seq.rec?BK_RED:BK_EDGE);
    if(map)bk_map_view();
    else if(ui.ask||(bk.menu&&!saying))bk_menu_view();
    else if(saying)bk_say_view();
    else if(bk.module==2)bk_chords();
    else if(bk.module==1)bg_view();
    else if(bk.module==9)fx_view();
    else if(bk.module==8)ar_view();
    else if(!bk.page){                                     /* a knob's colour each, or go on as it was */
        if(bk.focus<4)start_icon(bk.focus,94,40,cap_ink[bk.focus],4);
        else{tu_shroom(120,76,24,TU_PINK,TU_CREAM);sg_button(120,96,B_SEL,BK_INK);}
        for(int i=0;i<4;i++){
            cv_linef(31+60*i,112,31+60*i,134,cap_ink[i],3.0f);
            cv_linef(25+60*i,127,31+60*i,134,cap_ink[i],3.0f);cv_linef(37+60*i,127,31+60*i,134,cap_ink[i],3.0f);
        }
    }else if(bk.page==BK_GRID)bk_grid_view();
    else if(bk.page==BK_SOUND){
        const uint8_t *par=proj.trk[t].par;
        bk_fit(106,30,sel_drum()?sel_dsound_name():proj.trk[t].name,176,BK_INK);
        sg_knob(224,40,9,BK_EDGE,(int)(ui.preset_i&15u),15);     /* PRESETS: another one */
        /* the sound's hill: K1 its rise and height, K2 how it runs out */
        int cut=par[bk_param(0)],tail=par[bk_param(1)];
        int peak=15+cut*135/127,end=peak+15+tail*(211-peak)/127;
        for(int x=0;x<226;x++){
            int v=x<peak?64*x/peak:x<end?64*(end-x)/(end-peak):0;
            uint16_t c=cap_ink[x<peak?0:1];
            cv_rect(7+x,134-v,1,v+1,x<peak?RGB(24,52,70):RGB(20,60,40));
            if(x<end)cv_rect(7+x,132-v,1,3,c);
        }
        tu_shroom(7+peak,70,9,TU_PINK,TU_CREAM);
    }else if(bk.page==BK_PROJECT){
        for(int i=0;i<NPROJ;i++){                          /* the first three white keys' boxes */
            int x=5+78*i,cx=x+37,on=i==bk.place,full=project_exists(i);
            cv_frame(x,34,74,102,8,on?BK_INK:BK_EDGE,BK_WELL);
            sg_box(cx,94,22,full?BK_INK:BK_MID);
            if(full)tu_shroom(cx,86,i==proj_slot?15:12,i==proj_slot?TU_PINK:cap_ink[i],TU_CREAM);
            for(int j=0;j<5;j++)cv_round(cx-24+10*j,104,9,26,3,j==i?BK_INK:BK_EDGE);
        }
    }else for(int i=0;i<NTRK;i++){
        int cx=bk_col(i),x=cx-10,on=i==t,muted=seq.mute>>i&1;
        uint16_t paper=on?TU_PINK:BK_WELL,ink=on?BK_BG:muted?BK_EDGE:BK_INK;
        round_box(x,30,20,109,6,paper);
        sg_track(i,cx,45,ink);
        if(bk.page==BK_MIX){
            int v=proj.trk[i].par[TP_LEVEL]*60/127;
            cv_rect(cx-2,64,4,62,on?TU_PINK_DIM:BK_BG);
            if(!muted)cv_rect(cx-4,125-v,8,v+1,ink);
            else cv_linef(cx-7,86,cx+7,104,BK_RED,3.0f);
        }else{
            if(!pat_none(i)){
                const tpat_t *tp=tpat(i);
                for(int j=0;j<16;j++){
                    int at=eng_step[i]/16*16+j;
                    if(at>=tp_len(tp))continue;
                    int now=playing()&&at==eng_step[i],set=!step_empty(ui_step(tp,at));
                    cv_rect(cx-8+4*(j%4),64+7*(j/4),3,5,now?(on?BK_INK:TU_GREEN):set?ink:on?TU_PINK_DIM:BK_EDGE);
                }
            }
            if(muted)cv_linef(cx-7,100,cx+7,124,BK_RED,3.0f);
            else if(seq_bk_bass(&seq,i))start_icon(3,cx-6,106,ink,1);
            else if(!pat_none(i))for(int j=0;j<8;j++)      /* which of its eight pages */
                cv_rect(cx-7+4*(j%4),108+6*(j/4),3,4,j==cur_pat(i)?ink:on?TU_PINK_DIM:BK_EDGE);
        }
    }
}
static void tu_draw(void);
static void bk_draw(void)
{
    if(tu.on){tu_draw();return;}
    bk_colour();
    uint8_t levels[NKEYS];
    bk_lights(levels);
    uint32_t sig=hash_u(hash_pair(sp_in_t,ui.act_t),bk_paper);
    sig=hash_u(sig,sel_trk() | (ui.btn<<4));
    sig=hash_u(sig,ui.msg_until);
    sig=hash_u(sig,ui.dirty | (seq_bk_bass(&seq,1)<<1));
    if(!bk.module && (bk.page==BK_SOUND || bk.page==BK_MIX))
        for(int k=0;k<4;k++)sig=hash_u(sig,proj.trk[sel_trk()].par[bk_param(k)]);
    sig=hash_u(sig,playing() | (seq.rec<<1) | (bk_map()<<2) | (seq.hm.pos<<3) |
                    (bk_mode()<<8) | ((unsigned)((int32_t)(ui.msg_until-plat_ms())>0)<<12));
    sig=hash_u(sig,seq.mute);sig=hash_u(sig,proj.tempo_x10);sig=hash_u(sig,cur_scene());
    sig=hash_u(sig,bk.module | (bk.page<<8) | (bk.menu<<12));
    sig=hash_u(sig,bk.row | bk.place<<4 | bk.focus<<8 | bh.held<<12 | bh.degree<<16 | undo.valid<<20 | !!undo.redo<<21);
    int turned=0;
    for(int i=0;i<4;i++)turned|=bk_showing(i)<<i;
    uint32_t key=0, tiles=hash_u(sig,turned);
    if(bk_saying() || (bk.page==BK_GRID && pat_none(sel_trk())))sig=hash_u(sig,plat_ms()/200u);
    if(playing())sig=hash_u(sig,eng_step[0]/4 | seq.bar16/4<<8);
    sig=hash_u(sig,bk_keys_now());
    for(int i=0;i<NKEYS;i++)key=hash_u(key,levels[i]);
    if(!bk.module && bk.page==BK_OVERVIEW)
        for(int i=0;i<NTRK;i++)sig=hash_u(sig,eng_step[i]);
    if(bk.module==1){
        int at;
        sig=hash_u(sig,(unsigned)bg_bar_shown(&at)<<5);
        sig=hash_u(sig,(unsigned)(at+1)|(unsigned)(uint8_t)bg.set.rhythm<<8|(unsigned)bg.set.more<<16|(unsigned)bg.set.fill<<20|(unsigned)bg_pending()<<24);
        tiles=hash_u(tiles,hash_pair((uint32_t)bg.set.swing,(uint32_t)(uint8_t)bg.set.rhythm|(uint32_t)bg.set.more<<8|(uint32_t)bg.set.fill<<12));
        if(!bg.learnt)tiles=hash_u(tiles,plat_ms()/200u);
    }
    if(bk.module==9){
        sig=hash_u(sig,fx_sig());tiles=hash_u(tiles,fx_sig());
        if(!fx.learnt)tiles=hash_u(tiles,plat_ms()/200u);
        if(!fx_kind(fx.v))sig=hash_u(sig,plat_ms()/200u);
    }
    if(bk.module==8){
        sig=hash_u(sig,ar_sig());tiles=hash_u(tiles,ar_sig());
        if(!ar.learnt)tiles=hash_u(tiles,plat_ms()/200u);
        if(!ar_kind(ar.v))sig=hash_u(sig,plat_ms()/200u);
    }
    if(!bk.module && bk.page==BK_GRID) sig=hash_u(sig,eng_step[sel_trk()]);
    /* Keyboard and knobs use different strips. Avoid a full LCD transfer
     * on every sequencer tick, especially on PLAY over a held chord. */
    for(int y=0;y<240;y+=CV_ROWS){
        uint32_t band=y>=180?tiles:y>=120?hash_pair(sig,key):sig;
        if(ui.sig[y/CV_ROWS]==band)continue;
        ui.sig[y/CV_ROWS]=band;
        strip_begin(240,y,BK_BG);
        if(y<144)bk_main();
        if(y+CV_ROWS>144&&y<180)bk_keys(levels);
        if(y+CV_ROWS>180)bk_tiles();
        cv_blit(0,y);
    }
}
