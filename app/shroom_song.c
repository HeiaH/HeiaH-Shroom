// SPDX-License-Identifier: MPL-2.0
/* The draft is just a part number and a transient note mask. Even during
 * playback neither the scene nor the MIDI-visible scene mute bits change. */
static int sb_row(void)
{
    return lst.open && lst.sel<lst.n && lst.row[lst.sel].kind==LK_PICK &&
           lst.row[lst.sel].id==A_SONG_BUILD && !ui.ask && !home_show();
}

/* The same priority as hm_advance on a scene launch. STOP is nonzero
 * but silent. KEEP cannot guarantee any notes after a cold start. */
static int sb_harmony(int n)
{
    int link=proj.band.link[n], count=proj.harmony.count;
    return proj.local[n].degrees || (count && (link==HL_CHAIN ||
           (link>=HL_FIRST && link<=count)));
}

/* Three sets of playable tracks in bits 0..7, 8..15, 16..23: full kit,
 * without kick, without kick and snare. Like GROOVE these are kit keys
 * 1 and 2, not a guess based on a sample's filename. Scan outside audio. */
static unsigned sb_sources(void)
{
    unsigned notes=0;
    int n=cur_scene(), hm=sb_harmony(n);
    for (int t=0;t<NTRK;t++) {
        if (pat_none(t) || (pats.scene[n].mute>>t&1) || eng_amix[t]==AMIX_MUTE) continue;
        tpat_t *p=&pats.pat[t][pats.scene[n].pat[t]%NPATT];
        int k=kit_slot(t);
        unsigned hits=0;
        for (int i=0;i<tp_len(p);i++) {
            const step_t *s=ui_step(p,i);
            if (k>=0) hits|=kit_mask(s);
            else if (!step_empty(s)) {hits=4;break;}
        }
        if (k>=0) hits&=~pats.scene[n].kmute[k];
        else if (hm && (proj.hm_out==t+1 || proj.band.bass==t+1) &&
                 !is_drum(t) && !is_midi(t) && proj.trk[t].par[TP_ENGINE]!=EG_SLICE)
            hits=4;
        if (hits) notes|=1u<<t;
        if (hits&~1u) notes|=1u<<(8+t);
        if (hits&~3u) notes|=1u<<(16+t);
    }
    return notes;
}
/* Bit i plays in part i. The upper byte of the result holds kit mutes,
 * the lower byte holds track mutes. Never silence the last active part. */
static unsigned sb_mask(int part,unsigned notes)
{
    static const uint8_t parts[NTRK]={
        [ROLE_BASS]=20, [ROLE_CHORD]=31, [ROLE_PAD]=31, [ROLE_LEAD]=30,
        [ROLE_KEYS]=31, [ROLE_PLUCK]=22, [ROLE_FX]=31, [ROLE_KIT]=23
    };
    unsigned mute=0;
    int hm=sb_harmony(cur_scene());
    for (int t=0;t<NTRK;t++) {
        int role=role_at(t);
        if (hm && role!=ROLE_KIT) {
            if (proj.band.bass==t+1) role=ROLE_BASS;
            if (proj.hm_out==t+1) role=ROLE_CHORD;
        }
        if (!(parts[role]>>part&1)) mute|=1u<<t;
    }
    unsigned trim=part==0 ? 2 : part==1 ? 1 : 0;
    if (!((notes>>(8*trim)) & ~mute & 255)) return 0;
    return mute | (((1u<<trim)-1)<<8);
}
static void sb_preview(void)
{
    if (!pats.song.len && !recording() && seq.cue>=NSCENE) {
        sb.source=(uint8_t)(cur_scene()+1);
        unsigned mask=sb_mask(sb.part,sb_sources());
        seq.sb_mute=(uint8_t)mask;
        seq.sb_kit=(uint8_t)(mask>>8);
    }
}
static void sb_tick(void)
{
    if (sb.source && (!sb_row() || recording() || pats.song.len ||
                      seq.cue<NSCENE || sb.source!=cur_scene()+1)) {
        seq.sb_mute=seq.sb_kit=0;
        sb.source=0;
    }
}

static int sb_free(int n)
{
    return !pats.scene[n].used && !pats.scene_mod[n] &&
           !proj.local[n].degrees && !proj.band.link[n];
}
static int sb_stopped(void)
{
    if (!playing() && !recording() && seq.cue>=NSCENE) return 1;
    say_no("STOP FIRST","PLAY off / REC off");
    return 0;
}
/* Swap only our five destinations. Stage the generated song in the existing
 * single undo union, which is already large enough for a full arrangement. */
static void sb_swap(void)
{
    uint32_t f=plat_lock();
    seq.song_on=seq.song_pos=seq.song_rep=seq.cl_on=0;
    ui.name_slot=0;
    swap_bytes(&pats.song,&undo.u.sb.song,sizeof(song_t));
    for (int i=0;i<SB_COUNT;i++) {
        int n=undo.u.sb.id[i];
        swap_bytes(&pats.scene[n],&undo.u.sb.scene[i],sizeof(scene_t));
        swap_bytes(&proj.local[n],&undo.u.sb.local[i],sizeof(hm_block_t));
        swap_bytes(&pats.scene_mod[n],&undo.u.sb.mod[i],1);
        swap_bytes(&proj.band.link[n],&undo.u.sb.link[i],1);
        seq.hm.band.link[n]=proj.band.link[n];
    }
    plat_unlock(f);
    if (!pats.song.len) {
        proj.scene=undo.n;
        engine_scene(undo.n,SCENE_NOW);
    }
}
static void sb_build(void)
{
    if (pats.song.len) {say_no("SONG EXISTS","use empty song");return;}
    uint8_t ids[SB_COUNT];
    int src=cur_scene(), count=0;
    for (int n=0;n<NSCENE && count<SB_COUNT;n++)
        if (n!=src && sb_free(n)) ids[count++]=(uint8_t)n;
    if (count<SB_COUNT) {say_no("NEED 5 SCENES","no space");return;}
    unsigned notes=sb_sources();
    if (!notes) {say_no("NO NOTES","choose a loop");return;}
    undo_run(U_SONG_BUILD,0,src,0,0);
    song_t *song=&undo.u.sb.song;
    *song=(song_t){.len=SB_COUNT,.meter=pats.song.meter};
    for (int i=0;i<SB_COUNT;i++) {
        undo.u.sb.id[i]=ids[i];
        undo.u.sb.scene[i]=pats.scene[src];
        unsigned mask=sb_mask(i,notes);
        undo.u.sb.scene[i].mute|=(uint8_t)mask;
        for (int k=0;k<NKITM;k++) undo.u.sb.scene[i].kmute[k]|=(uint16_t)(mask>>8);
        undo.u.sb.local[i]=proj.local[src];
        undo.u.sb.link[i]=proj.band.link[src];
        undo.u.sb.mod[i]=pats.scene_mod[src];
        song->slot[i]=(song_slot_t){.scene=ids[i],.rep=4};
    }
    sb_swap();
    mark_dirty();
    ui.page=P_SONG;
    say("20 BARS","PLAY song");
}
