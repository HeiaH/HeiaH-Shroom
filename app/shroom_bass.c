// SPDX-License-Identifier: MPL-2.0
/* The project is A. Only the audio bank hears B until SEL. Keep the
 * keyboard out of step entry, recorder, throws and shortcut handling. */
static void bass_open(int t)
{
    if (ui.keys || ui.held || latch_track || ui.rec_armed || ui.lockpg) {
        say_no("BASS","release keys");
        return;
    }
    memset(&bass,0,sizeof bass);
    bass.on=1;
    bass.trk=(uint8_t)t;
    for (int j=0;j<bass_count();j++) {
        const preset_t *p=&PRESETS[BASS_INDEX[j]];
        if (proj.trk[t].par[TP_ENGINE]==p->engine && name_is(proj.trk[t].name,p->name)) {
            bass.pos=(uint8_t)j;
            bass.matched=1;
            break;
        }
    }
    home.buttons |= ui.btn;
    ui.btn=0;
    ui.msg_until=0;
    ui_redraw();
    sp_msg("BASS",TRACK_NAME[t],ANN_NOW);
}
static void bass_feel(uint8_t *p)
{
    if (!bass.shape) return;
    if (p[TP_ENGINE]==EG_ACID) p[TP_E3]=bass.shape==1 ? 4 : 42;
    else {
        p[TP_VMODE]=bass.shape==1 ? VM_RETRIG : VM_LEGATO;
        p[TP_PORTA]=bass.shape==1 ? 0 : 25;
    }
}
static void bass_listen(void)
{
    int t=bass.trk;
    engine_sound_new(t);
    if (bass.preview) {
        uint8_t par[NTP];
        memcpy(par,proj.trk[t].par,NTP);
        preset_sound(par,bass_pick());
        bass_feel(par);
        engine_set_bank(t,par);
    } else engine_set_all(t);
    sp_msg("BASS",bass.preview ? bass_pick()->name : "Original",ANN_NOW);
}
static void bass_close(int accept)
{
    int t=bass.trk;
    if (accept) {
        int i=BASS_INDEX[bass.pos];
        preset_apply(t,i);
        ui.preset_i=ui.pick_preset=(uint16_t)i;
        if (bass.shape) {
            bass_feel(proj.trk[t].par);
            engine_set_all(t);
            sound_edits |= 1u<<t;
        }
        /* Engine-specific subpages and their lists may no longer exist. */
        lst.open=lst.bt=0;
        if (sel_trk()==t && ui.page!=P_MOD && grp_index(ui.page)<0) ui.page=P_ENGINE;
        ui.touched=-1;
    } else if (bass.preview) {
        bass.preview=0;
        bass_listen();
    }
    bass.on=0;
    ui_redraw();
    say(accept ? "BASS SET" : "BACK",accept ? bass_pick()->name : "Original");
}
static void bass_input(uint32_t buttons, uint32_t keys)
{
    uint32_t down=buttons & ~home.buttons;
    home.buttons=buttons;
    home.keys &= keys;
    keys &= ~home.keys;
    uint32_t changed=bass.keys^keys;
    bass.keys=keys;
    for (int k=0;k<NKEYS;k++)
        if (changed>>k&1u) engine_key(bass.trk,key_note(k),keys>>k&1u,127);
    int e[NE], moved=0;
    for (int i=0;i<NE;i++) moved |= (e[i]=plat_enc(i));
    if (down || moved || changed) ui.act_t=sp_in_t=plat_ms();
    if (down==(1u<<B_PLAY)) play_press();
    if (keys) return; /* never change a voice under a held key */
    if (down & HOME_BIT) { bass_close(0); return; }
    if (down==(1u<<B_SEL) && bass.preview) {
        if (!bass.confirm && (sound_edits>>bass.trk&1u)) { bass.confirm=1; return; }
        bass_close(1);
        return;
    }
    if (!moved) return;
    int d=e[EN_K2] ? e[EN_K2] : e[EN_SELECT] ? e[EN_SELECT] : e[EN_PRESET];
    if (e[EN_K1]) {
        int g=(bass_group()+e[EN_K1]%BASS_GROUPS+BASS_GROUPS)%BASS_GROUPS;
        bass.pos=BASS_GROUP[g].first;
    } else if (d) {
        int n=bass_count();
        if (!bass.matched && d>0) --d;
        bass.pos=(uint8_t)((bass.pos+d%n+n)%n);
    } else if (e[EN_K3]) bass.shape=(uint8_t)((bass.shape+e[EN_K3]%3+3)%3);
    else if (!e[EN_K4]) return;
    bass.matched=1;
    bass.confirm=0;
    int preview=e[EN_K1] || e[EN_K2] || e[EN_SELECT] || e[EN_PRESET] || e[EN_K3] || e[EN_K4]>0;
    if (!preview && !bass.preview) return;
    bass.preview=(uint8_t)preview;
    bass_listen();
}
