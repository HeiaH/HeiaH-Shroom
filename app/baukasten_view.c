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
    if(mode==BK_BIN)return bin_has(w,b)?3:b>=0&&bin_kind()==BIN_SOUND?b==sel_dsound()?2:1:0;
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
static void bk_lights(uint8_t *level)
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
    else if(bk_mode()==BK_BIN)bright|=HOME_BIT|(bin_all_has()?1u<<B_SEL:0);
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
/* The keys play, and are small under the page. Or they do something else now: then they are the picture, with their signs. */
static void bk_stage(void)
{
    const int loan=bk.loan&&!ui.ask&&!bk.menu&&!(ui.held&&dp.hold);             /* (a tap on HOME: not yet) */
    bk_second=bk_map()||bk_mode()==BK_BIN||bk_mode()==BK_PARTS||(bk_mode()==BK_DEEP)||(loan&&(bk.module?bk.module==2:bk.page==BK_GRID||bk.page==BK_MIX||bk.page==BK_PROJECT));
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
static void bk_yes_no(int y)
{
    sg_button(44,y,B_HOME,LS_LINE);sg_cross(78,y,7,BK_NO);
    sg_button(158,y,B_SEL,LS_LINE);sg_tick(194,y-1,9,BK_GREEN);
}
static void bk_keys(const uint8_t *level)
{
    const uint16_t led[2][4]={{LS_TAPE,LS_KEY,LS_LINE,BK_LIGHT},{LS_HOLE,LS_HOLE,LS_LINE,BK_LIGHT}};
    if(bk.module==5&&seq.lv_tense){lv_choice();return;}
    if(bk_pending()&&!ui.held){                            /* something tried out: keep it, or not */
        bk_yes_no(164);
        return;
    }
    const int hint=hn_now();
    if(hint){hn_view(hint);return;}
    sg_role(ROLE_LEAD,14,163,15,BK_INK,BK_BG);             /* they play notes */
    for(int i=0;i<16;i++){
        const uint16_t c=led[0][level[WHITE_K[i]]];
        const int x=29+13*i;
        cv_round(x,150,12,28,1,c);
        cv_rect(x+1,174,10,2,c==LS_TAPE?LS_RAIL:LS_LIP);
    }
    for(int i=0;i<11;i++){
        const int x=bk_black(i,29,13),v=level[BLACK_K[i]];
        cv_rect(x-5,150,10,17,LS_HOLE);cv_rect(x-4,150,8,16,led[1][v]);
        if(v==1)cv_rect(x-2,153,4,2,LS_LIP);
    }
}
static void bk_steps_view(void)                            /* SEQ twice: sixteen keys are the sixteen steps */
{
    const int t=sel_trk(),kit=sel_drum(),top=kit?106:50;
    const tpat_t *tp=sel_tpat();
    int lo=127,hi=0;
    for(int i=0;i<16;i++){
        const step_t *s=ui_step(tp,step_shown(i));
        for(int j=0;j<SN&&s->note[j];j++){if(s->note[j]<lo)lo=s->note[j];if(s->note[j]>hi)hi=s->note[j];}
    }
    for(int i=0;i<11&&kit;i++){
        const int x=bk_fan[i],on=i==sel_dsound();
        ls_tab(x,48,55,on?TU_PINK:LS_HOLE);
        if(on)tu_shroom(x,69,7,LS_HOLE,LS_HOLE);
        else cv_round(x-4,56,9,4,1,LS_LIP);
        sg_kit(i,x,82,1,on?LS_HOLE:BK_LIGHT);
    }
    for(int i=0;i<16;i++){
        const int sh=step_shown(i),x=15*i,now=playing()&&eng_step[t]==sh,held=ui.keys>>WHITE_K[i]&1u;
        const step_t *s=ui_step(tp,sh);
        if(sh>=tp_len(tp)){ls_key(x,top,15,178,LS_PANEL);continue;}
        ls_key(x,top,15,178,now?BK_LIGHT:held?LS_BED:i/4&1?LS_RAIL:LS_KEY);
        if(kit){
            if(kit_has(s,sel_dsound()+1)){cv_round(x+2,111,11,28,2,TU_PINK);if(now)cv_round(x+2,111,11,28,2,LS_HOLE);cv_rect(x+4,120,7,10,now?TU_PINK:LS_HOLE);}
            else{
                cv_round(x+4,120,7,10,1,LS_HOLE);
                if(!step_empty(s))cv_rect(x+5,113,5,3,now?LS_HOLE:BK_LIGHT);   /* (another sound has one here) */
            }
        }else{
            if(!s->note[0])cv_round(x+4,122,7,8,1,LS_HOLE);
            for(int j=0;j<SN&&s->note[j];j++){
                const int y=hi>lo?138-50*(s->note[j]-lo)/(hi-lo):113;
                cv_round(x+1,y,13,18,2,LS_HOLE);cv_round(x+2,y+1,11,16,2,TU_PINK);
            }
        }
    }
    for(int i=0;i<11&&!kit;i++)cv_rect(bk_black(i,0,15)-4,top,9,26,LS_HOLE);
    for(int j=0;j<4;j++){                                  /* four by four */
        cv_rect(60*j+3,161,54,2,LS_LINE);
        cv_rect(60*j+3,158,2,5,LS_LINE);cv_rect(60*j+55,158,2,5,LS_LINE);
    }
}
static void ls_long_keys(int y,int bottom,unsigned live)   /* the first eleven, as wide as the picture allows */
{
    for(int i=0;i<11;i++)ls_key(i*240/11,y,(i+1)*240/11-i*240/11,bottom,live>>i&1u?LS_KEY:LS_TAPE);
}
static int ls_wide_tab(int i) {return (BLACK_K[i]-i)*240/11;}
static void bk_mutes_view(void)                            /* GLO twice: a key each, hollow and struck through is silent */
{
    ls_long_keys(32,178,0);
    for(int i=0;i<NTRK;i++){
        const int x=ls_wide_tab(i),on=i==sel_trk(),v=proj.trk[i].par[TP_LEVEL]*62/127;
        if(seq.mute>>i&1u){
            ls_tab(x,32,124,LS_CASE);
            sg_role(sg_role_of(i),x,126,15,LS_LIP,LS_CASE);
            sg_silent(x,74,1,BK_LIGHT);
            continue;
        }
        const uint16_t c=on?LS_HOLE:BK_LIGHT;
        ls_tab(x,32,124,on?TU_PINK:LS_HOLE);
        cv_round(x-2,42,5,62,2,on?TU_PINK_DIM:LS_KEY);
        cv_round(x-2,104-v,5,v>2?v:2,2,c);
        sg_role(sg_role_of(i),x,126,15,c,LS_HOLE);
    }
}
static void bk_degrees_view(void)                          /* HOME twice in Harmony: eight chords, and eight places for them */
{
    const int pos=bk_slot(),top=68,tall=92;
    for(int i=0;i<16;i++){
        const int d=i<8?i+1:(int)bh_at(i-8),x=15*i,mark=i<8?(unsigned)(i+1)==(bh.held?bh.degree:bh_at(pos)):i-8==pos;
        ls_key(x,34,15,178,i<8?LS_KEY:LS_TAPE);
        if(i==8)cv_rect(118,32,3,146,LS_CASE);             /* left: to choose from; right: the song */
        const int y=i<8?top:top+tall-28-(tall-28)*(d-1)/7,h=i<8?tall:28;   /* (in the song: the higher the chord, the higher up) */
        if(mark){round_box(x,top-4,15,tall+8,3,BK_LIGHT);round_box(x+1,top-3,13,tall+6,2,LS_BED);}
        if(d)round_box(x+2,y,11,h,2,bk_degree[d]);
        else ls_hole(x+3,150,9,10,LS_LIP);
        if(i>7&&bh.held){cv_rect(x+6,54,3,7,BK_LIGHT);for(int j=0;j<4;j++)cv_rect(x+4+j,61+j,7-2*j,1,BK_LIGHT);}   /* (where does it go?) */
    }
    for(int i=0;i<11;i++)cv_rect(bk_black(i,0,15)-4,34,9,16,LS_HOLE);
}
static void bk_places_view(void)                           /* SAVE: the first three white keys are the three boxes */
{
    for(int i=0;i<NPROJ;i++){
        const int x=4+79*i,cx=x+37,on=i==bk.place,full=project_exists(i);
        if(on)round_box(x-2,40,78,172,4,TU_PINK);
        ls_tape(x,42,74,168,on?LS_BED:full?LS_RAIL:LS_PANEL);
        ls_feed(x+4,47,68);ls_feed(x+4,203,68);
        sg_box(cx,160,24,full||on?BK_LIGHT:LS_LIP);
        if(full)tu_shroom(cx,152,i==proj_slot?19:14,i==proj_slot?TU_PINK:LS_QUIET,BK_LIGHT);
        for(int j=0;j<=i;j++)cv_round(cx-6*i+12*j-3,180,7,9,1,full||on?BK_LIGHT:LS_LIP);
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
    if(lst.open||bk_mode()==BK_BIN)return;
    if(!ui.ask&&!bk.menu&&!bk_map()&&!ta_on()&&(dp_deep()||learn.track||(ui.held&&dp.hold))){dp_tiles();return;}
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
        if(i&&((row==9&&!fx_kind(fx.v))||(row==10&&!ar_kind(ar.v))||(row==12&&mo_lfo()&&!lf_kind(mo.v))||(row==13&&!mel.kind)||(row==14&&!so_n())))continue;   /* (switched off: one knob is enough) */
        round_box(x,184,56,54,4,LS_PANEL);
        if(row==BK_START){
            sg_knob(cx,220,13,c,8,16);
            sg_role(roles[i],cx,196,17,c,BK_WELL);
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
            if(!i){value=fx_kinds[fx_kind(fx.v)].name;v=fx_kind(fx.v);max=FX_N;}
            else v=fx_number(i);
        }else if(row==10){
            name=ar_word(i);
            v=ar_number(i);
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
        const int part=max>0?clampi(v,0,max):0;
        if(name[0]=='-')continue;                          /* (nothing to turn there) */
        if(id==SG_GROOVE)bg_sign(i,cx,201,c);
        else if(id==SG_FX)fx_sign(i,cx,201,c);
        else if(id==SG_ARP)ar_sign(i,cx,201,c);
        else if(id==SG_MOVE)mo_sign(i,cx,201,c);
        else if(id==SG_TUNE)ml_sign(i,cx,200,c);
        else if(id==SG_SONG)so_sign(i,cx,201,c);
        else if(id==SG_LIVE)lv_sign(i,cx,201,c);
        else if(id==SG_REC)ta_sign(i,cx,200,c);
        else sg_draw(id,cx,id==SG_TEMPO?206:201,arg,id==SG_LENGTH?clampi(arg,16,64):max,c);
        if(id!=SG_TEMPO){                                  /* (hare or turtle fill it; the number is up in the header) */
            if(bk_showing(i)||ui.held||(row==11&&i<3))bk_fit(cx,214,value,50,BK_LIGHT);
            else bk_fit_xs(cx,215,name,50,LS_LINE);
        }
        cv_rect(x+9,233,39,2,LS_KEY);                   /* how far it is turned */
        if(part)cv_rect(x+9,233,clampi(39*part/max,3,39),2,c);
    }
}
static uint32_t bk_placed(int i)                           /* the notes of the song's chord there, 0 none */
{
    return bh_at(i)?bh_at(i)==8?hm_upper(hm_placed(hm_chord(bh.edit,i),bh.edit,bh.voice)):hm_placed(hm_chord(bh.edit,i),bh.edit,bh.voice):0;
}
/* Eight places on the tape, each with its chord's notes: the higher the note, the higher up. A note the next chord has as
 * well goes on into it. OCT- and OCT+ turn them all over, one inversion at a time. */
static void bk_chords(void)
{
    const int pos=bk_slot();
    char a[32];
    int base=48,lo=127,hi=0;
    for(int i=0;i<8;i++)for(uint32_t w=bk_placed(i);w;w>>=8){
        const int n=(int)(w&255);
        if(n<lo)lo=n;
        if(n>hi)hi=n;
    }
    if(hi>base+26)base=hi-26;
    if(lo<base)base=lo;
    const int four=!(bh.edit.degrees>>16);
    for(int i=0;i<(four?4:8);i++){
        const int x=5+29*i,deg=bh_at(i),on=i==pos;
        if(on)round_box(x-2,32,31,114,3,TU_PINK);
        round_box(x,34,27,110,2,on?LS_BED:i/4?LS_TAPE:LS_RAIL);
        ls_feed(x+2,37,25);ls_feed(x+2,139,25);
        if(!deg){ls_hole(x+9,84,9,10,LS_LIP);continue;}
        hm_block_t b=bh.edit;b.color=1;
        const uint8_t ch=hm_chord(b,i);
        const uint32_t next=i<7?bk_placed(i+1):0;
        for(int n=base;n<=base+26;n++)if(n%12==0)cv_rect(x+2,113-(n-base)*27/10,23,1,LS_LIP);   /* (every C) */
        for(uint32_t w=bk_placed(i);w;w>>=8){
            const int n=(int)(w&255),ny=111-(n-base)*27/10;
            int stays=0;
            for(uint32_t v=next;v;v>>=8)stays|=(int)(v&255)==n;
            cv_rect(x+3,ny,21,5,bk_degree[deg]);
            if(stays)cv_rect(x+24,ny+1,8,3,BK_LIGHT);
        }
        const int y=119;
        round_box(x+1,y,25,19,2,bk_degree[deg]);
        s_cat(s_cat(a,NOTE_NAME[ch&15]),(ch>>4)==13?"o":ui_label(hm_suffix,ch>>4));
        bk_fit_xs(x+13,y+3,a,22,LS_HOLE);
    }
    if(!four)return;
    round_box(124,34,111,110,2,LS_PANEL);                  /* (room beside four chords: what turns them over, where they are) */
    for(int i=0;i<2;i++){
        const int y=71+36*i,at=hm_place(bh.voice)+HP_LOW,ok=i?at>0:at<HP_N-1;
        sg_cap(157,y,i?B_OCTDN:B_OCTUP,48,24,LS_LINE);
        for(int j=0;j<7;j++)cv_rect(195-j,i?y+4-j:y-4+j,2*j+1,1,ok?BK_LIGHT:LS_LIP);
    }
    for(int i=0;i<HP_N;i++)cv_rect(214,113-10*i,11,5,i==hm_place(bh.voice)+HP_LOW?TU_PINK:LS_LIP);
}
static void ls_beat(int x,int y,int p,uint16_t c)          /* Groove's sign on a key, 2p+3 wide */
{
    for(int r=0;r<3;r++)for(int i=0;i<3;i++){
        if((i+r)&1)cv_rect(x+(i-1)*p,y+(r-1)*p,1,1,c);
        else cv_rect(x-1+(i-1)*p,y-1+(r-1)*p,3,3,c);
    }
}
static void bk_bin_view(int x,int w,int all)               /* the last white key: the bin, and over it what goes in */
{
    const int what=bk_bin(),m=x+w/2+(all?0:1);
    if(!all){                                              /* (the keys between are left out: it stands apart) */
        cv_rect(192,76,26,160,LS_CASE);
        for(int i=0;i<3;i++)cv_rect(199+5*i,196,3,3,LS_LIP);
    }
    if(!what){sg_trash(m,204,1,LS_LIP);return;}
    ls_key(x,76,w,236,LS_KEY);
    bin_sign(what,m,170,LS_KEY);
    for(int i=0;i<4;i++)cv_rect(m-3+i,182+i,7-2*i,1,BK_LIGHT);
    sg_trash(m,204,1,BK_NO);
}
static void bk_map_view(void)                              /* HOME: what each key opens */
{
    const int all=bk.page==BK_GRID&&!bk.module;            /* (in the grid the last upper keys do something as well) */
    if(all)for(int i=0;i<16;i++)ls_key(15*i,76,15,236,i<5?LS_KEY:LS_TAPE);
    else ls_long_keys(76,236,0x1f);
    bk_bin_view(all?225:218,all?15:22,all);
    for(int i=0;i<5;i++){
        const int w=all?15:21,x=all?15*i:i*240/11,on=bk.module==i+1;
        if(on)cv_round(x+1,180,w-1,32,2,TU_PINK);
        if(i==2)ml_icon(x+w/2+(all?0:1),196,1,on?LS_HOLE:TU_PINK,on?LS_HOLE:BK_LIGHT);
        else if(i>2)(i==3?sg_song:lv_mark)(x+w/2+(all?0:1),196,on?LS_HOLE:BK_LIGHT);
        else if(i&&all){                                   /* (Harmony's three rings, as small as they go) */
            static const uint16_t rows[11]={0x70,0x88,0x88,0x88,0x70,0x0,0x38e,0x451,0x451,0x451,0x38e};
            sg_bits(rows,11,11,x+7,196,1,on?LS_HOLE:BK_LIGHT);
        }
        else if(i)sg_role(SG_HARMONY,x+w/2+(all?0:1),196,15,on?LS_HOLE:BK_LIGHT,LS_KEY);
        else if(all)ls_beat(9,196,4,on?LS_HOLE:BK_LIGHT);
        else bg_icon(x+w/2+1,196,on?LS_HOLE:BK_LIGHT);
    }
    if(all)for(int i=1;i<3;i++)cv_rect(15*i,146,1,72,LS_HOLE);   /* (signs close together) */
    for(int i=0;i<(all?11:NTRK);i++){
        const int x=all?bk_fan[i]:ls_wide_tab(i),on=i<NTRK&&i==sel_trk();
        const uint16_t c=on?LS_HOLE:i<NTRK&&(seq.mute>>i&1u||pat_none(i))?LS_LIP:BK_LIGHT;
        ls_tab(x,76,70,on?TU_PINK:LS_HOLE);
        if(on)tu_shroom(x,98,7,LS_HOLE,LS_HOLE);
        else cv_round(x-4,84,9,4,1,LS_LIP);
        if(i<NTRK){sg_role(sg_role_of(i),x,122,15,c,LS_HOLE);continue;}
        sg_page(i-8,x,122,i==9&&!quick_clip.kind?LS_LIP:BK_LIGHT);
    }
    int x=undo.valid?24:46;                                /* the buttons that do something here: SEL, a step back or forth, */
    if(undo.valid){
        const int redo=!!undo.redo;
        sg_cap(x,41,redo?B_PLAY:B_REC,40,18,LS_LINE);sg_back(x+34,42,redo?-1:1,BK_INK);x+=74;
    }
    sg_cap(x,41,B_SEL,40,18,LS_LINE);
    for(int i=0;i<3;i++)cv_rect(x+28+6*i,40,3,3,BK_INK);   /* (there is more) */
    for(int i=0;i<4;i++)tu_oval(152+15*i,41,5,5,0,cap_ink[i]);   /* the knobs: back to where they began */
    sg_back(216,42,1,BK_INK);
    for(int i=0;i<4;i++){                                  /* and what is done to a track's sound */
        const int at=24+56*i,g=at+28;
        sg_cap(at,63,bk_buttons[i],36,18,LS_LINE);
        if(!i)mo_shape(g-7,57,15,12,BK_INK);
        else if(i==1)lf_glyph(LF_WAVE,g,63,1,BK_INK);
        else if(i==2)ar_glyph(AR_UP,g,63,1,BK_INK);
        else fx_glyph(FX_SWIRL,g,63,1,BK_INK);
    }
}
enum { BK_LINES = 6 };                                       /* of the kit's eleven at once: big enough to tell apart */
static void bk_grid_view(void)
{
    const int t=sel_trk(),kit=sel_drum();
    const tpat_t *tp=sel_tpat();
    if(pat_none(t)){                                       /* no page open: K1 opens one */
        sg_knob(88,84,26,cap_ink[0],(int)(plat_ms()/200u%16u),16);
        sg_draw(SG_PATTERN,160,84,1,8,cap_ink[0]);
        return;
    }
    if(bk_pair(t))for(int i=0;i<2;i++){                    /* the two that take turns, the one it is now */
        const int x=190+22*i,on=(cur_pat(t)&1)==i;
        cv_round(x,33,18,12,2,on?TU_PINK:LS_KEY);
        for(int j=0;j<=i;j++)cv_rect(x+(i?5:8)+6*j,37,3,3,on?LS_HOLE:LS_LINE);
    }
    for(int i=0,n=bar_last()+1;i<n&&i<8;i++){              /* this bar of so many */
        const int on=i==(ui.bar&7);
        if(on)cv_round(5+12*i,35,10,7,1,TU_PINK);else ls_hole(5+12*i,35,10,7,LS_QUIET);
    }
    if(kit)text_r(bk_pair(t)?184:235,32,&FONT_XS,sel_dsound_name(),BK_INK);
    if(bk_second){bk_steps_view();return;}
    const int head=playing()?eng_step[t]:ui.rec_armed?ui.cursor:-1;   /* (step by step: the next one to be written) */
    if(kit){                                               /* a line for each sound: its sign, its sixteen holes */
        const int me=sel_dsound(),first=clampi(me-2,0,NDRUM-BK_LINES);
        for(int i=0;i<4;i++)cv_round(22+54*i,48,52,97,2,i&1?LS_RAIL:LS_TAPE);
        cv_rect(2,49+16*(me-first),234,15,LS_BED);
        cv_round(2,49+16*(me-first),18,15,2,TU_PINK);
        for(int r=0;r<BK_LINES;r++)sg_kit(first+r,11,56+16*r,1,first+r==me?LS_HOLE:BK_LIGHT);
        for(int i=0;i<16;i++){
            const int sh=step_shown(i),x=23+54*(i/4)+13*(i%4),now=head==sh;
            const step_t *st=ui_step(tp,sh);
            if(now)cv_round(x,48,11,97,1,BK_LIGHT);
            for(int r=0;r<BK_LINES;r++){
                const int d=first+r,y=51+16*r,mine=d==me;
                if(sh>=tp_len(tp)){cv_rect(x+4,y+4,3,3,LS_LIP);continue;}
                if(kit_has(st,d+1)){cv_round(x,y,11,11,1,mine?TU_PINK:now?LS_HOLE:BK_LIGHT);if(now&&mine)cv_frame(x,y,11,11,1,LS_HOLE,TU_PINK);}
                else if(now)cv_rect(x+4,y+4,3,3,LS_HOLE);
                else ls_hole(x,y,11,11,mine?TU_PINK_DIM:LS_LIP);
            }
        }
        for(int i=0;i<4;i++){                              /* more of them above, below */
            if(first)cv_rect(120-i,36+i,2*i+1,1,LS_LINE);
            if(first<NDRUM-BK_LINES)cv_rect(134-i,40-i,2*i+1,1,LS_LINE);
        }
        return;
    }
    int lo=127,hi=0;
    for(int i=0;i<16;i++){
        const step_t *s=ui_step(tp,step_shown(i));
        for(int j=0;j<SN&&s->note[j];j++){if(s->note[j]<lo)lo=s->note[j];if(s->note[j]>hi)hi=s->note[j];}
    }
    for(int i=0;i<4;i++){
        cv_round(3+59*i,48,57,97,2,i&1?LS_RAIL:LS_TAPE);
        ls_feed(6+59*i,51,53);ls_feed(6+59*i,140,53);
    }
    for(int i=0;i<16;i++){
        const int sh=step_shown(i),x=5+59*(i/4)+14*(i%4),now=head==sh;
        const step_t *s=ui_step(tp,sh);
        if(now)cv_round(x-1,48,13,97,1,BK_LIGHT);
        if(sh>=tp_len(tp)){cv_rect(x+4,95,3,3,LS_LIP);continue;}
        if(!s->note[0]){if(now)cv_rect(x+4,95,3,3,LS_HOLE);else ls_hole(x+1,91,9,11,LS_LIP);}
        for(int j=0;j<SN&&s->note[j];j++){                 /* the higher the note, the higher up its hole */
            const int y=hi>lo?124-68*(s->note[j]-lo)/(hi-lo):90;
            cv_round(x,y,11,13,1,TU_PINK);if(now)cv_frame(x,y,11,13,1,LS_HOLE,TU_PINK);
        }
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
        }else if(ui.ask_yes==bin_yes){                     /* no step back this time */
            sg_trash(92,72,4,BK_NO);sg_back(160,72,1,BK_INK);sg_cross(182,84,7,BK_NO);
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
    int n=bk_rows(),w=n>5?39:n>3?46:74;
    for(int i=0;i<n;i++){
        int x=120+(2*i+1-n)*w/2,on=i==bk.row;
        ls_tape(x-w/2+2,34,w-4,64,on?TU_PINK:BK_WELL);
        if(!on){ls_feed(x-w/2+5,37,w-9);ls_feed(x-w/2+5,93,w-9);}
        bk_menu_sign(i,x-(bk.menu==BK_SLOT?8:0),64,on?BK_BLACK:BK_INK,on?TU_PINK:BK_WELL);
    }
    if(n>1){                                               /* turn SELECT, then SEL */
        sg_knob(76,121,13,BK_EDGE,n>1?bk.row*(16/(n-1)):0,16);
        text_r(58,115,&FONT_XS,"SELECT",BK_MID);
    }
    sg_button(158,120,B_SEL,BK_INK);sg_tick(194,119,9,BK_GREEN);   /* (where yes always is) */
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
    case MS_KNOB:sg_knob(120,70,28,cap_ink[b-EN_K1],(int)(plat_ms()/200u%16u),16);break;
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
        sg_role(sg_role_of(sel_trk()),120,72,56,TU_PINK,BK_BG);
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
static void bk_head(void)                                  /* who plays, where one is; tempo, beat, play, record */
{
    const int map=bk_map(),t=sel_trk(),two=bk_second&&(map||!dp_deep())&&(map||bk.module!=4)&&(map||bk.page!=BK_PROJECT||bk.module);
    char a[16];
    int b=bk.page==BK_GRID?B_SEQ:bk.page==BK_SOUND?B_EDIT:bk.page==BK_MIX?B_GLO:bk.page==BK_PROJECT?B_SAVE:B_HOME;
    if(bk.module||map)b=map||bk.module<6?B_HOME:dp_deep()?(dp.front==DF_SOUND?B_EDIT:dp.front==DF_MIX?B_GLO:dp.front>=DF_ENV&&dp.front<=DF_FX?bk_buttons[dp.front-DF_ENV]:B_HOME):bk_buttons[bk.module-6];
    const int mod=dp_deep()?dp.back:bk.module;             /* (behind a page: still its sign) */
    cv_rect(0,0,240,29,LS_PANEL);cv_rect(0,29,240,1,LS_RAIL);
    if(bk.page){
        round_box(4,3,27,23,2,TU_PINK);sg_role(sg_role_of(t),17,14,15,LS_HOLE,TU_PINK);
        for(int i=0;i<2;i++)tu_oval(4+26*i,14,1,1,0,LS_PANEL);
        if(two){                                           /* pressed twice: one button behind the other, and on */
            cv_rect(44,25,36,2,LS_LINE);cv_rect(78,8,2,18,LS_LINE);cv_rect(76,10,2,15,LS_HOLE);cv_rect(44,24,33,1,LS_HOLE);
            sg_button(57,13,b,LS_LINE);
        }else sg_button(57,14,b,LS_LINE);
        if(bk_mode()==BK_BIN)sg_trash(94,14,1,BK_NO);
        else if(!map&&dp.front==DF_WORK&&dp_deep())sg_wrench(92,15,0,BK_INK,LS_PANEL);
        else if(!map&&mod==2)sg_role(SG_HARMONY,94,14,15,BK_INK,LS_PANEL);
        else if(!map&&mod==1)bg_icon(94,14,BK_INK);
        else if(!map&&mod==3)ml_icon(94,14,1,TU_PINK,BK_INK);
        else if(!map&&mod==5)lv_mark(94,14,BK_INK);
        else if(!map&&(mod==4||(!bk.module&&!two&&so_had()))){if(playing()&&!bk.module)so_glyph(so_kind(so.v.p[seq.sg_at%SG_PARTS]),94,14,1,BK_INK);else sg_song(94,14,BK_INK);}   /* (the loop is a song: the part it is in) */
        else if(two)for(int j=0;j<2;j++)for(int i=0;i<11;i++)cv_rect(85+7*j+5-(i<5?5-i:i-5),9+i,3,1,BK_INK);
    }else cv_text(8,6,&FONT_B,"MYCEL",BK_INK);
    num_s(proj.tempo_x10/10,a);
    cv_round(110,17,7,6,2,LS_LINE);cv_rect(115,8,2,11,LS_LINE);   /* so fast */
    cv_text(120,7,&FONT_XS,a,BK_INK);
    for(int i=0;i<4;i++){                                  /* the beat walks */
        const int on=playing()&&(seq.bar16/4&3)==i;
        cv_round(148+9*i,on||!i?8:11,6,on||!i?14:8,1,on?i?BK_INK:TU_PINK:LS_LIP);
    }
    if(playing())for(int i=0;i<13;i++)cv_rect(193+i,8+i/2,1,13-i/2*2,BK_GREEN);
    else cv_round(192,8,13,13,1,BK_INK);
    tu_oval(224,14,7,7,0,seq.rec?BK_RED:LS_QUIET);
    if(!seq.rec)tu_oval(224,14,5,5,0,LS_PANEL);
    if(!map)dp_dashes();
}
static void bk_home_view(void)                             /* eight tracks, a strip of tape each: its sixteen steps are its holes */
{
    for(int i=0;i<NTRK;i++){
        const int x=4+119*(i/4),y=34+28*(i%4),on=i==sel_trk(),off=seq.mute>>i&1u,muted=off||seq.sb_mute>>i&1u,none=pat_none(i),bass=!muted&&seq_bk_bass(&seq,i);
        const uint16_t tape=on?LS_BED:muted||none?LS_PANEL:LS_TAPE,ink=on?LS_HOLE:muted||(none&&!bass)?LS_LIP:BK_INK;
        round_box(x,y,113,25,2,tape);round_box(x,y,26,25,2,on?TU_PINK:muted||none?LS_TAPE:LS_RAIL);
        sg_role(sg_role_of(i),x+12,y+12,15,ink,tape);
        if(off)sg_slash(x+12,y+12,10,on?LS_HOLE:tape);
        for(int j=0;j<2;j++){tu_oval(x+26,y+24*j,2,2,0,LS_CASE);ls_feed(x+31,y+3+17*j,80);}
        if(none){if(bass)cv_rect(x+31,y+11,78,3,LS_LIP);continue;}
        const tpat_t *tp=tpat(i);
        for(int j=0;j<16;j++){
            const int at=eng_step[i]/16*16+j,u=x+31+5*j,now=playing()&&at==eng_step[i];
            if(at>=tp_len(tp))break;
            const int set=!step_empty(ui_step(tp,at));
            if(now)cv_rect(u-1,y+2,5,21,BK_LIGHT);
            if(set)cv_rect(u,y+8,3,9,now?LS_HOLE:muted?LS_LIP:on?TU_PINK:BK_LIGHT);
            else cv_rect(u,y+11,3,3,now?LS_HOLE:on?TU_PINK_DIM:muted?LS_RAIL:LS_KEY);
        }
    }
}
static void bk_mix_view(void)
{
    for(int i=0;i<NTRK;i++){
        const int l=4+29*i,x=l+14,on=i==sel_trk(),muted=seq.mute>>i&1u,y=112-proj.trk[i].par[TP_LEVEL]*66/127;
        const uint16_t c=muted?LS_LIP:on?TU_PINK:BK_INK;
        ls_tape(l,34,28,111,on?LS_BED:muted?LS_PANEL:LS_TAPE);
        cv_round(x-2,41,5,76,1,LS_HOLE);
        if(!muted)cv_rect(x-1,y,3,116-y,on?TU_PINK:LS_LINE);
        cv_round(x-9,y-5,19,10,2,c);cv_rect(x-6,y,13,1,LS_HOLE);
        sg_role(sg_role_of(i),x,131,15,c,LS_TAPE);
        if(muted)sg_slash(x,131,10,LS_PANEL);
    }
}
static void bk_sound_view(void)
{
    const int t=sel_trk();
    const uint8_t *par=proj.trk[t].par;
    bk_name(8,32,sel_drum()?sel_dsound_name():proj.trk[t].name,196);
    sg_knob(222,44,11,BK_EDGE,(int)(ui.preset_i&15u),15);  /* PRESETS: another one */
    /* the sound's hill: K1 its rise and height, K2 how it runs out */
    const int cut=par[bk_param(0)],tail=clampi(par[bk_param(1)],0,127),peak=23+cut*110/127,end=peak+12+tail*(220-peak)/127;
    for(int x=8;x<end;x++){
        const int h=x<peak?54*(x-8)/(peak-8):54*(end-x)/(end-peak);
        cv_rect(x,138-h,1,h,x<peak?LS_RAIL:LS_TAPE);
    }
    cv_rect(8,138,224,2,BK_DIM);
    cv_linef(8,138,peak,84,cap_ink[0],3.0f);cv_linef(peak,84,end,138,cap_ink[1],3.0f);
    tu_oval(end,138,4,4,0,cap_ink[1]);
    tu_shroom(peak,86,11,TU_PINK,TU_CREAM);
}
static void bk_main(const uint8_t *level)
{
    if(bk_map())bk_map_view();
    else if(ui.ask||(bk.menu&&!bk_saying())){cv_oy+=26;bk_menu_view();cv_oy-=26;}
    else if(bk_saying()&&!lst.open){const int o=bk_wide()?26:8;cv_oy+=o;bk_say_view();cv_oy-=o;}
    else if(bk_mode()==BK_BIN)bin_view();
    else if(ta_on())ta_view();
    else if(lst.open)dp_list_view();
    else if(dp_deep()||learn.track||(ui.held&&dp.hold))dp_view(level);
    else if(bk.module==2){if(bk_second)bk_degrees_view();else bk_chords();}
    else if(bk.module==1)bg_view();
    else if(bk.module==3)ml_view();
    else if(bk.module==9)fx_view();
    else if(bk.module==8)ar_view();
    else if(bk.module>5)mo_view();
    else if(bk.module==4)so_view();
    else if(bk.module==5)lv_view();
    else if(!bk.page){                                     /* a knob's colour each, or go on as it was */
        static const uint8_t roles[]={ROLE_KIT,ROLE_BASS,ROLE_LEAD,ROLE_CHORD};
        if(bk.focus<4)sg_role(roles[bk.focus],120,72,60,cap_ink[bk.focus],BK_BG);
        else{tu_shroom(120,84,26,TU_PINK,TU_CREAM);sg_button(120,108,B_SEL,BK_EDGE);}
    }else if(bk.page==BK_GRID)bk_grid_view();
    else if(bk.page==BK_SOUND)bk_sound_view();
    else if(bk.page==BK_PROJECT)bk_places_view();
    else if(bk.page==BK_MIX){if(bk_second)bk_mutes_view();else bk_mix_view();}
    else bk_home_view();
    bk_head();
}
#include "baukasten_tape_view.c"
static void tu_draw(void);
static void bk_draw(void)
{
    if(tu.on){tu_draw();return;}
    mo_watch();
    bk_stage();
    if(lst.open){
        dp_list_scroll();
#if LOOM_CARD
        if(cfb.on)fb_names();
#endif
    }
    uint8_t levels[NKEYS];
    bk_lights(levels);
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
    if(ta_on()){
        sig=hash_u(sig,0x4d540000u|(uint32_t)ta.turn<<8|(uint32_t)seq.rec_wait);
        sig=hash_u(sig,proj.swing|(uint32_t)tpat(sel_trk())->nst<<8|(uint32_t)tpat(sel_trk())->scale<<16|(uint32_t)proj.trk[sel_trk()].par[TP_LEVEL]<<24);
    }
    int turned=0;
    for(int i=0;i<4;i++)turned|=bk_showing(i)<<i;
    uint32_t key=0, tiles=hash_u(sig,turned);
    if(bk_saying() || (bk.page==BK_GRID && pat_none(sel_trk())))sig=hash_u(sig,plat_ms()/200u);
    if(playing())sig=hash_u(sig,eng_step[0]/4 | seq.bar16/4<<8);
    sig=hash_u(sig,bk_keys_now());
    if(bk.module==2)sig=hash_u(sig,bh.voice|bh.edit.root<<8|bh.edit.move<<16|bh.edit.color<<24);
    for(int i=0;i<NKEYS;i++)key=hash_u(key,levels[i]);
    key=hash_u(key,(uint32_t)hn_now()|(uint32_t)bk.bin<<8);
    if(dp_deep()||lst.open||learn.track||(ui.held&&dp.hold)){
        const uint32_t deep=dp_sig();
        if(dp_deep()&&dp_now().page<NPAGES&&slot_pg(dp_now().page)>=0)sig=hash_u(sig,plat_ms()/200u);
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
        if(!bg.learnt)tiles=hash_u(tiles,plat_ms()/200u);
    }
    if(bk.module==3){
        sig=hash_u(sig,ml_sig()+ml_live());tiles=hash_u(tiles,ml_sig());
        if(!mel.learnt)tiles=hash_u(tiles,plat_ms()/200u);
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
    if(bk.module==6||bk.module==7){
        sig=hash_u(sig,mo_sig()+mo_live());tiles=hash_u(tiles,mo_sig());
        if(mo_lfo()&&!mo.learnt)tiles=hash_u(tiles,plat_ms()/200u);
        if(mo_lfo()&&!lf_kind(mo.v))sig=hash_u(sig,plat_ms()/200u);
    }
    sig=hash_u(sig,(uint32_t)seq.sb_mute|(uint32_t)seq.sg_at<<8|(uint32_t)so_had()<<12);
    if(bk.module==4){
        sig=hash_u(sig,so_sig()+so_live());tiles=hash_u(tiles,so_sig());
        if(!so.learnt)tiles=hash_u(tiles,plat_ms()/200u);
        if(!so_n())sig=hash_u(sig,plat_ms()/200u);
    }
    if(bk.module==5){
        sig=hash_u(sig,lv_sig()+lv_live());tiles=hash_u(tiles,lv_sig());
        if(!lv.learnt)tiles=hash_u(tiles,plat_ms()/200u);
    }
    if(ta_on()){
        sig=hash_u(sig,eng_step[sel_trk()]);
        if(seq.rec_wait||ta_round(ta_chords())>ta_long(sel_trk(),cur_pat(sel_trk())))sig=hash_u(sig,plat_ms()/200u);
    }else if(!bk.module && bk.page==BK_GRID) sig=hash_u(sig,eng_step[sel_trk()]);
    /* Keyboard and knobs use different strips. Avoid a full LCD transfer
     * on every sequencer tick, especially on PLAY over a held chord. */
    for(int y=0;y<240;y+=CV_ROWS){
        const uint32_t all=hash_pair(sig,key),band=bk_wide()?hash_u(all,tiles):y>=180?tiles:y>=120?all:sig;
        if(ui.sig[y/CV_ROWS]==band)continue;
        ui.sig[y/CV_ROWS]=band;
        strip_begin(240,y,BK_BG);
        if(y<148||bk_wide())bk_main(levels);
        if(!bk_wide()&&y+CV_ROWS>148&&y<180)bk_keys(levels);
        if(y+CV_ROWS>180)bk_tiles();
        cv_blit(0,y);
    }
}
