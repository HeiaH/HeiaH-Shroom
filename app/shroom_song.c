// SPDX-License-Identifier: MPL-2.0
/* The draft is just a part number and a transient note mask. Even during
 * playback neither the scene nor the MIDI-visible scene mute bits change. */
static int sb_row(void)
{
    return lst.open && lst.sel<lst.n && lst.row[lst.sel].kind==LK_PICK &&
           lst.row[lst.sel].id==A_SONG_BUILD && !ui.ask && !home_show();
}

/* One bit per part, from Intro to Climax. Keep the two Harmony outputs in
 * their musical roles even if their track's browser category is different. */
static unsigned sb_sources(void)
{
    unsigned notes=0;
    for (int t=0;t<NTRK;t++) {
        if (pat_none(t) || (seq.mute>>t&1) || eng_amix[t]==AMIX_MUTE) continue;
        tpat_t *p=tpat(t);
        for (int i=0;i<tp_len(p);i++)
            if (!step_empty(ui_step(p,i))) {notes|=1u<<t;break;}
        if (proj.local[cur_scene()].degrees && (proj.hm_out==t+1 || proj.band.bass==t+1))
            notes|=1u<<t;
    }
    return notes;
}
static uint8_t sb_mask(int part,unsigned notes)
{
    /* Bass, chords, pad, lead, keys, pluck, FX, kit. */
    static const uint8_t parts[NTRK]={22,31,31,28,31,22,16,22};
    unsigned mute=0;
    for (int t=0;t<NTRK;t++) {
        int role=proj.band.bass==t+1 ? ROLE_BASS : proj.hm_out==t+1 ? ROLE_CHORD : role_at(t);
        if (!(parts[role]>>part&1)) mute|=1u<<t;
    }
    /* A sparse sketch should never lose its last playable track. */
    return notes&~mute ? (uint8_t)mute : 0;
}
static void sb_preview(void)
{
    if (!pats.song.len && !recording() && seq.cue>=NSCENE) {
        sb.source=(uint8_t)(cur_scene()+1);
        seq.sb_mute=sb_mask(sb.part,sb_sources());
    }
}
static void sb_tick(void)
{
    if (sb.source && (!sb_row() || recording() || pats.song.len ||
                      seq.cue<NSCENE || sb.source!=cur_scene()+1)) {
        seq.sb_mute=0;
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
    if (!sb_stopped()) return;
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
        undo.u.sb.scene[i].mute|=sb_mask(i,notes);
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
