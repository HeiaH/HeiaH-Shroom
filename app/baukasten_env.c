// SPDX-License-Identifier: MPL-2.0
/* ENV and LFO: how a note begins and dies away, and how it moves by itself while it sounds. Both are a few of the track's
 * own sound values (mo_par), tried like FX and ARP: the engine hears every turn, the project stays as it is until SEL.
 * ENV: K1 how softly it starts, K2 how fast it falls, K3 how loud it stays while the key is down, K4 how long it rings on.
 * LFO: K1 what moves (the filter, the pitch, the loudness, left and right, the wave), K2 how far, K3 how fast, in time
 * with the song, K4 in which shape. Only one of the two is open, so they share one draft. */
enum { LF_NONE, LF_FILTER, LF_PITCH, LF_LOUD, LF_SIDES, LF_WAVE, LF_OWN, LF_N=LF_OWN };
enum { MV_TYPE, MV_SPEED, MV_FAR, MV_DEST, MV_KNOB, MV_FORM, MV_N };
enum { MO_FORMS=5, MO_SPEEDS=6, MO_PLUCK=40 };             /* (a fall shorter than that is only a click) */
static const uint8_t mo_par[2][MV_N]={{TP_A,TP_D,TP_S,TP_R},{TP_LTYPE,TP_LSPEED,TP_LAMT,TP_LDEST,TP_LX,TP_LX2}};
/* where it goes (synth.h LD_*), its knob there, how far it goes at most, as it begins: how far, how fast */
static const struct { uint8_t dest,knob,top,far,speed; } lf_kinds[LF_OWN]={
    {0,0,0,0,0},{LD_FILTER,0,63,30,3},{LD_AMP,1,24,3,5},{LD_AMP,0,63,40,4},{LD_AMP,2,63,50,2},{LD_SYNTH,0,63,34,3}
};
static const uint8_t lf_forms[MO_FORMS]={1,0,2,3,4};       /* round, on and off, up, down, by the dice */
static const uint8_t en_tops[4]={100,115,127,115};         /* (beyond that a note takes many seconds) */
static struct { uint8_t v[MV_N],was[MV_N],trk,draft,muted,learnt,soft; } mo;   /* as it is tried, as the project has it */

static int tu_teaching(void);
static int mo_lfo(void) {return bk.module==7;}
static int mo_values(void) {return mo_lfo()?MV_N:4;}
static int lf_kind(const uint8_t *v)
{
    if(v[MV_TYPE]==LT_OFF)return LF_NONE;
    if(v[MV_TYPE]==LT_WAVE&&v[MV_FAR]>=64)
        for(int i=1;i<LF_OWN;i++)if(lf_kinds[i].dest==(v[MV_DEST]&3)&&lf_kinds[i].knob==v[MV_KNOB])return i;
    return LF_OWN;
}
static int mo_pending(void) {return (bk.module==6||bk.module==7)&&memcmp(mo.v,mo.was,(size_t)mo_values())!=0;}
static void mo_send(const uint8_t *v)                      /* to the engine alone */
{
    const uint8_t *p=mo_par[mo_lfo()];
    for(int j=0;j<mo_values();j++)if(proj_par[mo.trk][p[j]]!=v[j])engine_set(mo.trk,p[j],v[j]);
}
static int lf_speed(void)                                  /* its place among 1 bar .. 1/32; one that runs free: the nearest */
{
    const int v=mo.v[MV_SPEED];
    if(v<8)return clampi(v-1,0,MO_SPEEDS-1);
    int i=0;
    for(float hz=efx_lfo_hz(v,120.0f);i<MO_SPEEDS-1&&efx_lfo_hz(i+1,120.0f)*1.42f<hz;)i++;
    return i;
}
static int lf_form(void)
{
    int i=0;
    while(i<MO_FORMS-1&&lf_forms[i]!=mo.v[MV_FORM])i++;
    return i;
}
static int lf_there(int kind)                              /* this sound has it: a wave to turn, not a list */
{
    if(kind!=LF_WAVE)return 1;
    const int e=ui_engine(mo.trk),k=tp_info(TP_E1,e)->kind;
    return e!=EG_SAMPLE&&e!=EG_MULTI&&e!=EG_SLICE&&k!=PK_NAMES&&k!=PK_SAMPLE&&k!=PK_INST&&k!=PK_SWITCH;
}
static int mo_has(int k)                                   /* there is something on this knob */
{
    if(!mo_lfo())return k!=2||!is_acid(mo.trk);            /* (the 303 falls by itself: nothing it stays at) */
    const int kind=lf_kind(mo.v);
    return !k||(kind&&kind!=LF_OWN);
}
static int mo_top(int k)                                   /* how far a knob goes, from 0 */
{
    if(!mo_lfo())return tu_teaching()&&!k?78:en_tops[k];   /* (a short note that starts slower than this is not heard) */
    const int kind=lf_kind(mo.v);
    return k==1?lf_kinds[kind%LF_OWN].top:k==2?MO_SPEEDS-1:k==3?MO_FORMS-1:LF_N;
}
static int mo_at(int k)                                    /* where it stands */
{
    if(!mo_lfo())return mo.v[k];
    return !k?lf_kind(mo.v):k==1?clampi(mo.v[MV_FAR]-64,0,63):k==2?lf_speed():lf_form();
}
static int mo_span(int k) {return mo_lfo()&&k!=1?1:mo_top(k);}
static void mo_hear(void)
{
    if((seq.mute>>mo.trk&1u)&&mo.draft){set_mute(mo.trk,0);mo.muted=1;}   /* (HOME puts it back) */
    mo_send(mo.v);
    au_start(mo.trk,mo_lfo()?2:3);
}
static int mo_open(void)
{
    if(seq_writing()){say_no("STOP REC",0);return 0;}
    if(is_drum(sel_trk()))for(int i=4;i<4+NTRK;i++)        /* (each drum has its own, deeper down: to the melody) */
        if(!is_drum(i%NTRK)){proj.trk_sel=ui.last_inst=(uint8_t)(i%NTRK);seq.rec_target=proj.trk_sel;break;}
    const int t=sel_trk();
    if(is_drum(t)||is_midi(t)){say_no("NO SOUND HERE",0);return 0;}
    mo.trk=(uint8_t)t;
    return 1;
}
static void mo_begin(void)                                 /* bk.module says which of the two: what the project has */
{
    for(int j=0;j<MV_N;j++)mo.v[j]=mo.was[j]=proj.trk[mo.trk].par[mo_par[mo_lfo()][j]];
    mo.draft=mo.muted=mo.soft=0;
}
static void mo_close(void)                                 /* what isn't taken is gone */
{
    au_stop();
    memcpy(mo.v,mo.was,sizeof mo.v);
    mo_send(mo.v);
    if(mo.muted)set_mute(mo.trk,1);
    mo.draft=mo.muted=0;
}
static void lf_begin(int kind)
{
    const int own=lf_kind(mo.v);
    const uint8_t form=own&&own!=LF_OWN?mo.v[MV_FORM]:1;   /* (from one to the next the shape stays) */
    memset(mo.v,0,sizeof mo.v);
    mo.v[MV_FAR]=64;
    if(!kind)return;
    mo.v[MV_TYPE]=LT_WAVE;
    mo.v[MV_SPEED]=(uint8_t)(1+lf_kinds[kind].speed);
    mo.v[MV_FAR]=(uint8_t)(64+lf_kinds[kind].far);
    mo.v[MV_DEST]=(uint8_t)(lf_kinds[kind].dest+LD_FREE);  /* (it goes on over the notes: a slow one gets somewhere) */
    mo.v[MV_KNOB]=lf_kinds[kind].knob;
    mo.v[MV_FORM]=form;
}
static void mo_change(int k,int delta,int reset)
{
    const int d=delta>0?1:-1;
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(!mo_lfo()){
        if(!mo_has(k))return;
        const int v=mo.v[k],top=mo_top(k);
        mo.v[k]=(uint8_t)(reset?mo.was[k]:clampi(v+delta,0,v>top&&delta>0?v:top));
    }else{
        const int kind=lf_kind(mo.v),own=lf_kind(mo.was);
        if(!k){                                            /* (the sound's own stands before the first) */
            int at=reset?LF_NONE:(kind==LF_OWN?-1:kind)+d;
            if(at>0&&at<LF_N&&!lf_there(at))at+=d;
            mo.learnt=1;
            if(at<(own==LF_OWN?-1:0)||at>=LF_N)return;
            if(at<0||at==own)memcpy(mo.v,mo.was,sizeof mo.v);
            else lf_begin(at);
        }else if(!kind){say_no("TURN WHAT MOVES",0);return;}
        else if(!mo_has(k))return;
        else if(k==1)mo.v[MV_FAR]=(uint8_t)(64+(reset?lf_kinds[kind].far:clampi(mo_at(1)+delta,0,mo_top(1))));
        else if(k==2)mo.v[MV_SPEED]=(uint8_t)(1+(reset?lf_kinds[kind].speed:clampi(lf_speed()+d,0,MO_SPEEDS-1)));
        else mo.v[MV_FORM]=lf_forms[reset?0:clampi(lf_form()+d,0,MO_FORMS-1)];
    }
    mo.draft=1;
    mo_hear();
}
static void mo_take(void)
{
    if(seq_writing()){say_no("STOP REC",0);return;}
    undo.valid=0;                                          /* (a step of its own, not the last sound's) */
    undo_sound(mo.trk);
    for(int j=0;j<mo_values();j++)proj.trk[mo.trk].par[mo_par[mo_lfo()][j]]=mo.v[j];
    sound_edits|=1u<<mo.trk;
    memcpy(mo.was,mo.v,sizeof mo.was);
    mo.draft=mo.muted=0;
    mark_dirty();
    say("TAKEN","HOME+REC UNDO");
}
/* ---- in a lesson (baukasten_tutor.c): knob k starts where its turning is heard, and what stays when it is learnt */
static void mo_low(int k)
{
    if(!mo_lfo()){
        if(k==1){mo.v[1]=MO_PLUCK;mo.v[2]=0;}                    /* falls to nothing: faster, slower */
        if(k==2){mo.v[1]=52;mo.v[2]=0;}
        if(k==3){mo.v[2]=mo.v[2]<90?90:mo.v[2];mo.v[3]=0;}
        if(k&&mo.v[0]>40)mo.v[0]=40;                       /* (not too soft a start for short notes) */
    }else{
        const int kind=lf_kind(mo.v);
        if(!k||!mo_has(k))return;
        mo.v[MV_FAR]=(uint8_t)(k==1?64:64+lf_kinds[kind].top*2/3);
        if(k==2)mo.v[MV_SPEED]=1;
        if(k==3){mo.v[MV_SPEED]=3;mo.v[MV_FORM]=lf_forms[0];}
    }
    mo.draft=1;
    mo_send(mo.v);
}
static void mo_settle(int k)
{
    if(!k&&!mo_lfo())mo.soft=58;                           /* (a soft start is worth keeping, and at last a longer end) */
    const int kind=lf_kind(mo.v),form=k==3?1:mo.v[MV_FORM],own=mo_lfo()&&kind!=lf_kind(mo.was);
    if(own){
        lf_begin(kind);
        mo.v[MV_FORM]=(uint8_t)form;
    }else{
        memcpy(mo.v,mo.was,sizeof mo.v);
        if(!mo_lfo()&&mo.soft)mo.v[0]=mo.soft;
        if(!mo_lfo()&&k==3&&mo.v[3]<84)mo.v[3]=84;
    }
    mo.draft=1;
    mo_send(mo.v);
}
