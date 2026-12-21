// SPDX-License-Identifier: MPL-2.0
/* 0 drum filter, 1 snare send, 2..9 weave gates, 10..49 retain the 0.4.3 mapping.
 * 50..113 add eight controls per track. Sources 29..52 are matrix-only keys. */
static int live_track(int d) { return d < 50 ? (d-10)/5 : (d-50)/8; }
static int live_control(int d) { return d < 50 ? d%5 : 5 + (d-50)%8; }
/* Short labels for the four knob fields. */
static const char live_dest[] = "Vol\0FX1\0FX2\0Cut\0Res\0Atk\0Dec\0Sus\0Rel\0Env\0LFO\0Mx1\0Mx2";
static int routing(void) { return (ui.keys >> 25) & 1u; }
static void live_mod(int dest, int offset)
{
    static const uint16_t param[] = {TP_LEVEL, TP_SEND1, TP_SEND2, TP_CUT, TP_RES,
        TP_A, TP_D, TP_S, TP_R, TP_FENV, TP_LAMT, TP_CMIX, TP_S2MIX};
    if (dest==LIVE_TENSION) {
        seq.hm.tension=(uint8_t)clampi(offset,0,100);
        return;
    }
    if (dest==LIVE_RESOLVE) return;
    if (!dest) {
        int v=clampi(proj.master[MS_DFILT] + offset, 0, 127);
        if (mst_pend) {
            mst_modv[MS_DFILT]=(uint8_t)v;
            mst_modm |= 1u << MS_DFILT;
        } else master_set(MST,MS_DFILT,v);
        return;
    }
    int t = dest == 1 ? 0 : live_track(dest);
    int p = dest == 1 ? TP_DRUM(1, DP_SEND2) : param[live_control(dest)];
    int v = proj.trk[t].par[p];
    if (p == TP_LEVEL) offset = offset * v / 100;
    v=clampi(v+offset,0,127);
    ppar[t][p]=(uint8_t)v;
    apply_param(t,p,v);
}
/* Audio owns the applied offsets. The project keeps the dry knob values.
 * Restore them at the sequencer boundary, before the next note, including
 * look-ahead. A stale UI frame must never reapply the previous build. */
#ifdef PLAT_HOST
static int live_landed;
#endif
static void live_audio(int reset)
{
    if (reset) {
        live.done=1;
        if (live.armed && seq.cue==live.target) seq.cue=0xff;
        live.armed=seq.hm.resolve=0;
        for (int i=0; i<24; ++i)
            if ((live.native>>i)&1u) seq.punch_keys &= ~(1u<<punch_of_key(i));
    }
    int refresh=live.refresh;
    live.refresh=0;
    live.dirty=live.applied=0;
    for (int i=0; i<LIVE_TENSION; ++i) {
        if (i>=2 && i<10) continue;
        int v=live.done ? 0 : live.sent[i];
        if (v!=live.prev[i] || (refresh && v)) live_mod(i,v);
        live.prev[i]=v;
        live.applied |= v!=0;
    }
    seq.wv_macro=live.done ? 0 : live.weave;
    live_mod(LIVE_TENSION,live.done ? 0 : live.sent[LIVE_TENSION]);
}
static void live_land(int scene)
{
    if (live.armed && scene==live.target) {
        live_audio(1);
#ifdef PLAT_HOST
        live_landed=ppar[1][TP_LEVEL]==proj.trk[1].par[TP_LEVEL] &&
                    epar[1][TP_LEVEL]==ppar[1][TP_LEVEL] && !seq.wv_macro && !seq.hm.tension;
#endif
    }
}
static void live_release(void)
{
    for (int i = 0; i < 24; ++i)
        if ((live.native >> i) & 1u)
            engine_punch(punch_of_key(i), 0, -1);
    live.keys = live.native = 0;
}
static void live_command(int k)
{
    uint32_t f=plat_lock();
    if (k == 26) {
        int superseded=0;
        if (!live.armed && playing() && !seq.req_stop && !live.done && !live.back &&
            live.target!=seq.scene && !(seq.song_on && pats.song.len)) {
            live.stop_id=seq.stop_id;
            if (seq.hm.request==HM_CHAIN || seq.hm.request==HM_MOVE) {
                seq.hm.request=0;
                superseded=1;
            }
            seq_cue_scene(&seq,live.target,SCENE_BAR-1);
            live.armed=1;
        }
        plat_unlock(f);
        if (superseded) ui_say("DROP","Harmony cue off");
        else if (!live.armed) ui_say("DROP", "play a different scene");
        return;
    }
    if (live.armed && seq.cue==live.target) seq.cue=0xff;
    live.armed=seq.hm.resolve=0;
    plat_unlock(f);
    if (k == 24) {
        live_release();
        live.back = 1;
        live.start = plat_ms();
        memcpy(live.from, live.level, 4);
    }
}
static void live_tick(void)
{
    int active = ui.page == P_THROWS;
    if (!active && !live.entered && !live.done) return;
    int32_t sum[LIVE_DESTS] = {0};
    int landed=live.done;
    int reset=landed || live.stop_id!=seq.stop_id || (!active && !playing());
    if (!active || reset) live_release();
    if (reset) {
        live.stop_id=seq.stop_id;
        live.back=live.armed=seq.hm.resolve=0;
        memset(live.level,0,4);
    }
    if (live.back) {
        int beat=150000*meter_beat(meter_of(pats.song.meter));
        int left=beat-(int)(plat_ms()-live.start)*(int)(seq_tempo(&seq)*10);
        if (!playing() || left<=0) left=live.back=0;
        for (int i=0; i<4; ++i) live.level[i]=live.from[i]*left/beat;
    }
    /* A deleted target must not keep the shortcut layer locked. Never
     * cancel a newer cue selected in Arrange or reset its macro levels. */
    if (live.armed) {
        uint32_t f=plat_lock();
        if (seq.cue!=live.target || !pats.scene[live.target].used) {
            if (seq.cue==live.target) seq.cue=0xff;
            live.armed=0;
        }
        plat_unlock(f);
    }
    live.entered=live.keys || live.armed || live.back || seq.hm.resolve ||
                 live.level[0] || live.level[1] || live.level[2] || live.level[3];
    if (active || live.entered) {
        if (!pats.scene[live.target].used) live.target = cur_scene();
        for (int i = 0; i < 16; ++i) {
            const int8_t *r = proj.routes[i];
            if (!r[0] || (r[3] && !(live.keys & (1u << (r[3]-1))))) continue;
            int x = r[0] <= 4 ? live.level[r[0]-1] : (live.keys >> ((r[0]-5)%24) & 1u) * 100;
            if (r[0] == 1 && r[1] == 15) x = clampi(2*x-100, 0, 100);
            sum[r[1]] += x * r[2];
        }
    }
    /* The audio tick may interrupt this frame. Defer a normal refresh
     * during publication, but always let STOP and a landing cut through. */
    live.writing=1;
    unsigned weave=0, changed=0, resolve=0;
    for (int i = 0; i < LIVE_DESTS; ++i) {
        int v = sum[i] / 100;
        if (i==LIVE_RESOLVE && v>=50 && live.sent[i]<50) resolve=1;
        if (i >= 2 && i < 10) {
            unsigned bit = 1u << (i-2);
            if (v >= ((seq.wv_macro & bit) ? 50 : 60)) weave |= bit;
        } else if (v!=live.sent[i]) {
            live.sent[i]=v;
            changed=1;
        }
    }
    if (changed || weave!=live.weave) {
        live.weave=(uint8_t)weave;
        live.dirty=1;
    }
    if (landed) live.done=0;
    live.writing=0;
    if (resolve && !live.done) {
        if (playing() && (seq.hm.active==HM_MOVE || seq.hm.active==HM_CHAIN)) {
            seq.hm.resolve=1;
            ui_say("RESOLVE","next bar");
        } else ui_say("RESOLVE","start Harmony");
    }
}
