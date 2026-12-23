// SPDX-License-Identifier: MPL-2.0
/* Native 240x240. Each band uses the existing 60-row canvas. */
#define BK_BG RGB(8,13,19)
#define BK_WELL RGB(22,29,39)
#define BK_INK RGB(234,242,239)
#define BK_MID RGB(163,178,188)
#define BK_EDGE RGB(60,72,84)
#define BK_RED RGB(255,72,72)
static const char *const bk_titles[]={"Modules","Grid","Sound","Mixer","Clear bar"};
static const char *const bk_controls[][4]={
    {"Beat","Bass","Melody","Harmony"},{"Tempo","Length","Swing","Level"},
    {"Pattern","Length","Divide","Swing"},{"Filter","Release","Shape","Space"},
    {"Pan","Space","Send 1","Level"},{"","","",""},
    {"Key","Phrase","Color","Bass"},{"Force","Length","Chance","Pitch"}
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
/* Exactly one level per key. Active beats pattern activity, mute beats data. */
static int bk_light(int k,unsigned mode,unsigned filled,unsigned heard)
{
    int b=ordinal(BLACK_K,11,k), w=ordinal(WHITE_K,16,k);
    if(ui.keys>>k&1u)return 3;
    if(mode==BK_HOME){
        if(b>=0 && b<NTRK)return b==sel_trk()?3:(filled>>k&1u)?2:1;
        if(b>=8)return b==9&&!quick_clip.kind?0:1;
        if(w<0||w>=5)return 0;
        return (bk.hidden>>w&1u)?(w==1&&bk_in_use()?2:0):bk.module==w+1?3:1;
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
    return (heard>>k&1u)?3:1;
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
    unsigned guide=HOME_BIT|1u<<B_EDIT|1u<<B_SEL|1u<<B_GLO|1u<<B_SEQ|1u<<B_REC;
    if(!(bk.hidden&32))guide|=1u<<B_FX|1u<<B_ENV|1u<<B_LFO|1u<<B_ARP;
    unsigned bright=ui.btn | (pulse?1u<<B_PLAY:0) | (ui.dirty?1u<<B_SAVE:0);
    if(seq.rec && (!seq.rec_wait||pulse))bright|=1u<<B_REC;
    if(bk_map())bright|=HOME_BIT;
    else if(ui.ask||bk.menu||(bk.module==2&&bh_pending()))bright|=1u<<B_SEL;
    else if(!bk.module){
        if(bk.page==BK_SOUND)bright|=1u<<B_EDIT;
        if(bk.page==BK_MIX)bright|=1u<<B_GLO;
        if(bk.page==BK_PROJECT)bright|=1u<<B_SAVE;
    }
    int seqlevel=bk.page==BK_GRID&&!bk.module?(bk.loan?3:bar):-1;
    if(!proj.lights){masks[1]=masks[2]=masks[3]=0;guide=0;seqlevel=-1;}
    loom_lights(bright,masks[3],0,masks[1]|masks[2],proj.lights!=0,seqlevel,guide);
    plat_lights_mid(seqlevel==2?1u<<B_SEQ:0,masks[2]);
}
static void bk_keys(const uint8_t *level)
{
    static const uint16_t led[]={BK_BG,RGB(90,103,117),BK_MID,BK_INK};
    static const char *const caption[]={"Play","Steps","Mute","Slot","Chord","Home"};
    cv_rect(0,144,240,36,BK_WELL);
    int mode=bk_mode();
    if(mode==BK_PLAY || mode==BK_DEGREES){
        if(mode==BK_PLAY){
            /* Same 11x11 depressed key as the browser. Lead keeps its notes. */
            static const uint16_t play[]={0x070,0x070,0x1fc,0xf8,0x70,0x20,0x707,0x505,0x575,0x777,0x070};
            for(int j=0;j<11;j++)for(int i=0;i<11;i++)
                if(play[j]>>i&1)cv_rect(16+i,148+j,1,1,BK_INK);
        }else start_icon(3,14,146,BK_INK,1);
        text_center_xs(21,162,caption[mode],BK_INK);
    }else text_center_xs(21,154,caption[mode],BK_INK);
    for(int i=0;i<16;i++)cv_rect(44+12*i,149,10,26,led[level[WHITE_K[i]]]);
    for(int i=0;i<11;i++){
        int k=BLACK_K[i],x=39+12*(k-i);
        cv_rect(x,148,9,17,BK_BG);cv_rect(x+1,148,7,16,led[level[k]]);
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
static void bk_tiles(void)
{
    int t=sel_trk(), row=bk.module==2?6:bk.module?5:ui.held?7:bk.page;
    const uint8_t *p=proj.trk[t].par;
    tpat_t *tp=tpat(t);
    for(int i=0;i<4;i++){
        char a[32]={0};
        int x=60*i+1, cx=x+29, v=0,max=127;
        const char *label=bk_controls[row][i], *name=a;
        uint16_t c=cap_ink[i];
        if(row==BK_SOUND||row==BK_MIX){
            int param=bk_param(i);
            const tp_info_t *info=tp_info_par(param,p);
            if(row==BK_SOUND&&(sel_drum()||i==2||is_midi(t)||(is_acid(t)&&i==1)))label=info->name;
            v=p[param];max=info->hi;
        }else if(row==BK_OVERVIEW){
            v=i==0?proj.tempo_x10/10:i==1?tp_len(tp):i==2?tp->groove:p[TP_LEVEL];
            max=i==0?220:i==1?256:127;
        }else if(row==BK_GRID){
            v=!i?cued_pat(t)+1:i==1?tp_len(tp):i==2?tp->scale:tp->groove;
            max=!i?8:i==1?256:i==2?NTS-1:99;
            if(i==2){static const char *const divs[NTS]={"1/32","1/16","1/8","3/16","1/4","5/16","3/8","1/2","1 bar"};name=divs[tp->scale%NTS];}
            if(pat_none(t))name="-";
        }else if(row==6){
            if(!i){v=bh.edit.root+12*hm_moves[bh.edit.move].minor;max=23;s_cat(s_cat(a,NOTE_NAME[v%12]),v>=12?"m":"");}
            if(i==1){v=bh.phrase;max=5;name=bh_names[v];}
            if(i==2){v=bh.edit.color;max=5;name=bh_colors[v];}
            if(i==3){v=bh.bass;max=2;name=v?"T2":"Off";}
        }else if(row==7){
            v=bk_step_value(i,&max,a);
        }
        if(!a[0] && name==a && row!=BK_START && row!=BK_PROJECT)num_i(v,a);
        cv_rect(x,181,58,59,BK_WELL);
        cv_rect(x+4,199,50,2,BK_EDGE);
        int center=(row==BK_MIX&&i==0) ? 64 : 0;
        int bipolar=(row==BK_OVERVIEW&&i==2)||(row==BK_GRID&&i==3);
        if(bipolar||center){
            int d=clampi((v-center)*25/(bipolar?99:64),-25,25);
            cv_rect(cx+(d<0?d:0),199,d<0?-d:d+1,2,c);
        }else if(row==6 || (row==BK_GRID && i==2)){
            cv_rect(x+4+clampi(v*46/(max?max:1),0,46),198,4,4,c);
        }else cv_rect(x+4,199,clampi(v*50/(max?max:1),0,50),2,c);
        char number[]={'K',(char)('1'+i),0};
        cv_text(x+4,182,&FONT_XS,number,c);
        for(int j=0;j<=i;j++)cv_rect(x+49-j*5,188,3,3,c);
        if(row==BK_START)start_icon(i,cx-6,204,c,1);
        else bk_fit(cx,203,name,54,BK_INK);
        bk_fit(cx,221,label,54,c);
    }
}
static void bk_chords(void)
{
    int pos=bk_slot(),pending=bh_pending();
    int d=bh.held?bh.degree:bh_at(pos);
    char a[32];
    if(d)harmony_name(a,bh_chord(d));else s_cat(a,"-");
    start_icon(3,9,37,BK_INK,1);
    text_center_b(64,35,a,BK_INK);
    text_r(233,34,&FONT_XS,bh.bass?"T3 + T2":"T3",BK_INK);
    text_r(177,34,&FONT_XS,pending?"PREVIEW":"PART",BK_MID);
    for(int i=0;i<8;i++){
        int x=4+i*29,deg=bh_at(i),solid=deg&&!pending;
        uint16_t fg=solid?BK_BG:BK_INK;
        cv_frame(x,56,27,47,4,i==pos?BK_INK:BK_EDGE,solid?BK_INK:BK_BG);
        if(deg){
            hm_block_t b=bh.edit;b.color=1;
            uint8_t ch=hm_chord(b,i);
            s_cat(s_cat(a,NOTE_NAME[ch&15]),(ch>>4)==13?"o":ui_label(hm_suffix,ch>>4));
            bk_fit(x+13,60,a,21,fg);
            bk_num(x+13,81,deg,fg);
        }else text_center_xs(x+13,68,"-",BK_MID);
        if(i==pos)cv_rect(x,105,27,3,BK_INK);
        if(bk.loan)num_s(i+9,s_chr(a,'W'));else num_s(i+1,a);
        text_center_xs(x+13,109,a,i==pos?BK_INK:BK_MID);
    }
    cv_text(5,126,&FONT_XS,!bk.loan?"HOME+W2  KEYS":bh.held?"W9-16  PLACE":"W1-8  HOLD",BK_INK);
    text_r(234,126,&FONT_XS,pending?"SEL  TAKE":"SEL  MENU",BK_INK);
}
static void bk_map_view(void)
{
    for(int i=0;i<8;i++){
        char a[]={'B',(char)('1'+i),0};
        int x=4+i*29,on=i==sel_trk();
        cv_round(x,33,27,38,4,on?BK_INK:BK_WELL);
        home_glyph(role_glyph[role_at(i)],x+6,37,2,on?BK_BG:BK_INK);
        text_center_xs(x+13,53,a,on?BK_BG:BK_INK);
    }
    for(int i=0;i<5;i++){
        int x=2+47*i,hidden=bk.hidden>>i&1u,used=i==1&&bk_in_use();
        static const char *const names[]={"Groove","Harmony","Melody","Song","Live"};
        cv_frame(x,75,47,39,4,!hidden||used?BK_INK:BK_EDGE,hidden?BK_BG:BK_INK);
        if(hidden&&!used)text_center_b(x+23,77,"+",BK_INK);
        else if(i==1)start_icon(3,x+16,79,hidden?BK_INK:BK_BG,1);
        else bk_num(x+23,77,i+1,BK_BG);
        text_center_xs(x+23,96,names[i],hidden?BK_MID:BK_BG);
    }
    text_center_xs(120,123,"B9 COPY     B10 PASTE     B11 DOUBLE",BK_INK);
}
static void bk_grid_view(void)
{
    int t=sel_trk(),kit=sel_drum();
    const tpat_t *tp=sel_tpat();
    char a[16];
    num_s(ui.bar+1,s_cat(a,"Bar "));
    cv_text(5,31,&FONT_XS,a,BK_MID);
    text_r(234,31,&FONT_XS,seq_bk_bass(&seq,t)?"HARMONY PLAYS":kit?sel_dsound_name():bk.loan?"STEPS":"PIANO ROLL",BK_INK);
    if(pat_none(t)){text_center_b(120,77,"NO PATTERN",BK_INK);return;}
    int lo=127,hi=0;
    if(!kit)for(int i=0;i<16;i++){
        const step_t *s=ui_step(tp,step_shown(i));
        for(int j=0;j<SN&&s->note[j];j++){if(s->note[j]<lo)lo=s->note[j];if(s->note[j]>hi)hi=s->note[j];}
    }
    for(int i=0;i<16;i++){
        int sh=step_shown(i), x=3+15*i;
        const step_t *s=ui_step(tp,sh);
        cv_rect(x,51,13,86,sh>=tp_len(tp)?BK_BG:(i%4?BK_WELL:BK_EDGE));
        if(kit){
            for(int j=0;j<NDRUM;j++){
                int y=52+j*8;
                if(j==sel_dsound())cv_rect(x,y,13,6,RGB(81,96,110));
                if(kit_has(s,j+1))cv_rect(x+1,y,11,6,BK_INK);
            }
        }else for(int j=0;j<SN&&s->note[j];j++)
            cv_rect(x,hi>lo?130-76*(s->note[j]-lo)/(hi-lo):92,13,6,BK_INK);
        if(playing() && eng_step[t]==sh)cv_rect(x,139,13,3,BK_INK);
    }
}
static void bk_menu_view(void)
{
    if(ui.ask||bk.menu==BK_ADD){
        if(ui.ask)bk_fit(120,58,ui.ask_q,225,BK_INK);
        else{
            text_center_s(120,41,"ADD MODULE?",BK_MID);
            text_center_b(120,64,bk_modules[bk.pending-1],BK_INK);
        }
        text_center_s(60,99,"HOME  NO",BK_MID);
        cv_round(125,92,104,30,6,BK_INK);
        text_center_b(177,99,"SEL  YES",BK_BG);
        return;
    }
    int n=bk_rows(),from=clampi(bk.row-3,0,n>5?n-5:0);
    for(int i=from;i<n&&i<from+5;i++){
        int y=30+(i-from)*22,on=i==bk.row;
        const char *title;
        if(bk.menu==BK_SLOT)title=i?"Save here":"Open project";
        else if(bk.menu==BK_MODULES)title=i==6?"Show all":i==5?"Depth":bk_modules[i];
        else if(bk.menu==BK_DETAILS)title=i?"Remove":"Hide";
        else title=bk_titles[i];
        if(on)cv_round(5,y,230,21,4,BK_INK);
        cv_text(14,y+3,&FONT_S,title,on?BK_BG:BK_INK);
        if(bk.menu==BK_MODULES&&i<6)
            text_r(226,y+3,&FONT_XS,(bk.hidden>>i&1u)?(i==1&&bk_in_use()?"USED":"+ "):"ON",on?BK_BG:BK_INK);
        else if(on)text_r(226,y+3,&FONT_XS,"SEL",BK_BG);
    }
}
static void bk_main(void)
{
    int t=sel_trk(),map=bk_map();
    char a[32];
    cv_rect(0,0,240,26,BK_WELL);
    if(bk.page){
        cv_text(5,5,&FONT_B,TRACK_NAME[t],BK_INK);
        home_glyph(role_glyph[role_at(t)],30,6,2,BK_INK);
        const char *title=map?"HOME":bk.module?bk_modules[bk.module-1]:bk_pages[bk.page];
        cv_text(51,5,&FONT_B,title,BK_INK);
    }else cv_text(7,5,&FONT_B,"MYCEL     " MYCEL_VERSION,BK_INK);
    num_s(proj.tempo_x10/10,a);
    text_r(202,5,&FONT_B,a,BK_INK);
    if(playing())for(int i=0;i<6;i++)cv_rect(210+i,7+i,1,12-2*i,BK_INK);
    else cv_rect(209,9,8,8,BK_MID);
    cv_round(225,9,8,8,4,seq.rec?BK_RED:BK_EDGE);
    if(map)bk_map_view();
    else if(bk.menu||ui.ask)bk_menu_view();
    else if((int32_t)(ui.msg_until-plat_ms())>0){
        cv_frame(7,55,226,56,6,BK_INK,BK_WELL);
        bk_fit(120,ui.msg[1][0]?63:75,ui.msg[0],216,BK_INK);
        if(ui.msg[1][0])bk_fit(120,85,ui.msg[1],216,BK_MID);
    }
    else if(bk.module==2)bk_chords();
    else if(bk.module){
        text_center_b(120,59,bk_modules[bk.module-1],BK_INK);
        text_center_xs(120,92,"HOME   BACK",BK_MID);
    }else if(!bk.page){
        text_center_b(120,43,"START WITH",BK_INK);
        text_center_s(120,69,"K1    K2    K3    K4",BK_MID);
        cv_round(42,100,156,29,6,BK_WELL);
        text_center_s(120,106,bk.focus==4?"SEL    CONTINUE":start_name[bk.focus],BK_INK);
    }else if(bk.page==BK_GRID)bk_grid_view();
    else if(bk.page==BK_SOUND){
        const uint8_t *par=proj.trk[t].par;
        bk_fit(120,34,sel_drum()?sel_dsound_name():proj.trk[t].name,220,BK_INK);
        int cut=par[bk_param(0)],tail=par[bk_param(1)];
        int peak=15+cut*135/127, end=peak+15+tail*(211-peak)/127;
        for(int x=0;x<226;x++){
            int v=x<peak?45*x/peak:x<end?45*(end-x)/(end-peak):0;
            cv_rect(7+x,113-v,1,v+1,BK_WELL);
            cv_rect(7+x,111-v,1,3,BK_INK);
        }
        text_center_xs(120,122,seq_bk_bass(&seq,t)?"HARMONY PLAYS":ui_label(role_title,role_at(t)),BK_MID);
    }else if(bk.page==BK_PROJECT){
        for(int i=0;i<NPROJ;i++){
            int x=5+78*i,on=i==bk.place;
            cv_frame(x,39,74,89,6,on?BK_INK:BK_EDGE,BK_WELL);
            num_s(i+1,s_chr(a,'W'));text_center_b(x+37,49,a,BK_INK);
            text_center_xs(x+37,80,i==proj_slot?"OPEN":project_exists(i)?"SAVED":"EMPTY",BK_MID);
            if(on)text_center_xs(x+37,105,"SEL",BK_INK);
        }
    }else for(int i=0;i<NTRK;i++){
        int x=4+29*i,on=i==t,muted=seq.mute>>i&1;
        uint16_t paper=on?BK_INK:BK_WELL, ink=on?BK_BG:muted?BK_EDGE:BK_INK;
        cv_round(x,34,27,101,5,paper);
        if(bk.page==BK_OVERVIEW && seq_bk_bass(&seq,i))start_icon(3,x+6,40,ink,1);
        else home_glyph(role_glyph[role_at(i)],x+6,41,2,ink);
        bk_num(x+13,59,i+1,ink);
        if(bk.page==BK_MIX){
            int v=proj.trk[i].par[TP_LEVEL]*42/127;
            if(!muted)cv_rect(x+8,124-v,11,v+1,ink);
            else text_center_xs(x+13,100,"X",ink);
        }else{
            if(!pat_none(i)){
                const tpat_t *tp=tpat(i);
                for(int j=0;j<16;j++){
                    int at=eng_step[i]/16*16+j;
                    if(at>=tp_len(tp))continue;
                    uint16_t c=step_empty(ui_step(tp,at))?BK_EDGE:ink;
                    cv_rect(x+4+5*(j%4),79+6*(j/4),4,4,c);
                    if(playing() && at==eng_step[i])cv_rect(x+4+5*(j%4),83+6*(j/4),4,1,ink);
                }
                num_s(cur_pat(i)+1,s_chr(a,'P'));
            }else s_cat(a,"-");
            text_center_xs(x+13,110,muted?"X":seq_bk_bass(&seq,i)?"HM":a,ink);
        }
    }
}
static void tu_draw(void);
static void bk_draw(void)
{
    if(tu.on){tu_draw();return;}
    uint8_t levels[NKEYS];
    bk_lights(levels);
    uint32_t sig=hash_pair(sp_in_t,ui.act_t);
    sig=hash_u(sig,sel_trk() | (ui.btn<<4));
    sig=hash_u(sig,ui.msg_until);
    sig=hash_u(sig,ui.dirty | (seq_bk_bass(&seq,1)<<1));
    if(!bk.module && (bk.page==BK_SOUND || bk.page==BK_MIX))
        for(int k=0;k<4;k++)sig=hash_u(sig,proj.trk[sel_trk()].par[bk_param(k)]);
    sig=hash_u(sig,playing() | (seq.rec<<1) | (bk_map()<<2) | (seq.hm.pos<<3) |
                    (bk_mode()<<8) | ((unsigned)((int32_t)(ui.msg_until-plat_ms())>0)<<12));
    sig=hash_u(sig,seq.mute);sig=hash_u(sig,proj.tempo_x10);sig=hash_u(sig,cur_scene());
    sig=hash_u(sig,bk.module | (bk.page<<8) | (bk.menu<<12));
    uint32_t key=0, tiles=sig;
    for(int i=0;i<NKEYS;i++)key=hash_u(key,levels[i]);
    if(!bk.module && bk.page==BK_OVERVIEW)
        for(int i=0;i<NTRK;i++)sig=hash_u(sig,eng_step[i]);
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
