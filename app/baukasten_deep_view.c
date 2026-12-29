// SPDX-License-Identifier: MPL-2.0
/* The pages behind a page (baukasten_deep.c). Each knob is a column in its colour over its field: filled as far as it is
 * turned, or a ladder of so many places with the chosen one lit. Where the keys do something else they are the picture. */
static int dp_starts(const char *s,const char *a)
{
    while(*a&&*s&&(*s|32)==(*a|32))s++,a++;
    return !*a;
}
static int dp_sign(const char *n)                          /* a knob's sign, by how its name begins (the first that fits) */
{
    static const struct { const char *a; uint8_t sign; } by[]={
        {"interval",SG_PITCH},{"voices",SG_COLOR},{"notes",SG_COLOR},{"repeats",SG_ECHO},{"return",SG_LEVEL},{"mode",SG_ARP},{"env",SG_FORCE},{"cut",SG_FILTER},{"low cut",SG_FILTER},{"high cut",SG_FILTER},{"filt",SG_FILTER},{"reso",SG_FILTER},{"tone",SG_FILTER},{"color",SG_COLOR},{"bright",SG_FILTER},{"damp",SG_FILTER},{"eq",SG_FILTER},{"low",SG_FILTER},{"mid",SG_FILTER},{"high",SG_FILTER},
        {"rel",SG_TAIL},{"dec",SG_TAIL},{"tail",SG_TAIL},{"attack",SG_TAIL},{"sus",SG_TAIL},{"hold",SG_GATE},{"gate",SG_GATE},{"length",SG_LENGTH},{"len",SG_LENGTH},{"step len",SG_LENGTH},{"pat len",SG_LENGTH},{"bars",SG_LENGTH},{"count",SG_LENGTH},{"time",SG_DIVIDE},{"rate",SG_DIVIDE},{"speed",SG_DIVIDE},{"scale",SG_SCALE},{"div",SG_DIVIDE},
        {"level",SG_LEVEL},{"vol",SG_LEVEL},{"audio",SG_LEVEL},{"gain",SG_LEVEL},{"mix",SG_LEVEL},{"amount",SG_FORCE},{"depth",SG_FORCE},{"drive",SG_FORCE},{"vel",SG_FORCE},{"force",SG_FORCE},{"punch",SG_FORCE},
        {"pan",SG_PAN},{"width",SG_PAN},{"spread",SG_PAN},{"pitch",SG_PITCH},{"tune",SG_PITCH},{"detune",SG_PITCH},{"oct",SG_PITCH},{"semi",SG_PITCH},{"glide",SG_PITCH},{"bend",SG_PITCH},{"trans",SG_PITCH},{"coarse",SG_PITCH},{"fine",SG_PITCH},{"rotate",SG_PATTERN},{"nudge",SG_SWING},{"swing",SG_SWING},{"groove",SG_SWING},{"quant",SG_SWING},{"tempo",SG_TEMPO},
        {"chance",SG_CHANCE},{"cond",SG_CHANCE},{"rand",SG_CHANCE},{"scene",SG_PATTERN},{"pat",SG_PATTERN},{"mod pat",SG_PATTERN},{"slot",SG_PATTERN},{"key",SG_KEY},{"root",SG_KEY},{"space",SG_SPACE},{"rev",SG_SPACE},{"size",SG_SPACE},{"fx1",SG_ECHO},{"fx2",SG_SPACE},{"fx ii",SG_SPACE},{"fx i",SG_ECHO},{"send",SG_ECHO},{"feedback",SG_ECHO},{"delay",SG_ECHO},{"echo",SG_ECHO},{"bass",SG_BASS},{"move",SG_SONG},{"style",SG_GROOVE},{"rhythm",SG_GROOVE}};
    for(unsigned i=0;i<sizeof by/sizeof *by;i++)if(dp_starts(n,by[i].a))return by[i].sign==SG_ARP&&dp.front!=DF_ARP?SG_WAVE:by[i].sign;
    return SG_WAVE;
}
static void dp_glyph(int id,int x,int y,int v,int max,uint16_t c)   /* (those the modules draw themselves) */
{
    const int part=max>0?clampi(v,0,max):0;
    if(id==SG_SCALE){v=5+(max>0?7*part/max:2);max=12;}      /* (never no stairs) */
    if(id==SG_DIVIDE){v=max>0?6*part/max:3;max=6;}
    if(id==SG_ARP)ar_glyph(AR_UP,x,y,2,c);
    else if(id==SG_SONG)sg_song(x,y,c);
    else if(id==SG_GROOVE)bg_icon(x,y,c);
    else sg_draw(id,x,id==SG_TEMPO?y+5:y,id==SG_LENGTH?clampi(max>0?16*v/max:8,1,64):v,id==SG_LENGTH?16:max>0?max:1,c);
}
static void dp_tiles(void)
{
    knob_t k[4];
    if(dp_chording())return;
    dp_knobs(k);
    for(int i=0;i<4;i++){
        if(!k[i].name||!k[i].name[0]||k[i].name[0]=='-')continue;
        const int x=2+60*i,cx=x+28;
        const uint16_t c=cap_ink[i];
        round_box(x,184,56,54,4,LS_PANEL);
        dp_glyph(dp_sign(k[i].name),cx,201,k[i].num,k[i].max,c);
        if(bk_showing(i))bk_fit(cx,214,k[i].val,50,BK_LIGHT);
        else bk_fit_xs(cx,215,k[i].name,50,LS_LINE);
        cv_rect(x+9,233,39,2,LS_KEY);
        if(k[i].max>0&&k[i].num>0)cv_rect(x+9,233,clampi(39*k[i].num/k[i].max,3,39),2,c);
    }
}
static void dp_columns(const knob_t *k)
{
    for(int i=0;i<4;i++){
        if(!k[i].name||!k[i].name[0]||k[i].name[0]=='-')continue;
        const int x=2+60*i,cx=x+28,max=k[i].max,v=clampi(k[i].num,0,max>0?max:0);
        const uint16_t c=cap_ink[i];
        ls_tape(x,53,56,93,LS_TAPE);
        ls_feed(x+4,55,48);
        if(max>0&&max<=8){                                 /* so many to choose from */
            const int h=66/(max+1);
            for(int j=0;j<=max;j++)cv_round(x+12,125-h*(j+1),32,h-2,1,j==v?c:LS_HOLE);
        }else if(max>8){
            const int h=66*v/max,mid=k[i].ctr?33:0,from=h<mid?h:mid,to=h<mid?mid:h;
            cv_round(x+17,59,22,66,2,LS_HOLE);
            if(to>from)cv_rect(x+19,125-to,18,to-from,c);
            cv_rect(x+15,124-h,26,3,BK_LIGHT);
        }else dp_glyph(dp_sign(k[i].name),cx,90,8,16,c);
        bk_fit(cx,127,k[i].val,54,BK_INK);
    }
}
/* ---- keys that do something else here */
static void dp_levels(uint8_t *level)
{
    const dp_page_t p=dp_now();
    unsigned full=0,mid=0,dim=0;
    if(!learn.track&&p.keys==DK_SOLO){
        for(int i=0;i<NTRK;i++)*(ui.solo?ui.solo>>i&1u?&full:&dim:&mid)|=1u<<BLACK_K[i];
        if(is_drum(sel_trk()))for(int i=0;i<NDRUM;i++)*(mix_keys(sel_trk())>>i&1?&dim:&mid)|=1u<<WHITE_K[i];
    }else if(!learn.track&&p.keys==DK_CHAIN){
        for(int i=0;i<HM_SLOTS&&i<=proj.harmony.count;i++)*(i==proj.harmony.count?&dim:i==dp.block?&full:&mid)|=1u<<WHITE_K[i];
    }else{
        dp_in();
        led_grab=dp_led;
        leds();
        led_grab=0;
        dp_out();
        full=dp_led[0];mid=dp_led[1];dim=dp_led[2];
        if(p.trk==AUX_BRAIN&&(p.page==P_PLAY||p.page==P_SUB))for(int i=0;i<16;i++){const unsigned w=~(1u<<WHITE_K[i]);full&=w;mid&=w;dim&=w;}
        if(p.page==P_OSC2&&p.trk==AUX_BRAIN){              /* (the chords' own keys are on the page before) */
            unsigned black=0;
            for(int i=0;i<NTRK;i++){
                black|=1u<<BLACK_K[i];
                if(harmony_voice(i))dim|=1u<<BLACK_K[i];
            }
            full&=black;mid&=black;dim&=black;
        }
    }
    for(int i=0;i<NKEYS;i++)level[i]=(ui.keys|full)>>i&1u?3:mid>>i&1u?2:dim>>i&1u?1:0;
}
static int dp_tabs(const dp_page_t *p)                     /* its black keys are the tracks */
{
    return p->keys==DK_SOLO||p->page==P_GLFO||p->page==P_ARRANGE||p->page==P_WEAVE||(p->trk==AUX_BRAIN&&p->page!=P_STEPS&&p->page!=P_ENGINE)||(p->trk==AUX_WEAVE);
}
static void dp_board(const uint8_t *level,int top)         /* all 27, big, as bright as they glow */
{
    const uint16_t paper[4]={LS_TAPE,LS_KEY,LS_LINE,BK_LIGHT};
    const dp_page_t p=dp_now();
    const int tabs=!learn.track&&dp_tabs(&p),kit=p.keys==DK_SOLO||p.page==P_GLFO,scenes=p.page==P_ARRANGE||p.page==P_SONG;
    for(int i=0;i<16;i++){
        const int l=level[WHITE_K[i]],x=15*i;
        const uint16_t ink=l>1?LS_HOLE:l?BK_LIGHT:LS_LIP;
        ls_key(x,top,15,178,paper[l]);
        if(learn.track)continue;
        if(kit&&i<NDRUM&&l)sg_kit(i,x+7,154,1,ink);
        else if(scenes)bk_num(x+7,148,ui.scene_pg*16+i+1,ink);
        else if((p.page==P_WEAVE&&i<NPATT)||p.page==P_THROWS)bk_num(x+7,148,i+1,ink);
    }
    for(int i=0;i<11;i++){
        const int l=level[BLACK_K[i]],x=tabs?bk_fan[i]:bk_black(i,0,15);
        const uint16_t ink=l==3?LS_HOLE:l?BK_LIGHT:LS_LIP;
        if(tabs&&i>=NTRK)continue;
        ls_tab(x,top,56,l==3?TU_PINK:l==2?LS_QUIET:LS_HOLE);
        if(tabs)sg_role(sg_role_of(i),x,top+32,15,l==2?LS_HOLE:ink,LS_HOLE);
        else if(l)cv_round(x-3,top+8,7,5,1,ink);
    }
}
static void dp_chain_view(void)                            /* up to eight progressions: each one's chords as steps, up and down */
{
    const int on=dp_chained();
    for(int i=0;i<HM_SLOTS;i++){
        const int x=5+29*i,here=i==dp.block&&dp_block();
        if(here)round_box(x-2,52,31,124,3,TU_PINK);
        round_box(x,54,27,120,2,i<proj.harmony.count?here?LS_BED:LS_RAIL:LS_PANEL);
        ls_feed(x+2,57,25);ls_feed(x+2,169,25);
        bk_num(x+13,154,i+1,here?BK_LIGHT:i<proj.harmony.count?LS_LINE:LS_LIP);
        if(i==proj.harmony.count){cv_rect(x+7,106,13,3,LS_LINE);cv_rect(x+12,101,3,13,LS_LINE);}   /* one more */
        if(i>=proj.harmony.count)continue;
        const hm_block_t b=proj.harmony.block[i];
        const int n=b.degrees?8:hm_moves[b.move].count;
        for(int j=0;j<n&&j<8;j++){
            const int up=((hm_chord(b,(unsigned)j)&15)+12-b.root%12)%12;
            if(b.degrees&&!(b.degrees>>(4*j)&15u))continue;
            cv_round(x+2,74+72*j/n,23,72/n-1>8?8:72/n-1,1,bk_degree[1+up*7/12]);
        }
        if(on&&playing()&&seq.hm.active==HM_CHAIN&&seq.hm.slot==i)cv_rect(x+2,66,23,4,BK_GREEN);
    }
    sg_button(205,41,B_SEL,on?BK_GREEN:LS_LINE);           /* (its tools: whether this part plays it) */
    if(on)sg_tick(229,41,6,BK_GREEN);
}
static void dp_song_view(void)                             /* the order of the parts, the one the knobs are on lit */
{
    const int at=ui.name_slot,first=clampi(at-3,0,NSONG);
    for(int i=0;i<8;i++){
        const int j=first+i,x=3+29*i,on=j==at;
        if(j>=pats.song.len){ls_hole(x+9,57,9,10,LS_LIP);continue;}
        round_box(x,50,27,26,2,on?TU_PINK:LS_RAIL);
        bk_num(x+13,51,pats.song.slot[j].scene+1,on?LS_HOLE:BK_LIGHT);
        bk_num(x+13,63,pats.song.slot[j].rep,on?LS_HOLE:LS_LINE);
    }
}
static const char *dp_title(char *t)
{
    static const char *const own[]={"Solo","Chain","Record","MYCEL"};
    const dp_page_t p=dp_now();
    int lock;
    if(learn.track)return "Learn a chord";
    if(ui.held&&dp.hold){
        static const char *const what[]={"","Nudge","Tricks","Chord"};
        const int kind=dp_hold_kind(dp.hold,&lock);
        num_s((uint32_t)held_step_index()+1u,s_cat(t,"Step "));
        s_cat(s_cat(t+s_len(t),"  "),kind==DH_LOCKS?page_name_of(lock,sel_trk()):what[kind]);
        return t;
    }
    if(p.page==P_THROWS&&dp.bright)return PUNCH_NAME[punch_of_key(dp.bright-1)&15];
    if(p.page>=NPAGES)return own[p.page-NPAGES];
    if(p.page==P_STEPS&&p.trk!=DP_OWN)return p.trk==AUX_BRAIN?"Chord steps":p.trk==AUX_WEAVE?"Weave steps":"Throw steps";
    if(dp.front==DF_GROOVE&&p.page==P_ARRANGE)return "Groove";
    return page_name_of(p.page,p.trk==DP_OWN?sel_trk():p.trk);
}
static int dp_choice(char *t)                              /* what PRESETS turns here (1: it does), and its name */
{
    const dp_page_t p=dp_now();
    if(learn.track||(ui.held&&dp.hold)||p.page>=NPAGES)return 0;
    dp_in();
    const int own=dp_presets_own(&p);
    if(slot_pg(ui.page)>=0){
        uint8_t mp[NTP];
        int st,q;
        const uint8_t *par=slot_vals(ui.page,mp,&st,&q);
        s_cat(t,EFX[par[TP_SLOT[q][SL_EF]]%NEF].name);
    }else if((ui.page==P_FILTER||ui.page==P_KITF)&&p.trk==DP_OWN){
        const uint8_t *par=proj.trk[sel_trk()].par;
        const int q=ftype_param(sel_trk(),ui.page);
        const tp_info_t *in=tp_info_par(q,par);
        s_cat(t,tp_name(in,par[q]%(in->hi+1)));
    }
    dp_out();
    return own;
}
static void dp_dashes(void)                                /* under the header, wherever there is more behind: how far one is */
{
    if(tu_teaching()&&!tu_chapter())return;
    int n=dp_count(),at=dp_deep()?dp.at+1:0;
    if(ui.held&&bk_mode()==BK_STEPS){n=dp_hold_count()-1;at=dp.hold;}
    if(!n)return;
    const int w=clampi(200/(n+1),4,24),x=120-w*(n+1)/2;
    for(int i=0;i<=n;i++)cv_rect(x+w*i,28,w-3,3,i==at?TU_PINK:LS_LIP);
}
static void dp_view(const uint8_t *level)
{
    char t[40]={0};
    knob_t k[4];
    const dp_page_t p=dp_now();
    char what[28]={0};
    const int turns=p.keys!=DK_CHAIN&&dp_choice(what);
    const char *title=dp_title(t);
    cv_text(6,33,&FONT_B,title,what[0]?LS_LINE:BK_INK);
    if(turns)sg_knob(228,41,8,BK_EDGE,(int)(dp.turns&15u),15);   /* PRESETS: another one */
    if(what[0])text_r(214,33,text_w(&FONT_B,what)<=200-text_w(&FONT_B,title)?&FONT_B:&FONT_XS,what,TU_PINK);
    if(dp_keys_own()){
        if(!learn.track&&p.keys==DK_CHAIN){dp_chain_view();return;}
        if(!learn.track&&p.page==P_SONG)dp_song_view();
        dp_board(level,!learn.track&&p.page==P_SONG?80:54);
        return;
    }
    if(dp_chording()){                                     /* the notes of the step held; every other key puts one in, takes it out */
        const step_t *st=chord_step(sel_trk(),__builtin_ctz(ui.chord_held?ui.chord_held:1u));
        for(int i=0;i<SN;i++){
            char a[8]={0};
            round_box(4+59*i,60,55,66,3,st->note[i]?TU_PINK:LS_PANEL);
            if(st->note[i]){note_name(st->note[i],a);bk_fit(31+59*i,86,a,50,LS_HOLE);}
            else ls_hole(26+59*i,88,9,10,LS_LIP);
        }
        return;
    }
    dp_knobs(k);
    dp_in();
    const int hill=dp_deep()&&(p.page==P_ENV||p.page==P_ENV2)&&!is_drum(sel_trk());
    uint8_t v[4];
    for(int i=0;i<4;i++)v[i]=(uint8_t)clampi(k[i].num,0,127);
    dp_out();
    if(hill){round_box(4,53,232,93,2,BK_WELL);mo_hill(12,60,216,82,v,0);}
    else dp_columns(k);
    if(p.page<NPAGES&&slot_pg(p.page)>=0&&s_eq(what,"off")){   /* nothing there yet: turn this one */
        sg_knob(88,98,26,BK_EDGE,(int)(plat_ms()/200u%16u),16);
        text_c(88,130,&FONT_XS,"PRESETS",LS_LINE);
    }
}
/* ---- a list */
static void dp_row_sign(int i,int x,int y,uint16_t c)
{
    const char *n=lst.row[i].name;
    const int kind=lst.row[i].kind;
    if(kind==LK_MENU){for(int j=0;j<6;j++){cv_rect(x+j-3,y-6+j,2,2,c);cv_rect(x+j-3,y+5-j,2,2,c);}return;}
    if(dp_starts(n,"clear")||dp_starts(n,"remove")||dp_starts(n,"delete")||dp_starts(n,"init")){sg_trash(x,y,1,c);return;}
    if(dp_starts(n,"save")){sg_box(x,y+7,7,c);sg_arrow(x,y-3,1,c);return;}
    if(dp_starts(n,"copy")){cv_frame(x-7,y-7,10,12,2,LS_CASE,c);cv_round(x-3,y-4,10,12,2,c);return;}
    if(dp_starts(n,"paste")){cv_frame(x-7,y-7,14,14,2,LS_CASE,c);cv_round(x-3,y-3,7,8,1,c);return;}
    if(dp_starts(n,"rand")){cv_round(x-7,y-7,14,14,3,c);for(int j=0;j<3;j++)cv_rect(x-5+4*j,y-5+4*j,2,2,LS_HOLE);return;}
    if(dp_starts(n,"new")){cv_rect(x-6,y-1,13,3,c);cv_rect(x-1,y-6,3,13,c);return;}
    if(kind==LK_ACTION){tu_oval(x,y,5,5,0,c);return;}
    tu_oval(x,y,7,7,0,c);cv_rect(x-1,y-6,2,6,LS_HOLE);     /* a knob: it is turned */
}
static void dp_list_row(int y,int h,int on,const char *name,const char *val,uint16_t ink)
{
    int room=208;
    if(on)round_box(3,y,234,h-2,3,LS_BED);
    if(on)cv_round(3,y,4,h-2,1,TU_PINK);
    if(val&&val[0]){
        char a[28];int n=0;
        while(n<27&&val[n]){a[n]=val[n];n++;}
        a[n]=0;
        while(n&&text_w(&FONT_XS,a)>104)a[--n]=0;
        const int big=text_w(&FONT_B,a)<=104;
        text_r(232,y+(big?3:5),big?&FONT_B:&FONT_XS,a,on?TU_PINK:LS_LINE);
        room-=text_w(big?&FONT_B:&FONT_XS,a)+6;
    }
    char a[40];int n=0;
    while(n<39&&name[n]){a[n]=name[n];n++;}
    a[n]=0;
    while(n&&text_w(&FONT_XS,a)>room)a[--n]=0;
    if(text_w(&FONT_B,a)<=room)cv_text(26,y+3,&FONT_B,a,ink);
    else cv_text(26,y+5,&FONT_XS,a,ink);
}
#define DP_LIST_Y 34
#define DP_LIST_H 172
static int dp_row_h(int i) {return lst.row[i].kind==LK_HEAD?16:24;}
static void dp_list_scroll(void)                           /* (once a frame, before the bands) */
{
    if(dp.top>=lst.n)dp.top=0;
    if(lst.sel<dp.top)dp.top=lst.sel;
    if(dp.top&&dp.top==lst.sel&&lst.row[dp.top-1].kind==LK_HEAD)dp.top--;
    for(;;){
        int h=0;
        for(int i=dp.top;i<=lst.sel&&i<lst.n;i++)h+=dp_row_h(i);
        if(h<=DP_LIST_H||dp.top>=lst.sel)break;
        dp.top++;
    }
}
static void dp_list_view(void)
{
    int y=DP_LIST_Y,act=0;
#if LOOM_CARD
    if(cfb.on){
        for(int i=0;i<FB_ROWS&&cfb.top+i<cfb.n&&y+24<=DP_LIST_Y+DP_LIST_H;i++,y+=24){
            const int r=cfb.top+i,on=r==cfb.sel,fold=cfb.fold[r]||(cfb.up&&!r);
            dp_list_row(y,24,on,cfb.up&&!r?"..":cfb.name[i],0,fold?TU_PINK:BK_INK);
            if(fold){cv_round(9,y+5,6,4,1,TU_PINK);cv_round(9,y+7,13,9,1,TU_PINK);}   /* a folder */
            else sg_speaker(20,y+11,2,fb_in_use(r)?TU_PINK:LS_LINE);
        }
        act=1;
    }else
#endif
    {
        for(int i=dp.top;i<lst.n;i++){
            const int h=dp_row_h(i),on=i==lst.sel,off=lst.row[i].off;
            if(y+h>DP_LIST_Y+DP_LIST_H)break;
            if(lst.row[i].kind==LK_HEAD){cv_text(26,y+1,&FONT_XS,lst.row[i].name,LS_QUIET);cv_rect(3,y+9,18,1,LS_LIP);y+=h;continue;}
            dp_list_row(y,h,on,lst.row[i].name,lst.row[i].val,off?LS_LIP:on?BK_LIGHT:LS_LINE);
            if(lst.row[i].kind!=LK_NOTE)dp_row_sign(i,15,y+11,off?LS_LIP:on?TU_PINK:LS_QUIET);
            y+=h;
        }
        if(dp.top)for(int i=0;i<5;i++)cv_rect(233-i,31+i,2*i+1,1,LS_LINE);   /* (more above, below) */
        if(y+24>DP_LIST_Y+DP_LIST_H)for(int i=0;i<5;i++)cv_rect(228+i,206+i,9-2*i,1,LS_LINE);
        const int kind=lst.n?lst.row[lst.sel].kind:LK_NOTE;
        act=kind==LK_ACTION||kind==LK_MENU||lst.row[lst.sel].id==A_RHYTHM;
        if(!act)for(int i=0;i<4;i++)sg_knob(152+22*i,224,9,cap_ink[i],8,16);   /* any of them turns it */
    }
    cv_rect(0,211,240,1,LS_RAIL);
    sg_button(24,224,B_HOME,LS_LINE);sg_back(60,224,1,LS_LINE);
    sg_knob(92,224,9,BK_EDGE,(int)(lst.sel*3)%16,16);cv_rect(107,219,7,2,LS_LINE);cv_rect(107,223,7,2,TU_PINK);cv_rect(107,227,7,2,LS_LINE);
    if(act){sg_button(182,224,B_SEL,LS_LINE);sg_tick(216,223,8,BK_GREEN);}
}
static void dp_ask_view(void)                              /* what is lost if yes */
{
    sg_trash(120,44,4,BK_NO);
    bk_fit(120,82,ui.ask_q,226,BK_INK);
}
static uint32_t dp_sig(void)
{
    knob_t k[4];
    uint32_t h=hash_u(0x4450u,(uint32_t)dp.front|(uint32_t)dp.at<<8|(uint32_t)dp.hold<<16|(uint32_t)dp.block<<24);
    h=hash_u(h,(uint32_t)dp.bright|(uint32_t)ui.name_slot<<8|(uint32_t)ui.scene_pg<<16|(uint32_t)ui.solo<<20);
    h=hash_u(h,(uint32_t)proj.harmony.count|(uint32_t)dp_chained()<<4|(uint32_t)seq.hm.slot<<8|(uint32_t)learn.track<<16|(uint32_t)learn.n<<24);
    h=hash_u(h,(uint32_t)ls_look|(uint32_t)pats.song.len<<8|(uint32_t)live.armed<<16);
    if(lst.open){
        h=hash_u(h,(uint32_t)lst.sel|(uint32_t)dp.top<<8|(uint32_t)lst.n<<16);
        for(int i=0;i<lst.n;i++){h=hash_s(h,lst.row[i].name);h=hash_s(h,lst.row[i].val);}
#if LOOM_CARD
        if(cfb.on)h=hash_u(hash_s(h,cfb.name[0]),(uint32_t)cfb.sel|(uint32_t)cfb.top<<16);
#endif
        return h;
    }
    char what[28]={0};
    dp_choice(what);h=hash_u(hash_s(h,what),dp.turns);
    dp_knobs(k);
    for(int i=0;i<4;i++)if(k[i].name){h=hash_s(h,k[i].name);h=hash_s(h,k[i].val);h=hash_u(h,(uint32_t)k[i].num);}
    if(dp.front==DF_HARMONY)for(int i=0;i<proj.harmony.count;i++)h=hash_u(h,proj.harmony.block[i].degrees^(uint32_t)proj.harmony.block[i].move<<8^proj.harmony.block[i].root);
    if(dp.front==DF_SONG)for(int i=0;i<pats.song.len;i++)h=hash_u(h,pats.song.slot[i].scene|(uint32_t)pats.song.slot[i].rep<<8);
    return h;
}
