// SPDX-License-Identifier: MPL-2.0
/* Song: the loop makes a song by itself. A quiet part, in which some of it is silent, and the whole loop take turns, over
 * and over. K1 what the quiet part is, K2 how long it lasts, K3 how long the whole loop does, K4 what leads back into it.
 * The loop stays the one loop there is: whatever is changed in it is changed in both parts. Tried like FX and ARP: the
 * sequencer plays every turn (app/seq/bk_song.c), the project stays as it is until SEL. */
enum { SQ_OFF, SQ_KICK, SQ_DRUMS, SQ_CHORDS, SQ_TUNE, SQ_BEAT, SQ_N };   /* no song; without the kick, the drums; only ... */
enum { SV_KIND, SV_SOFT, SV_FULL, SV_LEAD, SV_N };
enum { SO_LENGTHS = 5, SO_LEADS = 4 };                     /* 1, 2, 4, 8, 16 bars; nothing, a roll, a riser, both */
static struct { uint8_t v[SV_N],was[SV_N],learnt,mute,kit; uint32_t seen; } so;   /* as it is tried, as the project has it */
static uint8_t so_old[2];                                  /* undo's */

static int tu_teaching(void);
static int so_bars(int k) {return 1<<so.v[k];}
/* in the project: two bytes of its first weave pattern, which MYCEL has no other use for (all 0: no song) */
static uint8_t *so_store(void) {return pats.weave[0].rsv;}
static void so_read(uint8_t *v)
{
    const uint8_t *p=so_store();
    v[SV_KIND]=(uint8_t)((p[0]&15u)%SQ_N);v[SV_LEAD]=p[0]>>4&3u;
    v[SV_SOFT]=(uint8_t)((p[1]&15u)%SO_LENGTHS);v[SV_FULL]=(uint8_t)((p[1]>>4)%SO_LENGTHS);
}
static int so_has(int kind,int t)                          /* that track is heard in it */
{
    int role=role_at(t);
    if(proj.local[cur_scene()].degrees){
        if(proj.hm_out==t+1)role=ROLE_CHORD;
        if(proj.band.bass==t+1)role=ROLE_BASS;
    }
    if(is_drum(t))role=ROLE_KIT;
    switch(kind){
    case SQ_DRUMS:return role!=ROLE_KIT;
    case SQ_BEAT:return role==ROLE_KIT;
    case SQ_CHORDS:return role==ROLE_CHORD||role==ROLE_PAD||role==ROLE_KEYS;
    case SQ_TUNE:return role==ROLE_LEAD||role==ROLE_PLUCK||role==ROLE_FX;
    default:return 1;
    }
}
/* what is silent in it; 0: this loop has no such part (nothing would be left, or nothing would be gone) */
static int so_parts(int kind,unsigned *mute,unsigned *kit)
{
    const unsigned notes=sb_sources(),all=notes&255u&~seq.mute;
    unsigned m=0;
    for(int t=0;t<NTRK;t++)if(!so_has(kind,t))m|=1u<<t;
    *mute=m;*kit=kind==SQ_KICK;
    if(kind==SQ_KICK){
        unsigned kicks=0;
        for(int t=0;t<NTRK;t++)if(all>>t&1u&&is_drum(t))
            for(int i=0,n=tp_len(tpat(t));i<n;i++)kicks|=kit_has(ui_step(tpat(t),i),1);
        return kicks&&(notes>>8&all);
    }
    return kind&&all&~m&&all&m;
}
static unsigned so_can(void)                               /* the parts this loop has, a bit each (0: always) */
{
    static uint32_t at;static uint8_t can;
    if(!at||plat_ms()-at>300u){
        unsigned m,k;
        at=plat_ms()|1u;can=1;
        for(int i=1;i<SQ_N;i++)can|=(uint8_t)(!!so_parts(i,&m,&k)<<i);
    }
    return can;
}
static void so_send(int jump)                              /* to the sequencer, and where it goes from now */
{
    unsigned mute=0,kit=0;
    const int on=so.v[SV_KIND]&&so_parts(so.v[SV_KIND],&mute,&kit);
    const uint32_t f=plat_lock();
    seq.sg_mute=(uint8_t)mute;seq.sg_kit=(uint8_t)kit;
    seq.sg_soft=(uint8_t)(on?so_bars(SV_SOFT):0);seq.sg_full=(uint8_t)so_bars(SV_FULL);
    seq.sg_lead=so.v[SV_LEAD];
    if(playing()&&jump)seq.sg_jump=(uint8_t)jump;
    plat_unlock(f);
    so.mute=(uint8_t)mute;so.kit=(uint8_t)kit;
    so.seen=plat_ms();
}
static int so_pending(void) {return bk.module==4&&memcmp(so.v,so.was,sizeof so.v)!=0;}
static void so_begin(void) {so_read(so.was);memcpy(so.v,so.was,sizeof so.v);so_send(0);}   /* what the project has */
static int so_open(void)
{
    if(seq_writing()){say_no("STOP REC",0);return 0;}
    so_begin();
    return 1;
}
static void so_close(void) {if(so_pending())so_begin();}    /* what isn't taken is gone */
/* The whole loop stays while one works on something the quiet part leaves out, while recording, and in Live */
static void so_tick(void)
{
    const int t=bk.module==2?proj.hm_out-1:sel_trk();
    const int work=bk.module&&bk.module!=4 ? bk.module!=5 : bk.module!=4&&(bk.page==BK_GRID||bk.page==BK_SOUND);
    seq.sg_hold=(uint8_t)(recording()||bk.module==5||(work&&(so.kit||(t>=0&&so.mute>>t&1u))));
    if(plat_ms()-so.seen>400u){if(bk.module==4)so_send(0);else so_begin();}                  /* (a track more, a track silent: other parts of it) */
}
static int so_top(int k) {return k==SV_KIND?SQ_N-1:k==SV_LEAD?SO_LEADS-1:SO_LENGTHS-1-tu_teaching();}
static void so_change(int k,int delta,int reset)
{
    static const uint8_t first[SV_N]={SQ_OFF,2,3,1},jump[SV_N]={SG_QUIET,SG_QUIET,SG_FULL,SG_LEAD};
    const int d=delta>0?1:-1;
    unsigned m,kit;
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(k==SV_KIND){
        int at=reset?SQ_OFF:so.v[0]+d;
        while(at>0&&at<SQ_N&&!so_parts(at,&m,&kit))at+=d;
        so.learnt=1;
        if(at<0||at>=SQ_N){
            if(!so.v[0])say_no("PLAY FIRST","so there is a loop");
            return;
        }
        if(!so.v[0]&&at)for(int i=1;i<SV_N;i++)so.v[i]=first[i];
        so.v[0]=(uint8_t)at;
        if(at==so.was[0])memcpy(so.v,so.was,sizeof so.v);
    }else if(!so.v[0]){say_no("TURN SONG",0);return;}
    else so.v[k]=(uint8_t)(reset?first[k]:clampi(so.v[k]+d,0,so_top(k)));
    so_send(jump[k]);                                      /* (there at once, where it is heard) */
}
static void so_swap(void) {swap_bytes(so_store(),so_old,sizeof so_old);}
static void so_take(void)
{
    if(seq_writing()){say_no("STOP REC",0);return;}
    undo_run(U_PARTS,0,0,0,0);
    memcpy(so_old,so_store(),sizeof so_old);
    so_store()[0]=(uint8_t)(so.v[SV_KIND]|so.v[SV_LEAD]<<4);
    so_store()[1]=(uint8_t)(so.v[SV_SOFT]|so.v[SV_FULL]<<4);
    memcpy(so.was,so.v,sizeof so.was);
    mark_dirty();
    if(so.v[0])so_send(SG_LEAD);                           /* (and now hear it go over) */
    say("TAKEN","HOME+REC UNDO");
}
/* ---- in a lesson (baukasten_tutor.c): knob k starts at its short end, and what it goes back to */
static void so_low(int k)
{
    if(!so.v[0]||k<1||k>3)return;
    so.v[k]=0;
    so_send(k==SV_FULL?SG_FULL:SG_QUIET);
}
static void so_settle(int k) {if(k)so_change(k,0,1);}
