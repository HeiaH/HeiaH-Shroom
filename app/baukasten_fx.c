// SPDX-License-Identifier: MPL-2.0
/* FX: what is done to a track's sound. K1 which effect, K2 how much of it, K3 and K4 the two things that make it what it
 * is (a picture each). It is the track's second slot (dsp/synth.h TP_SLOT): the first belongs to the factory sounds, most
 * of which colour themselves there. Turning is trying: the engine hears it, the project stays as it is until SEL.
 * Where the memory for echo and room is short, they come smaller; what finds none at all is passed over. */
enum { FX_NONE, FX_ROOM, FX_ROBOT, FX_ECHO, FX_SHAKE, FX_CUT, FX_SWIRL, FX_CHOIR, FX_FIRE, FX_OWN, FX_N=FX_OWN };
static const uint8_t fx_rooms[]={RV_STUDIO_S,RV_STUDIO_M,RV_STUDIO_L,RV_HALL};
static const uint8_t fx_times[]={45,58,84,110,118};        /* 1/16, 1/8 T, 1/8, 1/8 D, 1/4 */
static const uint8_t fx_rates[]={1,2,3,4,5,6};             /* one bar .. 1/32 */
static const uint8_t fx_cuts[]={4,3,7,1,12,15,19,2};       /* the gate's patterns, few and plain first */
static const uint8_t fx_steps[]={0,sizeof fx_rooms,sizeof fx_times,sizeof fx_rates,sizeof fx_cuts};
static const uint8_t *const fx_list[]={0,fx_rooms,fx_times,fx_rates,fx_cuts};
/* its effect; K3's value and list (0: 0..top), K4's value; both as they start in FX's chapter; the rest as it begins */
static const struct { char name[8]; uint8_t ef,a,list,b,top,lo_a,lo_b,mix,k[3],x[4]; } fx_kinds[FX_OWN+1]={
    {"Off",EF_OFF,0,0,0,0,0,0,0,{0},{0}},
    {"Room",EF_REVERB,SL_X1,1,SL_K2,127,RV_STUDIO_S,10,70,{127,72,64},{RV_STUDIO_M,0,0,0}},
    {"Robot",EF_CRUSH,SL_K1,0,SL_K2,127,30,10,110,{90,64,0},{0,0,0,0}},
    {"Echo",EF_DELAY,SL_K1,2,SL_K2,112,45,10,76,{84,70,64},{64,127,0,0}},
    {"Shake",EF_TREMOLO,SL_K1,3,SL_K3,127,2,0,110,{4,120,0},{0,0,0,0}},
    {"Cut",EF_GATE,SL_K1,4,SL_K3,127,4,20,127,{3,45,80},{0,19,0,0}},
    {"Swirl",EF_PHASER,SL_K3,0,SL_X1,120,10,0,100,{50,100,50},{80,0,0,0}},
    {"Choir",EF_CHORUS,SL_K1,0,SL_K2,127,10,10,110,{50,90,20},{127,0,0,0}},
    {"Fire",EF_DRIVE,SL_K1,0,SL_K2,127,10,20,110,{80,70,0},{0,0,0,0}},
    {"Mine",EF_OFF,SL_K1,0,SL_K2,127,0,0,0,{0},{0}}
};
static struct {
    uint8_t v[SL_N],was[SL_N];                             /* slot two as it is tried, as the project has it */
    uint8_t trk,draft,muted,learnt;
} fx;

/* ---- a few notes to hear a change by, while the track itself is silent (FX, ARP) */
static struct { uint8_t on,at,trk,hold,n,note[4]; uint32_t t; } au;
static void au_off(void)
{
    for(int i=0;i<au.n;i++){
        int k=0;                                           /* (a key down on the same note has it now) */
        while(k<NKEYS&&!(ui.kmode[k]==KM_PLAY&&ui.owner[k]==au.trk&&ui.knote[k]==au.note[i]))k++;
        if(k==NKEYS)engine_key(au.trk,au.note[i],0,0);
    }
    au.n=0;
}
static void au_stop(void) {au_off();au.on=0;}
static int au_heard(int t)                                 /* the track sounds by itself */
{
    return playing()&&!(seq.mute>>t&1u)&&
           (home_filled(1u<<BLACK_K[t])||seq_bk_bass(&seq,t)||(t==2&&seq.hm.out==3&&seq.hm.active));
}
static void bk_song_key(int *key,int *scale);
static int au_note(int t,int i)                            /* the key's chord, one after the other */
{
    static const uint8_t up[4]={0,4,7,12};
    int key,scale;
    bk_song_key(&key,&scale);
    return scale_snap((role_at(t)==ROLE_BASS?36:60)+key+up[i&3],key,scale);
}
static void au_start(int t,int hold)                       /* four eighths, the last one held (1), then room to ring; 2: one
                                                            * key held for all of it; 3: one key, held and let go, twice */
{
    if(au.on&&au.trk==t)return;
    if(au_heard(t)||seq_writing()||ui.keys)return;
    au_stop();
    au.on=1;au.at=0;au.trk=(uint8_t)t;au.hold=(uint8_t)hold;
    au.t=plat_ms()+(hold>1?40:0);                         /* (the sequencer drops the old player's keys first) */
}
static void au_tick(void)
{
    if(!au.on)return;
    if(seq_writing()||ui.keys||sel_trk()!=au.trk){au_stop();return;}
    const int eighth=300000/(proj.tempo_x10?proj.tempo_x10:1200);
    if((int32_t)(plat_ms()-au.t)<eighth*au.at)return;
    const int i=au.at++;
    if(au.hold==3){
        if(i%6==4)au_off();
        if(i==12)au.on=0;
        else if(i%6==0){
            au.note[0]=(uint8_t)au_note(au.trk,0);
            au.n=1;
            engine_key(au.trk,au.note[0],1,108);
        }
        return;
    }
    if(au.hold==2?i&&i<7:i==4&&au.hold)return;
    if(i<=4||i==7)au_off();
    if(i<(au.hold==2?1:4)){
        static const uint8_t kit[4]={1,3,2,3};             /* kick, hat, snare, hat */
        au.note[0]=is_drum(au.trk)?kit[i]:(uint8_t)au_note(au.trk,i);
        au.n=1;
        engine_key(au.trk,au.note[0],1,i&1?88:108);
    }
    if(i>=8)au.on=0;
}

static int fx_kind(const uint8_t *v)
{
    if(!v[SL_EF]||!v[SL_MIX])return FX_NONE;
    for(int i=1;i<FX_OWN;i++)if(fx_kinds[i].ef==v[SL_EF])return i;
    return FX_OWN;
}
static int fx_pending(void) {return bk.module==9&&memcmp(fx.v,fx.was,sizeof fx.v)!=0;}
static void fx_send(const uint8_t *v)                      /* to the engine alone */
{
    for(int j=0;j<SL_N;j++)if(proj_par[fx.trk][TP_SLOT[1][j]]!=v[j])engine_set(fx.trk,TP_SLOT[1][j],v[j]);
}
static int fx_room_for(const uint8_t *v)
{
    return engine_fits(fx.trk,1,v[SL_EF]==EF_DELAY ? efx_delay_blocks(v[SL_K1],v[SL_X1],seq_tempo(&seq),0,0)
                                                   : efx_need(v[SL_EF],v[SL_EF]==EF_PHASER?v[SL_X2]:v[SL_X1],0));
}
/* a list's place of value v; the last one there is room for (echo, room) */
static int fx_place(int list,int v)
{
    int i=0;
    while(i<fx_steps[list]-1&&fx_list[list][i]<v&&list!=1&&list!=4)i++;
    if(list==1||list==4)while(i<fx_steps[list]-1&&fx_list[list][i]!=v)i++;
    return i;
}
static int fx_most(int kind)
{
    const int list=fx_kinds[kind].list;
    int i=list?fx_steps[list]-1:0;
    uint8_t v[SL_N];
    memcpy(v,fx.v,sizeof v);
    if(list==1||list==2)for(;i>0;i--){
        v[fx_kinds[kind].a]=fx_list[list][i];
        if(fx_room_for(v))break;
    }
    return i;
}
static int fx_begin(int kind)                              /* the effect as it begins; 0: no memory for it */
{
    uint8_t *v=fx.v;
    memset(v,0,SL_N);
    if(!kind)return 1;
    v[SL_EF]=fx_kinds[kind].ef;
    v[SL_MIX]=fx_kinds[kind].mix;
    memcpy(v+SL_K1,fx_kinds[kind].k,3);
    memcpy(v+SL_X1,fx_kinds[kind].x,4);
    if(fx_room_for(v))return 1;
    if(fx_kinds[kind].list!=1&&fx_kinds[kind].list!=2)return 0;
    v[fx_kinds[kind].a]=fx_list[fx_kinds[kind].list][fx_most(kind)];
    return fx_room_for(v);
}
static int fx_span(int k)                                  /* how many values a knob has now (a list: 1) */
{
    const int kind=fx_kind(fx.v);
    return !k||(k==2&&fx_kinds[kind].list) ? 1 : k==3&&kind ? fx_kinds[kind].top : 127;
}
static void fx_hear(void)
{
    const int k=fx_kind(fx.v);
    if((seq.mute>>fx.trk&1u)&&fx.draft){set_mute(fx.trk,0);fx.muted=1;}   /* (to be heard at all; HOME puts it back) */
    fx_send(fx.v);
    if(au.on)return;
    au_start(fx.trk,k!=FX_ROOM&&k!=FX_ECHO&&k!=FX_NONE);
    if(k==FX_CUT){                                         /* its pattern runs on: come in on a beat of it */
        const float at=efx_song*0.25f;
        au.t+=(uint32_t)((1.0f-(at-(float)(int)at))*(float)(600000/(proj.tempo_x10?proj.tempo_x10:1200)));
    }
}
static int fx_open(void)
{
    const int t=sel_trk();
    if(seq_writing()){say_no("STOP REC",0);return 0;}
    if(is_midi(t)){say_no("NO SOUND HERE",0);return 0;}
    fx.trk=(uint8_t)t;
    for(int j=0;j<SL_N;j++)fx.was[j]=proj.trk[t].par[TP_SLOT[1][j]];
    memcpy(fx.v,fx.was,sizeof fx.v);
    fx.draft=fx.muted=0;
    return 1;
}
static void fx_close(void)                                 /* what isn't taken is gone */
{
    au_stop();
    memcpy(fx.v,fx.was,sizeof fx.v);
    fx_send(fx.v);
    if(fx.muted)set_mute(fx.trk,1);
    fx.draft=fx.muted=0;
}
static void fx_change(int k,int delta,int reset)
{
    int kind=fx_kind(fx.v);
    const int own=fx_kind(fx.was),d=delta>0?1:-1;
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(!k){                                                /* (the sound's own stands before the first) */
        uint8_t before[SL_N];
        int at=kind==FX_OWN?-1:kind;
        memcpy(before,fx.v,sizeof before);
        fx.learnt=1;
        do{
            at=reset?FX_NONE:at+d;
            if(at<(own==FX_OWN?-1:0)||at>=FX_N){memcpy(fx.v,before,sizeof fx.v);return;}   /* (nothing further on) */
            if(at<0||at==own){memcpy(fx.v,fx.was,sizeof fx.v);break;}
        }while(!fx_begin(at));
    }else if(!kind){say_no("TURN EFFECT",0);return;}
    else if(k==1)fx.v[SL_MIX]=(uint8_t)(reset?(kind==FX_OWN?fx.was[SL_MIX]:fx_kinds[kind].mix):clampi(fx.v[SL_MIX]+delta,4,127));
    else{
        const int j=k==2?fx_kinds[kind].a:fx_kinds[kind].b,list=k==2?fx_kinds[kind].list:0;
        const int def=kind==FX_OWN?fx.was[j]:j<=SL_K3?fx_kinds[kind].k[j-SL_K1]:fx_kinds[kind].x[j-SL_X1];
        int top=k==3?fx_kinds[kind].top:127;
        if(kind==FX_OWN&&EFX[fx.v[SL_EF]%NEF].kind[k-2]==EK_LIST)top=2;
        if(list)fx.v[j]=fx_list[list][clampi(fx_place(list,reset?def:fx.v[j])+(reset?0:d),0,fx_most(kind))];
        else fx.v[j]=(uint8_t)(reset?def:clampi(fx.v[j]+(top<16?d:delta),0,top));
    }
    fx.draft=1;
    fx_hear();
}
static void fx_take(void)
{
    if(seq_writing()){say_no("STOP REC",0);return;}
    undo.valid=0;                                          /* (a step of its own, not the last sound's) */
    undo_sound(fx.trk);
    for(int j=0;j<SL_N;j++)proj.trk[fx.trk].par[TP_SLOT[1][j]]=fx.v[j];
    sound_edits|=1u<<fx.trk;
    memcpy(fx.was,fx.v,sizeof fx.was);
    fx.draft=fx.muted=0;
    mark_dirty();
    say("TAKEN","HOME+REC UNDO");
}
/* Another sound on a track (PRESETS): the effect put on it by hand stays, unless the new one brings its own */
static int fx_keep(int t,uint8_t *v)
{
    for(int j=0;j<SL_N;j++)v[j]=proj.trk[t].par[TP_SLOT[1][j]];
    const int k=is_midi(t)?0:fx_kind(v);
    return k&&k!=FX_OWN;
}
static void fx_back(int t,const uint8_t *v)
{
    if(proj.trk[t].par[TP_SLOT[1][SL_EF]]&&proj.trk[t].par[TP_SLOT[1][SL_MIX]])return;
    for(int j=0;j<SL_N;j++){
        proj.trk[t].par[TP_SLOT[1][j]]=v[j];
        engine_set(t,TP_SLOT[1][j],v[j]);
    }
}
