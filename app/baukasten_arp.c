// SPDX-License-Identifier: MPL-2.0
/* ARP: what becomes of a key held down. K1 the shape its notes run in (up, down, there and back, by the dice, or
 * strummed), K2 how fast, K3 how high it climbs, K4 how long each note is. One key is enough: it brings its chord, the
 * one that fits the song (seq.h GR_AUTO). The track's own player (TP_PLAYER..TP_AP4 and its grip) holds it all.
 * Turning is trying, as in FX: the engine hears it, the project stays as it is until SEL. */
enum { AR_NONE, AR_UP, AR_DOWN, AR_HILL, AR_DICE, AR_STRUM, AR_OWN, AR_N=AR_OWN };
enum { AV_TYPE, AV_SPEED, AV_PAT, AV_RANGE, AV_HOLD, AV_GATE, AV_STYLE, AV_GLIDE, AV_WIDE, AV_GRIP, AV_N };
_Static_assert(TP_AP4==TP_PLAYER+AV_WIDE,"a player's nine values in a row");
static const uint8_t ar_speeds[]={1,4,6,7,8,9};            /* 1/4, 1/8, 1/8 T, 1/16, 1/16 T, 1/32 */
static const uint8_t ar_bar[]={4,8,12,16,24,32};           /* so many a bar */
static const uint8_t ar_pats[]={0,0,1,2,5};
#define AR_SPEEDS ((int)sizeof ar_speeds)
static struct {
    uint8_t v[AV_N],was[AV_N];                             /* the player as it is tried, as the project has it */
    uint8_t trk,draft,muted,learnt;
} ar;

static int ar_kind(const uint8_t *v)
{
    if(v[AV_TYPE]==PL_OFF)return v[AV_GRIP]?AR_OWN:AR_NONE;
    if(v[AV_TYPE]==PL_STRUM)return AR_STRUM;
    if(v[AV_TYPE]==PL_ARP)for(int i=AR_UP;i<AR_STRUM;i++)if(ar_pats[i]==v[AV_PAT])return i;
    return AR_OWN;
}
static int ar_pending(void) {return bk.module==8&&memcmp(ar.v,ar.was,sizeof ar.v)!=0;}
static void ar_grip(int t,int mode)
{
    uint32_t flags=plat_lock();
    seq.player[t].grip_mode=(uint8_t)mode;
    plat_unlock(flags);
}
static void ar_send(const uint8_t *v)                      /* to the engine alone */
{
    ar_grip(ar.trk,v[AV_GRIP]);
    for(int j=0;j<AV_GRIP;j++)if(proj_par[ar.trk][TP_PLAYER+j]!=v[j])engine_set(ar.trk,TP_PLAYER+j,v[j]);
}
static int ar_speed(void)                                  /* its place in the list */
{
    int i=0;
    while(i<AR_SPEEDS-1&&ar_speeds[i]<ar.v[AV_SPEED])i++;
    return i;
}
static void ar_begin(int kind)
{
    static const uint8_t plain[AV_N]={PL_OFF,ARP_1_16,0,1,0,64,0,0,0,GR_OFF};
    const int arp=kind>=AR_UP&&kind<=AR_DICE;
    if(!arp||ar.v[AV_TYPE]!=PL_ARP)memcpy(ar.v,plain,sizeof ar.v);   /* (from shape to shape the rest stays) */
    if(!kind)return;
    ar.v[AV_GRIP]=GR_AUTO;
    ar.v[AV_TYPE]=arp?PL_ARP:PL_STRUM;
    if(arp)ar.v[AV_PAT]=ar_pats[kind];
    else ar.v[AV_SPEED]=30;
}
static int ar_has(int k)                                   /* the shape has something on this knob */
{
    const int kind=ar_kind(ar.v);
    return !k||(kind&&kind!=AR_OWN&&!(k==3&&kind==AR_STRUM));
}
static int ar_span(int k)
{
    return k==3?127:k==1&&ar_kind(ar.v)==AR_STRUM?63:1;
}
static void ar_hear(void)
{
    if((seq.mute>>ar.trk&1u)&&ar.draft){set_mute(ar.trk,0);ar.muted=1;}   /* (HOME puts it back) */
    ar_send(ar.v);
    au_start(ar.trk,2);
}
static int ar_open(void)
{
    if(seq_writing()){say_no("STOP REC",0);return 0;}
    if(is_drum(sel_trk()))for(int i=4;i<4+NTRK;i++)        /* a drum has no notes: to the melody */
        if(!is_drum(i%NTRK)){proj.trk_sel=ui.last_inst=(uint8_t)(i%NTRK);seq.rec_target=proj.trk_sel;break;}
    const int t=sel_trk();
    if(is_drum(t)||ui_engine(t)==EG_SLICE){say_no("NO NOTES HERE",0);return 0;}
    ar.trk=(uint8_t)t;
    memcpy(ar.was,proj.trk[t].par+TP_PLAYER,AV_GRIP);
    ar.was[AV_GRIP]=proj.grips[t].mode;
    memcpy(ar.v,ar.was,sizeof ar.v);
    ar.draft=ar.muted=0;
    return 1;
}
static void ar_close(void)                                 /* what isn't taken is gone */
{
    au_stop();
    memcpy(ar.v,ar.was,sizeof ar.v);
    ar_send(ar.v);
    if(ar.muted)set_mute(ar.trk,1);
    ar.draft=ar.muted=0;
}
static void ar_change(int k,int delta,int reset)
{
    const int kind=ar_kind(ar.v),own=ar_kind(ar.was),d=delta>0?1:-1;
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(!k){                                                /* (the track's own stands before the first) */
        const int at=reset?AR_NONE:(kind==AR_OWN?-1:kind)+d;
        ar.learnt=1;
        if(at<(own==AR_OWN?-1:0)||at>=AR_N)return;
        if(at<0||at==own)memcpy(ar.v,ar.was,sizeof ar.v);
        else ar_begin(at);
    }else if(!kind){say_no("TURN SHAPE",0);return;}
    else if(!ar_has(k))return;
    else if(kind==AR_STRUM){                               /* faster: closer together; which way */
        if(k==1)ar.v[AV_SPEED]=(uint8_t)(reset?30:clampi(ar.v[AV_SPEED]-delta,0,63));
        else ar.v[AV_PAT]=(uint8_t)(reset?0:clampi(ar.v[AV_PAT]+d,0,3));
    }else if(k==1)ar.v[AV_SPEED]=reset?ARP_1_16:ar_speeds[clampi(ar_speed()+d,0,AR_SPEEDS-1)];
    else if(k==2)ar.v[AV_RANGE]=(uint8_t)(reset?1:clampi(ar.v[AV_RANGE]+d,1,4));
    else ar.v[AV_GATE]=(uint8_t)(reset?64:clampi(ar.v[AV_GATE]+delta,8,127));
    ar.draft=1;
    ar_hear();
}
static void ar_take(void)
{
    if(seq_writing()){say_no("STOP REC",0);return;}
    const int t=ar.trk;
    undo.valid=0;                                          /* (a step of its own, not the last sound's) */
    undo_sound(t);
    memcpy(proj.trk[t].par+TP_PLAYER,ar.v,AV_GRIP);
    proj.grips[t].mode=ar.v[AV_GRIP];
    if(ar.v[AV_TYPE]==PL_ARP&&ar.v[AV_GRIP]==GR_AUTO)proj.trk[t].rsv[3]|=ARP_CHORDS;   /* (classic SHROOM's KEYS: chords) */
    else proj.trk[t].rsv[3]&=(uint8_t)~ARP_CHORDS;
    sound_edits|=1u<<t;
    memcpy(ar.was,ar.v,sizeof ar.was);
    ar.draft=ar.muted=0;
    mark_dirty();
    say("TAKEN","HOME+REC UNDO");
}
