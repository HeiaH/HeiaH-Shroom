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
static void bk_fit_xs(int x,int y,const char *s,int width,uint16_t c)
{
    char a[16];int n=0;
    while(n<15 && s[n]){a[n]=s[n];n++;}
    a[n]=0;
    while(n && text_w(&FONT_XS,a)>width)a[--n]=0;
    text_center_xs(x,y,a,c);
}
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
enum { MS_NO, MS_YES, MS_WAY, MS_BOX, MS_HAND, MS_REC, MS_UNDO, MS_REDO, MS_TRASH, MS_COPY, MS_SOUND,
       MS_KNOB, MS_EMPTY, MS_CARD };
static const struct { const char *text; uint8_t sign, button; } bk_msgs[]={
    {"STOP REC",MS_WAY,B_REC},{"TURN RHYTHM",MS_KNOB,EN_K1},{"TURN EFFECT",MS_KNOB,EN_K1},{"TURN SHAPE",MS_KNOB,EN_K1},{"TURN SONG",MS_KNOB,EN_K1},{"TURN IDEA",MS_KNOB,EN_K1},{"LENGTH",MS_KNOB,EN_K2},{"PRESS PLAY",MS_WAY,B_PLAY},{"DIVIDE",MS_KNOB,EN_K3},{"NO PATTERN",MS_KNOB,EN_K1},{"NO LANE",MS_KNOB,EN_K1},{"NO HOME",MS_KNOB,EN_K1},{"ADD NOTES",MS_HAND,NB},{"TAP ROOT",MS_HAND,NB},{"PAST END",MS_KNOB,EN_K2},{"EMPTY SLOT",MS_EMPTY,NB},
    {"CARD NEEDED",MS_CARD,NB},{"NOT SAVED",MS_NO,NB},{"STOP /",MS_WAY,B_PLAY},{"CHECK",MS_WAY,B_REC},{"OPEN GRID",MS_WAY,B_SEQ},
    {"USE GRID",MS_WAY,B_SEQ},{"PREVIEW",MS_WAY,B_SEL},{"RETURN KEYS",MS_WAY,B_HOME},{"RELEASE",MS_HAND,NB},
    {"HOLD W1",MS_HAND,NB},{"LAST ONE",MS_NO,NB},{"PLAY FIRST",MS_REC,NB},{"REC ON",MS_REC,NB},{"SAVED",MS_BOX,NB},{"PRESET SAVED",MS_BOX,NB},
    {"UNDO",MS_UNDO,NB},{"REDO",MS_REDO,NB},{"REMOVED",MS_TRASH,NB},{"CLEARED",MS_TRASH,NB},{"COPIED",MS_COPY,NB},
    {"TAKEN",MS_YES,NB},{"ALL BARS",MS_YES,NB},{"NOTES THERE",MS_NO,NB},{"PASTED",MS_YES,NB},{"DUP",MS_YES,NB},{"DOUBLED",MS_YES,NB},{"REC OFF",MS_YES,NB}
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
        if(*button==B_PLAY&&!playing()&&ui.msg[0][0]!='P'){*button=NB;return MS_HAND;}   /* (only keys are down) */
        if(*button==B_REC&&!recording()&&pat_none(sel_trk())){*button=EN_K1;return MS_KNOB;}
        return bk_msgs[i].sign;
    }
    return ui.msg_no?MS_NO:ui.msg_kind==AL_DONE?MS_YES:MS_SOUND;
}
/* Nothing touched for a while, and nothing sounds: the light offers one thing to go on with. */
static int bk_offer(void)
{
    if(bk.module==4&&so_n()&&!playing()&&!bk_saying()&&!bk_map())return B_PLAY;   /* (else there is nothing to hear) */
    if(bk.module==5&&!bk_saying()&&!bk_map())return !playing()?B_PLAY:seq.lv_tense>=50&&!seq.lv_arm?B_SEL:NB;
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
        if(b>=8)return bk.page!=BK_GRID||bk.module||(b==9&&!quick_clip.kind)?0:1;
        if(!w)return bk.module==1?3:(filled>>BLACK_K[0]&1u)?2:1;
        if(w==2)return bk.module==3?3:1;
        if(w==3)return bk.module==4?3:so_had()?2:1;
        if(w==4)return bk.module==5?3:1;
        if(w==15)return bk_bin()?1:0;                      /* the bin */
        if(w!=1)return 0;                                /* (the others aren't built yet) */
        return bk.module==2?3:bk_in_use()?2:1;
    }
    if(mode==BK_DEGREES){
        if(w<0)return 0;
        int pos=bk_slot();
        if(w<8)return (unsigned)(w+1)==(bh.held?bh.degree:bh_at(pos))?3:1;
        return w-8==pos?3:bh_at(w-8)?2:1;
    }
    if(mode==BK_PARTS)return so_light(w,b);
    if(mode==BK_MUTES)return b<0||b>=NTRK?0:(seq.mute>>b&1u)?1:3;
    if(mode==BK_PLACES)return w<0||w>=NPROJ?0:w==bk.place?3:project_exists(w)?2:1;
    if(mode==BK_STEPS&&dp_chording()){                     /* (the held step's own notes) */
        const step_t *st=chord_step(sel_trk(),__builtin_ctz(ui.chord_held?ui.chord_held:1u));
        const int note=bk_note(sel_trk(),k);
        for(int i=0;i<SN;i++)if(st->note[i]&&st->note[i]==note&&note==key_note(k))return 3;
        return bk_fits(sel_trk(),k);
    }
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
    if(latch_track)for(int i=0;i<ui.nrem;i++)if(ui.rem[i]==bk_note(sel_trk(),k)&&bk_note(sel_trk(),k)==key_note(k))return 3;
    const int fits=bk_fits(sel_trk(),k);                   /* the key's own notes glow, its home a little brighter */
    return sel_drum()?1:fits;
}
static void dp_levels(uint8_t *level);
static void dp_tiles(void);
static void bk_name(int x,int y,const char *s,int width);
static void bk_lights(uint8_t *level,int cue)
{
    if(bk_mode()==BK_DEEP)dp_levels(level);
    int mode=bk_mode(),bar;
    unsigned pulse=play_pulse(&bar), seen=keys_note_lights(mode==BK_PLAY?sel_trk():-1);
    unsigned filled=mode==BK_HOME ? home_filled((1u<<NKEYS)-1) : 0, masks[4]={0};
    for(int i=0;i<NKEYS;i++){
        if(mode!=BK_DEEP)level[i]=bk_light(i,mode,filled,seen);
        masks[level[i]]|=1u<<i;
    }
    unsigned guide=(playing()?0:1u<<B_PLAY)|HOME_BIT|1u<<B_EDIT|1u<<B_SEL|1u<<B_GLO|1u<<B_SEQ|1u<<B_REC|1u<<B_FX|1u<<B_ARP|1u<<B_ENV|1u<<B_LFO;
    if(bk.module==2)guide|=1u<<B_OCTDN|1u<<B_OCTUP;        /* (the chords lower, higher) */
    unsigned bright=ui.btn | (pulse&&playing()?1u<<B_PLAY:0) | (ui.dirty?1u<<B_SAVE:0);
    if(seq.rec && (!seq.rec_wait||pulse))bright|=1u<<B_REC;
    /* (stopped, PLAY only glows: what blinks on this panel is always what to press next) */
    if(dp_deep()&&!bk_map()){
        const int b=dp.front==DF_SOUND?B_EDIT:dp.front==DF_MIX?B_GLO:dp.front>=DF_ENV&&dp.front<=DF_FX?bk_buttons[dp.front-DF_ENV]:NB;
        if(b<NB)bright|=1u<<b;
    }
    if(lst.open||learn.track)bright|=1u<<B_SEL;
    if(ui.rec_armed&&plat_ms()%500<280)bright|=1u<<B_REC;
    if(bk.module>5&&!dp_deep()&&!bk_map()){                            /* (nothing tried: nothing to keep) */
        bright|=1u<<bk_buttons[bk.module-6];
        if(!bk_pending())guide&=~(1u<<B_SEL);
    }
    if(bk.module==3&&!bk_pending())guide&=~(1u<<B_SEL);
    if(bk_map())bright|=HOME_BIT;
    else if(ui.ask||bk.menu||bk_pending())bright|=1u<<B_SEL;
    else if(!bk.module){
        if(bk.page==BK_SOUND)bright|=1u<<B_EDIT;
        if(bk.page==BK_MIX)bright|=1u<<B_GLO;
        if(bk.page==BK_PROJECT)bright|=1u<<B_SAVE;
    }
    int next=NB,say_on=bk_saying(),blink=plat_ms()%500<280;
    if(say_on){if(bk_msg(&next)==MS_KNOB)next=NB;}
    else if(cue>=0){
        next=cue;
        const unsigned bar_ms=tu_bars();
        blink=playing()?seq.bar16<3:plat_ms()%bar_ms<bar_ms/5u;
    }else if((next=bk_offer())<NB)blink=plat_ms()%2000<400;
    if((ui.ask||bk_locked())&&!say_on){                                 /* yes or no */
        guide=HOME_BIT|1u<<B_SEL;bright&=~guide;
        if(blink)bright|=guide;
    }else if(!bk.module&&bk.page==BK_PROJECT&&!bk.menu&&!say_on){
        guide|=1u<<B_SEL;
        if(blink)bright|=1u<<B_SEL;
        else bright&=~(1u<<B_SEL);
    }else if(next<NB){
        if(blink)bright|=1u<<next;
        else bright&=~(1u<<next&~ui.btn);
    }
    int seqlevel=bk.page==BK_GRID&&!bk.module?(bk.loan?3:bar):-1;
    if(!proj.lights){masks[1]=masks[2]=masks[3]=0;guide=0;seqlevel=-1;}
    loom_lights(bright,masks[3],0,masks[1]|masks[2],proj.lights!=0,seqlevel,guide);
    plat_lights_mid(seqlevel==2?1u<<B_SEQ:0,masks[2]);
}
/* The keys play, and are small under the page. Or they do something else now: then they are the picture, with their signs. */
static void bk_stage(void)
{
    const int loan=bk.loan&&!ui.ask&&!bk.menu&&!(ui.held&&dp.hold);             /* (a tap on HOME: not yet) */
    bk_second=bk_map()||bk_mode()==BK_PARTS||(bk_mode()==BK_DEEP)||(loan&&(bk.module?bk.module==2:bk.page==BK_GRID||bk.page==BK_MIX||bk.page==BK_PROJECT));
}
static int bk_wide(void) {return bk_second||ui.ask||bk.menu||lst.open;}   /* (no room for the small keyboard) */
static int bk_showing(int i) {return bk.turned==i+1&&plat_ms()-bk.turned_at<1200;}
/* B1..B11's middles, at a white key's width w from x (their left one's edge) */
static int bk_black(int i,int x,int w) {return x+w*(BLACK_K[i]-i);}
/* a white key, big: down from y; dead ones are thin paper */
static void ls_key(int x,int y,int w,int bottom,uint16_t c)
{
    cv_rect(x,y,w,bottom-y,c);
    cv_rect(x,bottom-6,w,1,c==LS_KEY?LS_LIP:LS_RAIL);
    for(int j=y+3;j<bottom-8;j+=5)cv_rect(x,j,1,3,LS_HOLE);
    cv_round(x+w/2-3,bottom-12,7,4,1,LS_HOLE);
    tu_oval(x,bottom-1,2,2,0,LS_CASE);
}
/* a black key with a sign on it: a tab that ends in a point, h high down to it, its middle at x */
static void ls_tab(int x,int y,int h,uint16_t c)
{
    for(int k=0;k<2;k++){                                  /* (first its edge, a pixel wider) */
        const uint16_t p=k?c:LS_LIP;
        const int w=k?17:19;
        cv_rect(x-w/2,y,w,h-9,p);
        for(int i=0;i<=w/2;i++)cv_rect(x-w/2+i,y+h-9+i,w-2*i,1,p);
    }
}
/* HOME no, SEL yes, always on the same sides */
/* Keys, tracks, tools and slots share their physical order throughout the instrument. */
static void bk_tag(char key,int i,int x,int y,uint16_t c)
{
    char label[12];
    label[0]=key;num_i(i,label+1);
    r3_label(x,y,label,c);
}
static void bk_post(int i)
{
    const int x=ls_wide_tab(i),on=i==sel_trk();
    const uint16_t paper=on?TU_PINK:LS_PANEL;
    cv_round(x-10,33,20,20,3,paper);
    sg_role(sg_role_of(i),x,43,15,on?LS_HOLE:BK_LIGHT,paper);
    if(on)for(int j=0;j<4;j++)cv_rect(x-3+j,54+j,7-2*j,1,TU_PINK);
}
/* HOME no, SEL yes, always on the same sides */
static void bk_yes_no(int y)
{
    for(int i=0;i<2;i++){
        const int x=5+117*i;
        cv_frame(x,y-13,112,26,4,i?TU_PINK:LS_LIP,LS_PANEL);
        r3_icon(i?R3_YES:R3_NO,x+25,y,i?BK_GREEN:BK_INK);
        r3_label(x+70,y-3,i?"SEL":"HOME",BK_INK);
    }
}
static void bk_keys(const uint8_t *level)
{
    if(bk.module==5&&seq.lv_tense){lv_choice();return;}
    if(bk_pending()&&!ui.held){bk_yes_no(164);return;}
    text_center_hint(25,149,bk.module==2?"INV":"OCT",BK_LIGHT);
    text_center_hint(25,163,"<   >",LS_LINE);
    bk_num(25,161,bk.module==2?hm_place(bh.voice):ui.oct,TU_PINK);
    for(int i=0;i<16;i++){
        const int x=50+11*i,v=level[WHITE_K[i]];
        cv_round(x,150,10,28,1,v==3?TU_PINK:v?BK_LIGHT:LS_RAIL);
        if(v==2)cv_rect(x+3,173,4,2,LS_HOLE);
        if(v==3)cv_round(x+2,168,6,6,2,LS_HOLE);
    }
    for(int i=0;i<11;i++){
        const int x=bk_black(i,50,11),v=level[BLACK_K[i]];
        cv_rect(x-4,150,8,17,LS_HOLE);
        if(v==3)cv_round(x-3,151,6,14,1,TU_PINK);
        else if(v)cv_rect(x-2,153,4,3,v==2?BK_LIGHT:LS_LIP);
    }
}
static void bk_mixer(int keys)                             /* Same positions on both presses of GLO. */
{
    static const uint16_t loud[15]={0x0,0x80,0x84,0x18a,0x392,0x7d1,0x7d1,0x7d1,0x7d1,0x7d1,0x392,0x18a,0x84,0x80,0x0};
    for(int i=0;i<NTRK;i++){
        bk_post(i);
        const int x=ls_wide_tab(i),sel=i==sel_trk(),muted=(seq.mute>>i)&1u;
        const int v=clampi(proj.trk[i].par[TP_LEVEL],0,127);
        const uint16_t paper=sel?TU_PINK:LS_PANEL,ink=sel?LS_HOLE:BK_LIGHT;
        cv_frame(x-10,60,20,84,4,sel?TU_PINK:LS_QUIET,paper);
        if(keys){
            if(muted)sg_silent(x,82,1,ink);else sg_bits(loud,15,15,x,82,1,ink);
            const int h=2+v*19/127;
            cv_rect(x-6,99,13,22,sel?TU_PINK_DIM:LS_RAIL);
            cv_rect(x-4,121-h,9,h,ink);
            if(muted)cv_rect(x-7,94,15,2,ink);
        }else{
            const int y=118-v*50/127;
            cv_rect(x-1,67,3,53,sel?TU_PINK_DIM:LS_QUIET);
            for(int j=0;j<5;j++)cv_rect(x-7,69+12*j,3,1,ink);
            cv_round(x-7,y-3,15,7,2,ink);cv_rect(x-5,y,11,1,paper);
            if(muted){
                const int m=y<93?109:75;
                cv_rect(x-8,m-8,16,16,paper);sg_silent(x,m,1,ink);
            }
        }
        bk_tag('B',i+1,x,129,ink);
    }
    if(keys){
        cv_round(6,149,228,29,4,LS_PANEL);
        text_center_hint(45,156,"B1 - B8",LS_LINE);
        const int t=sel_trk();
        bk_tag('T',t+1,112,160,TU_PINK);
        text_center_hint(184,156,seq.mute>>t&1u?"MUTE":"ON",BK_LIGHT);
    }
}
static void bk_mutes_view(void) {bk_mixer(1);}
static uint32_t bk_placed(int i);
static void bk_chord_strip(int second)
{
    const int pos=bk_slot();
    text_center_hint(62,32,"< INVERT >",LS_LINE);
    if(second)text_center_hint(180,32,"DEGREE / SLOT",BK_INK);
    else{
        const int minor=hm_moves[bh.edit.move].minor;
        char key[24];
        s_cat(s_cat(key,NOTE_NAME[bh.edit.root%12]),minor?" MINOR":" MAJOR");
        text_center_hint(185,32,key,BK_INK);
    }
    for(int i=0;i<8;i++){
        const int x=5+29*i,on=i==pos,d=clampi((int)bh_at(i),0,8);
        const uint16_t ink=on?LS_HOLE:BK_LIGHT;
        cv_frame(x,49,27,45,3,on?TU_PINK:LS_QUIET,on?TU_PINK:LS_PANEL);
        if(on)for(int j=0;j<4;j++)cv_rect(x+10+j,95+j,7-2*j,1,TU_PINK);
        if(!d){cv_round(x+11,69,4,4,1,on?ink:LS_QUIET);continue;}
        const uint8_t ch=hm_chord(bh.edit,i);
        const char *root=NOTE_NAME[(ch&15)%12],*suffix=ui_label(hm_suffix,ch>>4);
        char a[24];
        s_cat(s_cat(a,root),suffix);
        /* Even the longest suffix takes 4*6-1 = 23 pixels inside
         * a 25 pixel field. No truncation or contact with the rim. */
        if(s_len(a)<=4)r3_print(x+14,55,a,1,4,ink,1);
        else{
            r3_print(x+14,53,root,1,2,ink,1);
            r3_print(x+14,64,suffix,1,4,ink,1);
        }
        const uint32_t notes=bk_placed(i);
        for(uint32_t w=notes;w;w>>=8){
            const int dy=clampi((int)(w&255)-(int)(notes&255),0,24);
            cv_rect(x+3+dy*15/24,85-dy/3,5,3,ink);
        }
        if(bh_pending())cv_rect(x+3,90,20,1,ink);
    }
    if(!second){
        if(bh_pending()){
            r3_icon(R3_YES,76,119,BK_GREEN);
            r3_label(128,116,"SEL > KEEP",BK_INK);
        }else{
            sg_button(55,119,B_HOME,LS_LINE);
            r3_label(85,116,">",BK_INK);
            cv_frame(98,109,32,20,3,LS_LINE,BK_BG);r3_label(114,116,"W2",BK_INK);
            r3_icon(R3_LOAN,150,119,TU_PINK);
            sg_role(ROLE_CHORD,175,119,15,TU_PINK,BK_BG);
        }
        if(bh_along())r3_icon(R3_FOLLOW,205,119,BK_GREEN);
        for(int i=0;i<HP_N;i++)cv_rect(120-5*HP_N+10*i,138,8,3,i==hm_place(bh.voice)+HP_LOW?TU_PINK:LS_LIP);
        return;
    }
    bk_halves(102);
    for(int i=0;i<16;i++){
        const int first=i<8,x=5+i*14+(first?0:6),d=first?i+1:clampi((int)bh_at(i-8),0,8);
        const int mark=first?d==(int)(bh.held?bh.degree:bh_at(pos)):i-8==pos;
        const uint16_t paper=mark?TU_PINK:first?BK_LIGHT:LS_PANEL,ink=mark||first?LS_HOLE:BK_LIGHT;
        cv_frame(x,121,13,57,2,mark||first?paper:LS_QUIET,paper);
        if(first){
            for(int j=0;j<3;j++)cv_rect(x+2+j,132+5*j,9-2*j,2,ink);
            char label[2]={(char)('0'+d),0};
            text_center_hint(x+6,157,label,ink);
        }else{
            if(bh.held)for(int j=0;j<4;j++)cv_rect(x+3+j,125+j,7-2*j,1,ink);
            if(d)cv_round(x+3,159-3*(d-1),7,12,2,mark?LS_HOLE:bk_degree[d]);
            else {cv_rect(x+3,163,7,1,ink);cv_rect(x+6,160,1,7,ink);}
        }
    }
}
static void bk_places_view(void)
{
    for(int i=0;i<NPROJ;i++){
        const int x=6+77*i,cx=x+36,on=i==bk.place,full=project_exists(i);
        const uint16_t ink=on?LS_HOLE:BK_LIGHT;
        cv_frame(x,35,73,90,5,on?TU_PINK:LS_QUIET,on?TU_PINK:LS_PANEL);
        bk_tag('W',i+1,cx,44,ink);
        sg_box(cx,89,20,ink);
        if(full)tu_shroom(cx,82,i==proj_slot?14:10,on?LS_HOLE:TU_PINK,ink);
        text_center_hint(cx,101,project_away(i)?"CARD":!full?"EMPTY":i==proj_slot?"CURRENT":"PROJECT",ink);
        if(on)for(int j=0;j<5;j++)cv_rect(cx-4+j,126+j,9-2*j,1,TU_PINK);
    }
    const int direct=bk_direct_save();
    const int saved=direct&&!ui.dirty&&bk.saved_at&&bk.place==proj_slot;
    const uint16_t col=saved?BK_GREEN:TU_PINK;
    sg_box(43,166,13,col);
    if(saved)cv_round(36,152,15,9,2,col);
    else cv_frame(36,138,15,11,2,col,BK_BG);
    bk_fit(143,145,ui.dirty?"NOT SAVED":saved?"SAVED":direct?"CURRENT":"OPTIONS",157,ui.dirty?BK_LIGHT:col);
    sg_button(63,196,B_SEL,col);
    text_center_hint(151,189,direct?"SAVE":"OPEN / SAVE",BK_LIGHT);
    sg_button(63,222,B_HOME,LS_LINE);
    text_center_hint(151,215,"BACK",LS_LINE);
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
        return h.cond?(int)h.cond:100;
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
static void ta_sign(int i,int x,int y,uint16_t c);
static void ta_view(void);
static void ta_ask_view(void);
static void bk_tiles(void)
{
    if(lst.open)return;
    if(!ui.ask&&!bk.menu&&!bk_map()&&!ta_on()&&(dp_deep()||learn.track||(ui.held&&dp.hold))){dp_tiles();return;}
    static const char *const label[][4]={
        {"","","",""},{"Tempo","Length","Swing","Level"},{"Pattern","Length","Speed","Swing"},
        {"Filter","Release","Shape","Space"},{"Pan","Space","Echo","Level"},{"","","",""},
        {"Key","Phrase","Notes","Scale"},{"Force","Length","Chance","Pitch"},
        {"Rhythm","More","Swing","Fill"},{"","","",""},{"","","",""},{"Grid","Pull","Bars","Level"},{"","","",""},{"","","",""},{"","","",""},{"","","",""}
    };
    static const uint8_t sign[][4]={
        {SG_NONE,SG_NONE,SG_NONE,SG_NONE},{SG_TEMPO,SG_LENGTH,SG_SWING,SG_LEVEL},
        {SG_PATTERN,SG_LENGTH,SG_DIVIDE,SG_SWING},{SG_FILTER,SG_TAIL,SG_WAVE,SG_SPACE},{SG_PAN,SG_SPACE,SG_ECHO,SG_LEVEL},
        {SG_NONE,SG_NONE,SG_NONE,SG_NONE},{SG_KEY,SG_PHRASE,SG_COLOR,SG_SCALE},{SG_FORCE,SG_GATE,SG_CHANCE,SG_PITCH},
        {SG_GROOVE,SG_GROOVE,SG_GROOVE,SG_GROOVE},{SG_FX,SG_FX,SG_FX,SG_FX},{SG_ARP,SG_ARP,SG_ARP,SG_ARP},
        {SG_REC,SG_REC,SG_REC,SG_LEVEL},{SG_MOVE,SG_MOVE,SG_MOVE,SG_MOVE},
        {SG_TUNE,SG_TUNE,SG_TUNE,SG_TUNE},{SG_SONG,SG_SONG,SG_SONG,SG_SONG},{SG_LIVE,SG_LIVE,SG_LIVE,SG_LIVE}
    };
    int t=sel_trk(),row=ta_on()?11:bk.module==2?6:bk.module==9?9:bk.module==8?10:bk.module>5?12:bk.module==3?13:bk.module==4?14:bk.module==5?15:bk.module?8:ui.held?7:bk.page;
    static const uint8_t roles[]={ROLE_KIT,ROLE_BASS,ROLE_LEAD,ROLE_CHORD};
    if(ui.ask||bk.menu||bk_map()||row==BK_PROJECT)return;  /* (the knobs do nothing there) */
    if(bk_second&&bk.module!=4&&bk_pending()){bk_yes_no(210);return;}
    const uint8_t *p=proj.trk[t].par;
    tpat_t *tp=tpat(t);
    for(int i=0;i<4;i++){
        char a[32]={0};
        int x=2+60*i,cx=x+28,v=0,max=127,id=sign[row][i],arg;
        const char *name=label[row][i],*value=a;
        uint16_t c=cap_ink[i];
        if(i&&((row==9&&!fx_kind(fx.v))||(row==10&&!ar_has(i))||(row==12&&mo_lfo()&&!lf_kind(mo.v))||(row==13&&!mel.kind)||(row==14&&!so_n()))){
            tu_oval(cx,202,7,7,0,LS_LIP);tu_oval(cx,202,5,5,0,BK_BG);r3_label(cx,222,"-",LS_LINE);
            continue;
        }
        if(bk_showing(i))cv_round(x,183,56,55,4,LS_PANEL);
        if(row==BK_START){
            tu_oval(cx,202,14,14,0,c);
            sg_role(roles[i],cx,202,15,LS_HOLE,c);
            r3_label(cx,223,bk_controls[0][i],BK_INK);
            continue;
        }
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
            if(!i){value=s->rhythm<0?"Mine":bg_styles[s->rhythm].name;v=s->rhythm+1;max=BG_N;}
            if(i==1){v=s->rhythm<0?0:s->more+1;max=BG_MORE;}
            if(i==2){v=s->swing;max=BG_SWING;}
            if(i==3){value=bg_often[s->fill];v=s->fill;max=3;}
        }else if(row==9){
            name=fx_word(i);
            if(!i){value=fx_kinds[fx_kind(fx.v)].name;v=fx_kind(fx.v);max=v==FX_OWN?FX_N:FX_N-1;}
            else {
                const int k=fx_kind(fx.v);
                v=fx_number(i);
                if(i==3)max=fx_kinds[k].top;
                if(i>=2&&k==FX_OWN&&EFX[fx.v[SL_EF]%NEF].kind[i-2]==EK_LIST)max=2;
                if(i==2&&fx_kinds[k].list){
                    int list=fx_kinds[k].list;
                    num_i(v,a);v=fx_place(list,v);max=fx_steps[list]-1;
                }
            }
        }else if(row==10){
            name=ar_word(i);
            int k=ar_kind(ar.v);
            if(!i){v=k;max=k==AR_OWN?AR_N:AR_N-1;}
            else if(i==1&&k!=AR_STRUM){v=ar_speed();max=AR_SPEEDS-1;}
            else if(i==2&&k==AR_STRUM){v=ar.v[AV_PAT]&3;max=3;}
            else {v=ar_number(i);max=i==1?63:i==2?4:127;}
            if(ar_value(i))value=ar_value(i);
        }else if(row==12){
            name=mo_word(i);v=mo_at(i);max=mo_top(i);
            if(mo_value(i))value=mo_value(i);
        }else if(row==13){
            name=ml_word(i);v=ml_number(i);max=ml_max(i);
            if(ml_value(i))value=ml_value(i);
        }else if(row==14){
            name=so_word(i);v=so_at(i);max=so_top(i);value=so_value(i);
        }else if(row==15){
            name=lv_word(i);v=lv_at(i);max=lv_top(i);
            if(lv_value(i))value=lv_value(i);
        }else if(row==11){
            if(!i){value=ta_names[ta_grid()];v=ta_grid();max=TA_GRIDS-1;}
            if(i==1){if(!ta_grid())name="-";v=ta_pull();max=100;}
            if(i==2){v=ta_long(t,cur_pat(t));max=16;if(!v)name="-";}
            if(i==3)v=p[TP_LEVEL];
        }
        if(!a[0]&&value==a)num_i(v,a);
        arg=id==SG_PHRASE?(int)(bh.edit.degrees&0x7fffffff):id==SG_LENGTH?clampi((v+3)/4,1,64):v;
        int part=max>0?clampi(v,0,max):0;
        if((row==BK_GRID&&i==3)||(row==BK_OVERVIEW&&i==2)){part=clampi(v+99,0,198);max=198;}
        if(name[0]=='-')continue;                          /* (nothing to turn there) */
        if(!i && ((id==SG_FX&&!fx_kind(fx.v))||(id==SG_ARP&&!ar_kind(ar.v))||
                   (id==SG_MOVE&&mo_lfo()&&!lf_kind(mo.v))))r3_icon(R3_OFF,cx,202,c);
        else if(id==SG_GROOVE)bg_sign(i,cx,201,c);
        else if(id==SG_FX)fx_sign(i,cx,201,c);
        else if(id==SG_ARP)ar_sign(i,cx,201,c);
        else if(id==SG_MOVE)mo_sign(i,cx,201,c);
        else if(id==SG_TUNE)ml_sign(i,cx,200,c);
        else if(id==SG_SONG)so_sign(i,cx,201,c);
        else if(id==SG_LIVE)lv_sign(i,cx,201,c);
        else if(id==SG_REC)ta_sign(i,cx,200,c);
        else if(id==SG_TEMPO)r3_text(cx,194,value,2,4,c);
        else sg_draw(id,cx,201,arg,id==SG_LENGTH?clampi(arg,16,64):max,c);
        r3_text(cx,218,name,1,9,LS_LINE);
        if(id!=SG_TEMPO)r3_text(cx,229,value,1,9,c);
        for(int j=0;j<11;j++)cv_rect(cx-21+4*j,182,3,2,j*max<part*11?c:LS_RAIL);
        if(bk_showing(i))cv_rect(cx-18,185,36,1,c);

    }
}
static uint32_t bk_placed(int i)                           /* the notes of the song's chord there, 0 none */
{
    return bh_at(i)?bh_at(i)==8?hm_upper(hm_placed(hm_chord(bh.edit,i),bh.edit,bh.voice)):hm_placed(hm_chord(bh.edit,i),bh.edit,bh.voice):0;
}
/* Keep the destructive target fixed at the outside edge, even when it is off. */
static void bk_map_view(void)
{
    const int grid=bk.page==BK_GRID&&!bk.module;
    int bin=bk_bin();
    static const char *const what[]={"EMPTY","TRACK","DRUM","CHORDS","FX","ARP","LFO","SONG"};
    for(int i=0;i<NTRK;i++){
        const int x=ls_wide_tab(i);
        bk_post(i);
        cv_round(x-9,60,18,16,2,LS_PANEL);
        bk_tag('B',i+1,x,64,seq.mute>>i&1u||pat_none(i)?LS_QUIET:BK_LIGHT);
        if(i==sel_trk())cv_rect(x-7,75,14,2,TU_PINK);
    }
    for(int i=0;i<5;i++){
        const int x=20+38*i,on=bk.module==i+1;
        const uint16_t ink=on?LS_HOLE:TU_PINK;
        cv_frame(x-17,81,35,41,4,on?TU_PINK:LS_QUIET,on?TU_PINK:LS_PANEL);
        r3_icon(R3_GROOVE+i,x,95,ink);
        bk_tag('W',i+1,x,109,on?LS_HOLE:BK_LIGHT);
    }
    const uint16_t alert=bin?BK_NO:LS_LIP;
    cv_frame(195,81,43,82,4,alert,LS_PANEL);
    r3_label(217,89,what[bin],bin?BK_INK:LS_LIP);
    if(bin==BIN_SOUND)sg_kit(sel_dsound(),217,109,1,BK_INK);
    else if(bin==BIN_NOTES)bk_tag('T',sel_trk()+1,217,105,BK_INK);
    else if(bin)r3_icon(bin==BIN_CHORDS?R3_CHORDS:bin==BIN_SONG?R3_SONG:R3_REMOVE,217,109,BK_INK);
    sg_trash(217,130,1,alert);
    r3_label(217,147,"W16",alert);
    if(grid)for(int i=0;i<3;i++){
        const int x=33+63*i,ready=bk_light(BLACK_K[8+i],BK_HOME,0,0);
        const uint16_t c=ready?BK_LIGHT:LS_QUIET;
        cv_round(x-29,126,59,37,3,ready?LS_BED:LS_PANEL);
        r3_icon(R3_COPY+i,x-14,137,c); bk_tag('B',9+i,x+10,134,c);
        r3_label(x,151,!i?"COPY":i==2?"DOUBLE":quick_clip.kind?"PASTE":"EMPTY",c);
    }else{
        static const uint8_t buttons[]={B_ENV,B_LFO,B_ARP,B_FX};
        for(int i=0;i<4;i++)sg_button(24+47*i,144,buttons[i],LS_LINE);
    }
    for(int i=0;i<2;i++){
        const uint16_t c=!recording()&&undo.valid&&!!undo.redo==i?BK_INK:LS_LIP;
        r3_icon(i?R3_REDO:R3_UNDO,18+118*i,177,c);
        r3_label(68+118*i,173,i?"PLAY REDO":"REC UNDO",c);
    }
    for(int i=0;i<4;i++){
        const int x=30+60*i;
        cv_round(x-26,193,52,40,3,LS_PANEL);
        r3_icon(R3_RESET,x,206,cap_ink[i]);
        bk_tag('K',i+1,x,221,BK_LIGHT);
    }
}
/* One grid for both levels. The second SEQ lends the keys to this grid, without
 * altering their contents, row positions, or transport. */
enum { BK_LINES = 6 };
static void bk_grid_view(void)
{
    const int t=sel_trk(),kit=sel_drum(),me=sel_dsound(),first=clampi(me-2,0,NDRUM-BK_LINES);
    const tpat_t *tp=sel_tpat();
    if(pat_none(t)){
        sg_turn(88,84,26,0,1);
        sg_draw(SG_PATTERN,160,84,1,8,cap_ink[0]);
        return;
    }
    const int fy=bk_second?164:36,head=playing()?eng_step[t]:ui.rec_armed?ui.cursor:-1;
    char a[32];
    char *end=num_i(ui.bar+1,s_cat(a,bk_second?"< ":""));
    end=num_i(bar_last()+1,s_chr(end,'/'));
    if(bk_second)s_cat(end," >");
    r3_label(35,fy,a,BK_INK);
    for(int i=0,n=bar_last()+1;i<n&&i<8;i++)
        cv_rect(11+6*i,fy+9,4,2,i==(ui.bar&7)?TU_PINK:LS_QUIET);
    if(bk_pair(t))for(int i=0;i<2;i++){
        const int x=72+18*i,on=(cur_pat(t)&1)==i;
        cv_round(x,fy-2,16,11,2,on?TU_PINK:LS_KEY);
        for(int j=0;j<=i;j++)cv_rect(x+(i?4:7)+5*j,fy+2,3,3,on?LS_HOLE:LS_LINE);
    }
    if(kit)bk_fit(177,fy-4,sel_dsound_name(),109,BK_INK);
    else r3_label(186,fy,bk_second?"W1 - W16":"NOTES",BK_INK);
    int lo=127,hi=0;
    for(int i=0;i<16&&!kit;i++){
        const int at=step_shown(i);if(at>=tp_len(tp))break;
        const step_t *st=ui_step(tp,at);
        for(int j=0;j<SN&&st->note[j];j++){if(st->note[j]<lo)lo=st->note[j];if(st->note[j]>hi)hi=st->note[j];}
    }
    if(bk_second&&kit)for(int i=0;i<NDRUM;i++){
        const int x=15+21*i,on=i==me;
        cv_round(x-9,31,19,21,3,on?TU_PINK:LS_PANEL);
        sg_kit(i,x,40,1,on?LS_HOLE:BK_LIGHT);
        if(bk_light(BLACK_K[i],BK_STEPS,0,0)>=2)cv_rect(x-5,49,11,2,on?LS_HOLE:LS_LINE);
    }
    if(bk_second&&!kit){
        if(!ui.held&&(plat_ms()-ui.act_t)/(2u*(unsigned)tu_bars())%2u&&!seq.rec){
            r3_label(120,38,"STEP + SELECT = EDIT",BK_INK);
            cv_rect(60,47,24,2,TU_PINK); /* underline the control to keep down */
        }else r3_label(120,38,ui.held?"HOLD + K1 - K4":"TAP A STEP",BK_INK);
    }
    for(int i=0;i<4;i++)cv_round(22+54*i,54,52,78,2,i&1?LS_PANEL:LS_TAPE);
    if(kit){
        cv_rect(2,54+13*(me-first),234,13,LS_BED);
        cv_round(2,54+13*(me-first),18,13,2,TU_PINK);
        for(int r=0;r<BK_LINES;r++)sg_kit(first+r,11,60+13*r,1,first+r==me?LS_HOLE:BK_LIGHT);
        for(int j=0;j<4;j++){
            if(first)cv_rect(21-j,52+j,2*j+1,1,LS_LINE);
            if(first<NDRUM-BK_LINES)cv_rect(21-j,135-j,2*j+1,1,LS_LINE);
        }
    }
    for(int i=0;i<16;i++){
        const int sh=step_shown(i),x=23+54*(i/4)+13*(i%4),valid=sh<tp_len(tp);
        const int now=valid&&sh==head,held=(ui.held>>i)&1u;
        const step_t *s=valid?ui_step(tp,sh):0;
        const int hit=s&&(kit?kit_has(s,me+1):!step_empty(s));
        if(s&&kit)for(int r=0;r<BK_LINES;r++){
            const int d=first+r,y=56+13*r;
            if(kit_has(s,d+1))cv_round(x+1,y,9,9,1,d==me?TU_PINK:BK_LIGHT);
            else if(!(i%4))cv_frame(x+2,y+1,7,7,1,LS_LINE,LS_HOLE);
            else cv_rect(x+3,y+3,5,3,LS_QUIET);
        }
        if(s&&!kit){
            if(!hit)cv_frame(x+2,89,7,7,1,LS_LINE,LS_HOLE);
            for(int j=0;j<SN&&s->note[j];j++){
                const int y=hi>lo?121-64*(s->note[j]-lo)/(hi-lo):89;
                cv_round(x,y,11,7,1,TU_PINK);
            }
        }
        if(now)cv_rect(x+11,54,2,78,BK_GREEN);
        if(!bk_second)continue;
        const int k=5+i*14+(i/4)*2;
        cv_round(k,137,13,24,2,!valid?LS_PANEL:held?TU_PINK:BK_LIGHT);
        if(hit)cv_round(k+2,144,9,13,2,LS_HOLE);
        else if(valid)cv_rect(k+5,153,3,3,LS_HOLE);
        if(valid&&kit&&!hit&&!step_empty(s))cv_rect(k+4,145,5,3,LS_HOLE);
        if(now)cv_rect(k,134,13,2,BK_GREEN);
        if(held)cv_rect(k+4,149,5,3,hit?TU_PINK:LS_HOLE);
    }
    if(bk_second)for(int i=0;i<11;i++){
        const int x=bk_black(i,4,14)+2*((BLACK_K[i]-i)/4);
        cv_round(x-4,137,9,6,1,LS_HOLE);
        if(kit&&i==me)cv_rect(x-2,138,4,3,TU_PINK);
    }
}
static void sg_wrench(int x,int y,int big,uint16_t c,uint16_t on)
{
    const int r=big?7:5,l=big?9:6;
    cv_linef(x-l,y+l,x+l/2,y-l/2,c,big?5.0f:3.5f);
    tu_oval(x+r-1,y-r+1,r,r,0,c);
    for(int i=0;i<r;i++)cv_rect(x+r-2+i,y-r-i,r+1,3,on);   /* (its mouth) */
}
static void bk_menu_sign(int i,int x,int y,uint16_t c,uint16_t on)   /* one thing to choose, on its card */
{
    if(bk.menu==BK_MODULES){
        if(i)sg_role(SG_HARMONY,x,y,28,(bk.hidden&2)?BK_EDGE:c,on);
        else bg_icon(x,y,(bk.hidden&1)?BK_EDGE:c);
    }else if(bk.menu==BK_SLOT){
        sg_box(x,y+20,16,c);
        tu_shroom(x,y+(i?12:-4),9,on==TU_PINK?BK_BLACK:TU_PINK,TU_CREAM);
        sg_arrow(x+28,y,i?2:-2,c);                         /* in, or out */
    }else if(bk.menu==BK_DETAILS){
        if(bk.module==2&&!i){                              /* the bass along with the chords, or no more */
            sg_bass_too(x,y,bh_along(),c,on);
        }else if(bk.module==2&&i==1){                      /* its notes close together, or wide apart */
            const int wide=!hm_wide(bh.voice);
            for(int j=0;j<3;j++)cv_round(x-13,y-2+(j-1)*(wide?16:8),27,wide?6:5,2,c);
        }else if(i==3){                                    /* away with it */
            sg_trash(x,y,2,c);
        }else sg_sleep(x-7,y+16,12);
    }else switch(i){
    case 0:sg_role(SG_HARMONY,x,y,18,c,on);break;
    case 1:sg_button(x,y,B_SEQ,on);break;
    case 2:sg_button(x,y,B_EDIT,on);break;
    case 3:sg_button(x,y,B_GLO,on);break;
    case 5:sg_wrench(x,y,1,c,on);break;                      /* the tools of this page; the workshop */
    default:sg_trash(x,y,2,c);                             /* away with the track's notes */
    }
}
static void sg_song(int x,int y,uint16_t c);
static const uint8_t bk_fan[11]={11,31,51,75,95,119,139,159,183,203,227};
#include "baukasten_deep_view.c"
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
            sg_box(120,92,20,BK_INK);tu_shroom(120,80,11,TU_PINK,TU_CREAM);sg_arrow(160,62,1,BK_NO);
            tu_shroom(192,90,9,TU_PINK_DIM,BK_EDGE);
        }else if(ui.ask_yes==ta_yes){
            ta_ask_view();
        }else if(dp_deep()){
            dp_ask_view();
        }else if(ui.ask_yes==bh_take){
            sg_role(SG_HARMONY,100,66,40,BK_INK,BK_BG);sg_draw(SG_BASS,160,72,bh.bass,2,BK_INK);
        }else{                                             /* one mushroom takes the other's box */
            sg_box(120,94,20,BK_INK);tu_shroom(120,84,11,TU_PINK_DIM,BK_EDGE);
            tu_shroom(76,58,11,TU_PINK,TU_CREAM);sg_arrow(100,56,1,BK_INK);
        }
        bk_yes_no(120);
        return;
    }
    if(bk.menu==BK_ADD){
        if(bk.pending==1)bg_icon(112,62,BK_INK);
        else sg_role(SG_HARMONY,110,64,48,BK_INK,BK_BG);
        cv_rect(160,62,20,5,BK_GREEN);cv_rect(168,54,5,20,BK_GREEN);
        bk_yes_no(120);
        return;
    }
    bk_yes_no(120);
}

static void bk_tools(void)
{
    static const char *const main[]={"MODULES","SEQ","EDIT","GLO","CLEAR","TOOLS"};
    const int n=bk_rows(),cols=n>4?3:n>2?2:n,width=234/cols;
    for(int i=0;i<n;i++){
        int hot=bk.row==i,x=3+(i%cols)*width,y=(n>2?36:56)+(i/cols)*61,cx=x+width/2;
        uint16_t paper=hot?TU_PINK:LS_PANEL,ink=hot?LS_HOLE:BK_INK;
        const char *s=main[i];
        if(bk.menu==BK_SLOT)s=i?"SAVE HERE":"OPEN";
        if(bk.menu==BK_MODULES)s=bk.hidden>>i&1u?"HIDDEN":"ON";
        if(bk.menu==BK_DETAILS)s=bk.module==1?"HIDE":i==0?(bh_along()?"BASS ON":"BASS"):i==1?(hm_wide(bh.voice)?"CLOSE":"WIDE"):i==2?"HIDE":"REMOVE";
        if(bk.menu==BK_MENU&&i==4)s=bk_bin()?"CLEAR":"EMPTY";
        cv_frame(x+2,y,width-4,56,4,hot?TU_PINK:LS_LIP,paper);
        if(bk.menu==BK_SLOT)r3_icon(i?R3_SAVE:R3_LOAD,cx,y+20,ink);
        else bk_menu_sign(i,cx,y+21,ink,paper);
        r3_label(cx,y+43,s,ink);
    }
    bk_yes_no(174);
    r3_text(120,203,"< SELECT >",2,10,BK_INK);
    r3_label(120,225,bk.menu==BK_SLOT?"PROJECT":"TOOLS",LS_LINE);
}


static void bk_say_view(void)
{
    int b,id=bk_msg(&b),blink=plat_ms()/250u&1u;
    if(id==MS_WAY){                                        /* not now: first this button */
        sg_cross(64,64,14,BK_NO);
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
    case MS_KNOB:{
        /* K3 moves the pattern back towards 1/16 from either side. */
        int dir=b==EN_K3&&tpat(sel_trk())->scale>TS_1?-1:1;
        sg_turn(120,70,28,b-EN_K1,dir);break;
    }
    case MS_EMPTY:sg_box(120,98,26,BK_MID);break;
    case MS_CARD:cv_round(102,40,38,58,5,BK_INK);for(int i=0;i<4;i++)cv_rect(107+8*i,45,5,13,BK_BG);sg_cross(152,84,9,BK_NO);break;
    case MS_REC:
        tu_oval(64,72,16,16,0,blink?BK_RED:RGB(132,33,41));
        for(int i=0;i<4;i++)cv_round(108+22*i,52,19,46,6,i==1&&blink?BK_LIGHT:TU_PINK);
        tu_hand(139,64+(blink?0:8));
        break;
    case MS_UNDO:case MS_REDO:
        for(int i=0;i<3;i++)sg_back(94+26*i,72,id==MS_UNDO?1:-1,i==(id==MS_UNDO?0:2)?BK_INK:BK_MID);
        break;
    case MS_TRASH:sg_trash(120,78,4,BK_INK);break;
    case MS_COPY:cv_round(92,44,36,44,5,BK_MID);cv_frame(110,56,36,44,5,BK_BG,BK_INK);tu_shroom(128,88,10,TU_PINK,TU_CREAM);break;
    case MS_SOUND:                                         /* another sound: its instrument and its name */
        for(int i=0;i<22;i++){
            const int h=2+((i*7+ui.preset_i)%18);
            cv_rect(10+i*3,71-h,1,2*h,LS_LINE);cv_rect(229-i*3,71-h,1,2*h,LS_LINE);
        }
        tu_oval(120,70,33,33,0,TU_PINK);
        sg_role(sg_role_of(sel_trk()),120,70,43,LS_HOLE,TU_PINK);
        r3_label(120,107,"< PRESETS >",LS_LINE);
        break;
    default:sg_cross(120,70,20,BK_NO);
    }
    bk_fit(120,118,ui.msg[0],220,id==MS_SOUND?BK_INK:BK_MID);
}
static void bk_name(int x,int y,const char *s,int width)   /* a sound's, as big as there is room for */
{
    char a[24];int n=0;
    while(n<23 && s[n]){a[n]=s[n];n++;}
    a[n]=0;
    if(text_w(&FONT_M,a)<=width){cv_text(x,y,&FONT_M,a,BK_INK);return;}
    while(n && text_w(&FONT_B,a)>width)a[--n]=0;
    cv_text(x,y+2,&FONT_B,a,BK_INK);
}
static void bk_head(void)
{
    static const char *const pages[]={"START","HOME","SEQ","EDIT","GLO","SAVE"};
    static const char *const parts[]={"","GROOVE","HARMONY","MELODY","SONG","LIVE","ENV","LFO","ARP","FX"};
    static const char *const second[]={"","STEPS","MUTE","SLOTS","CHORDS","TRACKS","PARTS","MORE"};
    const int t=sel_trk(),map=bk_map(),deep=dp_deep()||learn.track||(ui.held&&dp.hold),two=bk_second&&!bk.menu&&!ui.ask&&!lst.open&&(!deep||map);
    const char *name=ta_on()?"REC":bk.module<10&&bk.module?parts[bk.module]:pages[bk.page];
    if(deep){
        static const char *const title[]={"EDIT","GLO","ENV","LFO","ARP","FX","GROOVE","HARMONY","SONG","LIVE","SETUP"};
        name=ui.held?"STEP":learn.track?"LEARN":dp.front<sizeof title/sizeof *title?title[dp.front]:"DETAIL";
    }
    if(lst.open)name="LIST";
    if(!bk.page&&!map){
        r3_text(38,7,"MYCEL",2,5,BK_INK);r3_icon(R3_SPARK,81,13,TU_PINK);
    }else{
        cv_round(5,3,40,21,4,TU_PINK);
        sg_role(sg_role_of(t),15,13,15,LS_HOLE,TU_PINK);
        bk_tag('T',t+1,34,10,LS_HOLE);
        if(two){
            r3_icon(R3_LOAN,57,13,TU_PINK);
            name=map?(!bk.module&&bk.page==BK_GRID?"TOOLS":"TRACKS"):second[bk_mode()];
            r3_label(70+3*s_len(name),10,name,TU_PINK);
        }else r3_label(53+3*s_len(name),10,name,BK_INK);
    }
    if(ta_on()&&seq.rec_wait)r3_label(134,10,"ARM",BK_RED);
    else if(!map && bk_pending()&&!ui.ask){
        cv_frame(116,5,35,17,3,TU_PINK,BK_BG);r3_label(134,10,"TRY",TU_PINK);
    }else if(two)r3_label(134,10,map?"HOME":"KEYS",LS_LINE);
    else for(int i=0;i<4;i++)cv_round(115+9*i,10,6,6,2,playing()&&(seq.bar16/4&3)==i?BK_GREEN:BK_EDGE);
    r3_icon(R3_NOTE,162,13,LS_LINE);
    char a[12];num_s(proj.tempo_x10/10,a);r3_label(182,10,a,BK_INK);
    if(playing())r3_icon(R3_PLAY,205,13,BK_GREEN);
    else cv_round(200,8,11,11,2,LS_LIP);
    tu_oval(226,13,6,6,0,seq.rec||seq.rec_wait?BK_RED:LS_QUIET);
    if(!seq.rec||seq.rec_wait)tu_oval(226,13,4,4,0,BK_BG);
    cv_rect(5,27,230,1,LS_LIP);
    if(!map&&!ui.ask&&!bk.menu&&!lst.open)dp_dashes();
}
/* Same eight columns as the black track keys in GLO and on the HOME map. */
static void bk_home_view(void)
{
    for(int i=0;i<NTRK;i++){
        const int x=ls_wide_tab(i),hot=i==sel_trk(),muted=((seq.mute|seq.sb_mute)>>i)&1u;
        const int none=pat_none(i),bass=seq_bk_bass(&seq,i);
        const uint16_t c=muted?LS_LIP:hot?TU_PINK:BK_INK;
        bk_post(i);
        cv_round(x-10,61,20,81,2,hot?LS_TAPE:LS_PANEL);
        if(!none){
            const tpat_t *tp=tpat(i);
            for(int j=0;j<16;j++){
                const int at=eng_step[i]/16*16+j,y=62+j*4;
                if(at>=tp_len(tp))break;
                if(!step_empty(ui_step(tp,at)))cv_rect(x-7,y,14,3,c);
                else cv_rect(x-2,y,4,2,hot?TU_PINK_DIM:LS_KEY);
                if(playing()&&at==eng_step[i])cv_rect(x-10,y+2,20,2,BK_GREEN);
            }
        }else if(bass)r3_icon(R3_FOLLOW,x,94,c);
        if(muted){cv_round(x-9,83,18,19,3,LS_HOLE);r3_icon(R3_MUTE,x,92,c);}
        bk_tag('B',i+1,x,131,c);
    }
}

static void bk_mix_view(void) {bk_mixer(0);}
static void bk_sound_view(void)
{
    const int t=sel_trk();
    const uint8_t *par=proj.trk[t].par;
    bk_name(8,32,sel_drum()?sel_dsound_name():proj.trk[t].name,151);
    for(int i=0;i<3;i++)cv_rect(8,64+i*25,224,1,LS_TAPE);
    const int active=bk_showing(1);
    const int k=active?1:0;
    const char *name=sel_drum()?tp_info_par(bk_param(k),par)->name:bk_controls[BK_SOUND][k];
    r3_text(188,37,name,1,9,cap_ink[k]);
    sg_knob(222,44,11,BK_EDGE,(int)(ui.preset_i&15u),15);  /* PRESETS: another one */
    /* the sound's hill: K1 its rise and height, K2 how it runs out */
    const int cut=par[bk_param(0)],tail=clampi(par[bk_param(1)],0,127),peak=23+cut*110/127,end=peak+12+tail*(220-peak)/127;
    for(int x=8;x<end;x++){
        const int h=x<peak?54*(x-8)/(peak-8):54*(end-x)/(end-peak);
        if(!(x%3))cv_rect(x,138-h,1,h,x<peak?LS_RAIL:LS_TAPE);
    }
    cv_rect(8,138,224,2,BK_DIM);
    cv_linef(8,138,peak,84,cap_ink[0],3.0f);cv_linef(peak,84,end,138,cap_ink[1],3.0f);
    tu_oval(end,138,4,4,0,cap_ink[1]);
    tu_shroom(peak,83,12,TU_PINK,TU_CREAM);
    if(bk_showing(0)||active){
        int n=par[bk_param(k)],x=peak>110?peak-44:peak+44;
        char a[12];num_i(n,a);
        cv_round(x-21,89,42,22,4,TU_PINK);r3_text(x,93,a,2,3,LS_HOLE);
    }
}
static void bk_main(const uint8_t *level)
{
    if(bk_map())bk_map_view();
    else if(ui.ask||(bk.menu&&!bk_saying())){
        if(ui.ask||bk.menu==BK_ADD){
            cv_oy+=26;bk_menu_view();cv_oy-=26;
            r3_label(120,39,ui.ask?ui.ask_q:"ADD?",BK_INK);
            r3_text(120,200,ui.ask?"CONFIRM?":"ADD?",2,12,BK_INK);
        }else bk_tools();
    }
    else if(bk_saying()&&!lst.open){const int o=bk_wide()?26:8;cv_oy+=o;bk_say_view();cv_oy-=o;}
    else if(ta_on()){
        ta_view();
        if(seq.rec_wait){cv_round(66,128,108,17,3,LS_HOLE);r3_label(120,133,"PLAY FIRST NOTE",BK_INK);}
    }
    else if(lst.open)dp_list_view();
    else if(dp_deep()||learn.track||(ui.held&&dp.hold))dp_view(level);
    else if(bk.module==2)bk_chord_strip(bk_second);
    else if(bk.module==1)bg_view();
    else if(bk.module==3)ml_view();
    else if(bk.module==9)fx_view();
    else if(bk.module==8)ar_view();
    else if(bk.module>5)mo_view();
    else if(bk.module==4)so_view();
    else if(bk.module==5)lv_view();
    else if(!bk.page){
        static const uint8_t roles[]={ROLE_KIT,ROLE_BASS,ROLE_LEAD,ROLE_CHORD};
        for(int i=0;i<4;i++){
            int x=30+60*i;
            cv_linef(120,112,x,138,LS_LIP,1.f);
            tu_oval(x,138,2,2,0,bk.focus==i?cap_ink[i]:TU_PINK);
        }
        if(bk.focus<4)sg_role(roles[bk.focus],120,73,60,cap_ink[bk.focus],BK_BG);
        else{
            tu_shroom(120,110,40,TU_PINK,TU_CREAM);
            for(int i=-1;i<=1;i+=2){
                tu_shroom(120+66*i,102,14,TU_PINK,TU_CREAM);
                r3_icon(R3_SPARK,120+57*i,52,LS_LINE);
                cv_rect(118+5*i,94,3,6,LS_HOLE);
            }
        }
        sg_button(120,122,B_SEL,TU_PINK);

    }else if(bk.page==BK_GRID)bk_grid_view();
    else if(bk.page==BK_SOUND)bk_sound_view();
    else if(bk.page==BK_PROJECT)bk_places_view();
    else if(bk.page==BK_MIX){if(bk_second)bk_mutes_view();else bk_mix_view();}
    else bk_home_view();
    bk_head();
}
#include "baukasten_tape_view.c"
static void tu_draw(void);
#include "baukasten_hint.h"
static void bk_draw(void)
{
    if(tu.on){tu_draw();return;}
    tu_turn_phase=(playing()?seq.bar16:plat_ms()/((unsigned)tu_bars()/16u))&7u;
    mo_watch();
    bk_stage();
    if(lst.open){
        dp_list_scroll();
#if LOOM_CARD
        if(cfb.on)fb_names();
#endif
    }
    uint8_t levels[NKEYS];
    const int hint=bk_hint();
    bk_lights(levels,bk_cue_button(hint));
    uint32_t sig=hash_u(hash_pair(sp_in_t,ui.act_t),(uint32_t)bk_second);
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
    if(!bk.module&&bk.page==BK_PROJECT)sig=hash_u(sig,bk.saved_at);
    sig=hash_u(sig,bk_pending() | (ui.ask<<1) | (bk.loan<<2) | (!!quick_clip.kind<<4));
    if(ta_on()){
        sig=hash_u(sig,0x4d540000u|(uint32_t)ta.turn<<8|(uint32_t)seq.rec_wait);
        sig=hash_u(sig,proj.swing|(uint32_t)tpat(sel_trk())->nst<<8|(uint32_t)tpat(sel_trk())->scale<<16|(uint32_t)proj.trk[sel_trk()].par[TP_LEVEL]<<24);
    }
    int turned=0;
    for(int i=0;i<4;i++)turned|=bk_showing(i)<<i;
    uint32_t key=0, tiles=hash_u(sig,turned);
    if(!bk.module&&bk.page==BK_SOUND)sig=tiles; /* also expire the value over the filter */
    if(bk_saying() || (bk.page==BK_GRID && pat_none(sel_trk())))sig=hash_u(sig,tu_turn_phase | plat_ms()/250u<<3);
    if(playing())sig=hash_u(sig,eng_step[0]/4 | seq.bar16/4<<8);
    sig=hash_u(sig,bk_keys_now());
    if(bk.module==2)sig=hash_u(sig,bh.voice|bh.edit.root<<8|bh.edit.move<<16|bh.edit.color<<24);
    for(int i=0;i<NKEYS;i++)key=hash_u(key,levels[i]);
    if(dp_deep()||lst.open||learn.track||(ui.held&&dp.hold)){
        const uint32_t deep=dp_sig();
        if(dp_deep()&&dp_now().page<NPAGES&&slot_pg(dp_now().page)>=0)sig=hash_u(sig,tu_turn_phase);
        sig=hash_u(sig,deep);tiles=hash_u(tiles,deep);
    }
    sig=hash_u(sig,(uint32_t)ls_look|(uint32_t)ui.rec_armed<<4|(uint32_t)ui.cursor<<8|(uint32_t)dp.hold<<16|(uint32_t)(ui.held!=0)<<24);tiles=hash_u(tiles,(uint32_t)ls_look);
    if(!bk.module && bk.page==BK_OVERVIEW)
        for(int i=0;i<NTRK;i++)sig=hash_u(sig,eng_step[i]);
    if(bk.module==1){
        int at;
        sig=hash_u(sig,(unsigned)bg_bar_shown(&at)<<5);
        sig=hash_u(sig,(unsigned)(at+1)|(unsigned)(uint8_t)bg.set.rhythm<<8|(unsigned)bg.set.more<<16|(unsigned)bg.set.fill<<20|(unsigned)bg_pending()<<24);
        tiles=hash_u(tiles,hash_pair((uint32_t)bg.set.swing,(uint32_t)(uint8_t)bg.set.rhythm|(uint32_t)bg.set.more<<8|(uint32_t)bg.set.fill<<12));
        if(!bg.learnt)tiles=hash_u(tiles,tu_turn_phase);
    }
    if(bk.module==3){
        sig=hash_u(sig,ml_sig()+ml_live());tiles=hash_u(tiles,ml_sig());
        if(!mel.learnt)tiles=hash_u(tiles,tu_turn_phase);
    }
    if(bk.module==9){
        sig=hash_u(sig,fx_sig());tiles=hash_u(tiles,fx_sig());
        if(!fx.learnt)tiles=hash_u(tiles,tu_turn_phase);
        if(!fx_kind(fx.v))sig=hash_u(sig,tu_turn_phase);
    }
    if(bk.module==8){
        sig=hash_u(sig,ar_sig());tiles=hash_u(tiles,ar_sig());
        if(!ar.learnt)tiles=hash_u(tiles,tu_turn_phase);
        if(!ar_kind(ar.v))sig=hash_u(sig,tu_turn_phase);
    }
    if(bk.module==6||bk.module==7){
        sig=hash_u(sig,mo_sig()+mo_live());tiles=hash_u(tiles,mo_sig());
        if(mo_lfo()&&!mo.learnt)tiles=hash_u(tiles,tu_turn_phase);
        if(mo_lfo()&&!lf_kind(mo.v))sig=hash_u(sig,tu_turn_phase);
    }
    sig=hash_u(sig,(uint32_t)seq.sb_mute|(uint32_t)seq.sg_at<<8|(uint32_t)so_had()<<12);
    if(bk.module==4){
        sig=hash_u(sig,so_sig()+so_live());tiles=hash_u(tiles,so_sig());
        if(!so.learnt)tiles=hash_u(tiles,tu_turn_phase);
        if(!so_n())sig=hash_u(sig,tu_turn_phase);
    }
    if(bk.module==5){
        sig=hash_u(sig,lv_sig()+lv_live());tiles=hash_u(tiles,lv_sig());
        if(!lv.learnt)tiles=hash_u(tiles,tu_turn_phase);
    }
    if(ta_on()){
        sig=hash_u(sig,eng_step[sel_trk()]);
        if(seq.rec_wait||ta_round(ta_chords())>ta_long(sel_trk(),cur_pat(sel_trk())))sig=hash_u(sig,tu_turn_phase);
    }else if(!bk.module && bk.page==BK_GRID) sig=hash_u(sig,eng_step[sel_trk()]);
    if(bk_mode()==BK_STEPS)sig=hash_u(sig,(plat_ms()-ui.act_t)/(2u*(unsigned)tu_bars())%2u);
    key=hash_u(key,hint);
    if(hint==TIP_MORE||hint==TIP_BACK||hint==TIP_PRESET)key=hash_u(key,tu_turn_phase);
    /* Keyboard and knobs use different strips. Avoid a full LCD transfer
     * on every sequencer tick, especially on PLAY over a held chord. */
    for(int y=0;y<240;y+=CV_ROWS){
        const uint32_t all=hash_pair(sig,key),band=bk_wide()?hash_u(all,tiles):y>=180?tiles:y>=120?all:sig;
        if(ui.sig[y/CV_ROWS]==band)continue;
        ui.sig[y/CV_ROWS]=band;
        strip_begin(240,y,BK_BG);
        if(y<148||bk_wide())bk_main(levels);
        if(!bk_wide()&&y+CV_ROWS>148&&y<180){
            if(hint)bk_hint_strip(hint);
            else bk_keys(levels);
        }
        if(y+CV_ROWS>180)bk_tiles();
        cv_blit(0,y);
    }
}
