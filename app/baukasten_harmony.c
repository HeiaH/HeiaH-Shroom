// SPDX-License-Identifier: MPL-2.0
/* The draft and held keys are volatile. SEL and the bass box commit together with routing.
 * Dedicated preview tags, distinct from pattern, manual and Band notes. */
static const uint32_t bh_phrases[]={0x4651,0x6152,0x5261,0x5654,0x52465141};
static const char *const bh_names[]={"Pop","Soul","Turn","Rise","Loop","Own"};
static const char *const bh_colors[]={"Triad","Triad","7th","9th","Sus4","9/13"};
static struct {
    hm_block_t edit;
    uint8_t scene, degree, held, slot, bass, phrase, draft, root;
    uint8_t keys, run;                              /* which keys fit (BK_KEYS); the scale's next note heard, + 1 */
    uint8_t voice;                                  /* where the chords lie (harmony.h HP_LOW): OCT- OCT+, SEL's second box */
    uint32_t heard, until;
} bh;
static int bh_trk(void)                                    /* the track that plays the chords: T3, or, once there are some, the one Band picked */
{
    int used=proj.harmony.count;
    for(int i=0;i<NSCENE&&!used;i++)used=proj.local[i].degrees!=0;
    return used&&proj.hm_out?proj.hm_out-1:2;
}
static int bh_pending(void)
{
    return bh.draft || proj.hm_out!=bh_trk()+1 || proj.band.bass!=bh.bass || proj.band.voice!=bh.voice || (proj.rsv[3]&BK_KEYS)!=bh.keys ||
           memcmp(&proj.local[bh.scene],&bh.edit,sizeof bh.edit);
}
static unsigned bh_at(int i) {return bh.edit.degrees>>(4*i)&15;}
static uint8_t bh_chord(int d)
{
    hm_block_t b=bh.edit;
    b.degrees=d;
    return hm_chord(b,0);
}
static void bh_off(void)
{
    for(uint32_t p=bh.heard;p;p>>=8)seq_preview(&seq,bh_trk(),p&255,0);
    if(bh.root)seq_preview(&seq,1,bh.root,0);
    bh.root=bh.heard=0;
    bh.run=0;
}
/* The scale itself, from home to home: five steps, seven, or all twelve */
static int bk_scale_has(int note);
static void bh_run(int from)
{
    bh_off();
    int k=from;
    while(k<=12 && !bk_scale_has(60+bh.edit.root%12+k))k++;
    if(k>12)return;
    bh.heard=(uint32_t)(60+bh.edit.root%12+k);
    if(!(seq.mute>>bh_trk()&1))seq_preview(&seq,bh_trk(),(int)bh.heard,1);
    bh.run=(uint8_t)(k+1);
    bh.until=plat_ms()+110;
}
/* What was heard for a while ends, or the scale goes on */
static void bh_tick(void)
{
    if(bh.held || !bh.heard || (int32_t)(plat_ms()-bh.until)<0)return;
    if(bh.run)bh_run(bh.run);
    else bh_off();
}
static void bh_hear(void)
{
    bh_off();
    unsigned slot=bh.slot;
    if(playing() && seq.hm.active==HM_MOVE && seq.hm.pos<8 && bh_at(seq.hm.pos))slot=seq.hm.pos;
    int d=bh.held ? bh.degree : bh_at(slot);
    if(!d)return;
    uint8_t c=bh_chord(d);
    uint32_t notes=hm_placed(c,bh.edit,bh.voice);
    /* Do not stack an identical monitor chord over the running Band. */
    int same=!bh.held && playing() && seq.hm.sounding && seq.hm.track==bh_trk() && seq.hm.chord==c;
    bh.heard=same ? 0 : d==8 ? hm_upper(notes) : notes;
    if(!(seq.mute>>bh_trk()&1))
        for(uint32_t p=bh.heard;p;p>>=8)seq_preview(&seq,bh_trk(),p&255,1);
    if(bh.bass && !(playing() && seq_bk_line(&seq)) && !(seq.mute&2) && !(same && seq.hm.bass_note)){
        bh.root=36+(c&15);
        seq_preview(&seq,1,bh.root,1);
    }
    bh.until=plat_ms()+1350;
}
static void bh_publish(int trial)
{
    hm_state_t *h=&seq.hm;
    uint32_t f=plat_lock();
    h->trial=bh.edit;
    h->try_scene=trial ? bh.scene+1 : 0;
    h->try_steps=0;
    h->out=trial ? bh_trk()+1 : proj.hm_out;
    h->band.bass=trial ? bh.bass : proj.band.bass;
    h->band.voice=trial ? bh.voice : proj.band.voice;
    if(playing() && cur_scene()==bh.scene){
        if(!trial && !proj.local[bh.scene].degrees && proj.band.link[bh.scene]==HL_KEEP && h->from_scene)
            h->request=HM_OFF;
        else if(!trial && proj.local[bh.scene].degrees)h->request=HM_PATCH;
        else h->request=HM_TRY;
    }
    plat_unlock(f);
}
static void bh_close(void)
{
    bh_off();
    if(seq.hm.try_scene)bh_publish(0);
    else{seq.hm.band.bass=proj.band.bass;seq.hm.band.voice=proj.band.voice;}
    bh.held=bh.draft=0;
}
static int bh_open(void)
{
    if(!harmony_voice(bh_trk())){say_no("T3 NEEDS SYNTH",0);return 0;}
    memset(&bh,0,sizeof bh);
    bh.scene=cur_scene();
    bh.edit=scene_harmony(bh.scene);
    bh.keys=proj.rsv[3]&BK_KEYS;
    bh.voice=proj.band.voice;
    if(!bh.edit.degrees)bh.edit.degrees=bh_phrases[0];
    while(bh.slot<7 && !bh_at(bh.slot))bh.slot++;
    while(bh.phrase<5 && bh.edit.degrees!=bh_phrases[bh.phrase])bh.phrase++;
    bh.bass=proj.band.bass==2 && harmony_voice(1) ? 2 : 0;
    if(bh_pending())bh_publish(1);
    bh_hear();
    return 1;
}
static void set_tp(int trk,int p,int v);
static void bh_accept(void);
static void bh_change(int k,int delta,int reset)
{
    hm_block_t *b=&bh.edit;
    int minor=hm_moves[b->move].minor;
    if(k==0){
        int key=reset ? 0 : clampi(b->root+12*minor+delta,0,23);
        b->root=key%12;b->move=key<12?0:2;
    }else if(k==1){
        bh.phrase=reset?0:bh.phrase==5?(delta>0?0:4):(bh.phrase+5+(delta>0?1:-1))%5;
        b->degrees=bh_phrases[bh.phrase];
        b->time=2;
        bh.slot=0;
    }else if(k==2){
        b->color=reset ? 1 : clampi((b->color?b->color:1)+delta,1,HM_COLORS-1);
    }else{                                          /* the keys that fit: five, the whole key, every one */
        static const uint8_t keys[]={BK_KEYS_FIVE,BK_KEYS_SCALE,0};
        int at=reset?0:clampi((bh.keys==BK_KEYS_FIVE?0:bh.keys?1:2)+(delta>0?1:-1),0,2);
        if(keys[at]==bh.keys)return;
        bh.keys=keys[at];
    }
    bh.draft=1;
    bh_publish(1);
    if(k==3)bh_run(0);
    else bh_hear();
}
/* The next inversion lower, higher: heard at once (seq/harmony.c hm_follow), no chord waits for its bar */
static void bh_place(int d)
{
    const int at=clampi(hm_place(bh.voice)+d,-HP_LOW,HP_N-1-HP_LOW);
    if(at==hm_place(bh.voice))return;
    bh.voice=hm_voice(at,hm_wide(bh.voice));
    bh.draft=1;
    seq.hm.band.voice=bh.voice;
    bh_hear();
}
static void bh_accept(void);
static int ta_asked(void);
static void bh_spread(void)                                 /* (SEL's second box: close together, wide apart) */
{
    if(recording()||cur_scene()!=bh.scene){say_no("CHECK SCENE / REC",0);return;}
    bh.voice=hm_voice(hm_place(bh.voice),!hm_wide(bh.voice));
    bh.draft=1;
    seq.hm.band.voice=bh.voice;
    bh_accept();
    if(!ui.ask||ta_asked())bh_hear();
}
/* T2 goes with the chords, or stays where it is: a line of its own moves along, an empty one plays their lowest notes */
static int bh_along(void) {return seq_bk_line(&seq) ? proj.trk[1].par[TP_BRAIN]!=0 : bh.bass==2;}
static void bh_bass(void)                                   /* (SEL's first box) */
{
    if(seq_bk_line(&seq)){
        if(recording()){say_no("STOP REC",0);return;}
        set_tp(1,TP_BRAIN,!bh_along());
        return;
    }
    if(!bh.bass&&!harmony_voice(1)){say_no("T2 NEEDS SYNTH",0);return;}
    if(recording()||cur_scene()!=bh.scene){say_no("CHECK SCENE / REC",0);return;}
    bh.bass=bh.bass?0:2;
    bh.draft=1; /* HOME can still cancel a routing question. */
    bh_accept();
    if(!ui.ask||ta_asked())bh_hear();
}
static void bh_key(int w,int on)
{
    if(w<0)return;
    if(!on){
        if(bh.held==w+1){bh.held=0;bh_off();}
        return;
    }
    if(w<8){
        bh.held=bh.degree=w+1;
        bh_hear();
    }else if(bh.held && bh.held<=8){
        unsigned shift=(w-8)*4;
        bh.edit.degrees=(bh.edit.degrees & ~(15u<<shift)) | (uint32_t)bh.degree<<shift;
        bh.slot=w-8;
        bh.draft=1;bh.phrase=5;
        bh_publish(1);
    }else if(!playing() && bh_at(w-8)){
        bh.slot=w-8;
        bh_hear();
    }else say("HOLD W1-8",0);
}
static void bh_snapshot(void)
{
    undo_run(U_BK,0,bh.scene,0,0);
    undo.u.a.local[0]=proj.local[bh.scene];
    bh_old_out=proj.hm_out;bh_old_bass=proj.band.bass;bh_old_keys=proj.rsv[3];bh_old_voice=proj.band.voice;
    memset(ta_grown,0,sizeof ta_grown);
}
static int ta_round(hm_block_t b);
static void ta_offer(int before);
static void bh_take(void)
{
    if(recording()||cur_scene()!=bh.scene){say_no("CHECK SCENE / REC",0);return;}
    const int before=ta_round(proj.local[bh.scene]);
    bh_snapshot();
    proj.hm_out=(uint8_t)(bh_trk()+1);proj.band.bass=bh.bass;proj.band.voice=bh.voice;
    proj.rsv[3]=(uint8_t)((proj.rsv[3]&~BK_KEYS)|bh.keys);
    build_write(bh.scene,bh.edit);
    bh_publish(0);
    mark_dirty();bh.draft=0;
    say("TAKEN","HOME+REC UNDO");
    ta_offer(before);
}
static int bh_other(void)
{
    if(proj.harmony.count)return 1;
    for(int i=0;i<NSCENE;i++)if(i!=bh.scene && proj.local[i].degrees)return 1;
    return 0;
}
static void bh_accept(void)
{
    /* HC02 is local. The output and bass of the existing Band are global.
     * Never silently redirect a different part or a preconfigured bass. */
    if(proj.hm_out!=bh_trk()+1 || proj.band.bass!=bh.bass){
        if(bh_other() || (proj.band.bass && proj.band.bass!=2)){
            ask(bh.bass?"ALL PARTS: T3 + T2?":"ALL PARTS: T3, BASS OFF?",bh_take);
            return;
        }
    }
    bh_take();
}

/* Remove only this scene's local phrase. A chain or another scene owns
 * the shared assignment too. Keep it intact whenever it is still used. */
static void bh_remove(void)
{
    if(recording() || cur_scene()!=bh.scene || !proj.local[bh.scene].degrees){
        say_no("CHECK SCENE / REC",0);
        return;
    }
    bh_close();
    bh_snapshot();
    if(!bh_other() && proj.band.bass==2 && proj.hm_out)proj.band.bass=0;
    build_write(bh.scene,(hm_block_t){0});
    bh_publish(0);
    mark_dirty();
    bk.module=bk.loan=0;
    say("REMOVED","HOME+REC UNDO");
}
