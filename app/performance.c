// SPDX-License-Identifier: MPL-2.0
/* Session routes: 1..4 knobs, 5..28 momentary throws. Gate 0 is unconditional. */
static int8_t matrix[16][4] = {
    {1,0,45,0}, {1,1,-85,0}, {2,2,68,0}, {2,3,44,0},
    {3,4,50,0}, {3,5,26,0}, {3,7,32,0}, {4,6,74,8}, {23,2,22,0}
};
static const char *const live_dest[] = {"DrFilt","T2 Vol","T3 Dly","T4 Dly","T3 Cut","T3 Res","Sn Rev","T4 Cut"};
static struct {
    int sent[8], row, target, armed, back, entered;
    uint32_t keys, start;
    uint8_t level[4], from[4];
} live;
static int routing(void) { return (ui.keys >> 25) & 1u; }
static void live_mod(int dest, int offset)
{
    static const uint8_t track[] = {0, 1, 2, 3, 2, 2, 0, 3};
    static const uint16_t param[] = {0, TP_LEVEL, TP_SEND1, TP_SEND1, TP_CUT, TP_RES, TP_DRUM(1, DP_SEND2), TP_CUT};
    if ((unsigned)dest >= sizeof track) return;
    if (!dest) {
        engine_master(MS_DFILT, clampi(proj.master[MS_DFILT] + offset, 0, 127));
        return;
    }
    int t = track[dest], p = param[dest];
    int v = proj.trk[t].par[p];
    if (p == TP_LEVEL) offset = offset * v / 100;
    engine_set(t, p, clampi(v + offset, 0, 127));
}
static void live_release(void)
{
    for (int i = 0; i < 24; ++i)
        if ((live.keys >> i) & 1u)
            engine_punch(punch_of_key(i), 0, -1);
    live.keys = 0;
}
static void live_command(int k)
{
    if (k == 26) {
        if (live.armed) return;
        if (!playing() || live.back || live.target == cur_scene() || (seq.song_on && pats.song.len)) {
            ui_say("DROP", "play a different scene");
            return;
        }
        live.armed = 1;
        engine_scene(live.target, SCENE_BAR);
        return;
    }
    if (live.armed && playing()) engine_scene(cur_scene(), SCENE_BAR);
    live.armed = 0;
    if (k == 24) {
        live_release();
        live.back = 1;
        live.start = plat_ms();
        memcpy(live.from, live.level, 4);
    }
}
static void live_tick(void)
{
    int sum[8] = {0};
    int active = ui.page == P_THROWS;
    if (!active && !live.entered) return;
    live.entered = active;
    if (!active || (live.armed && (!playing() || cur_scene() == live.target))) {
        if (live.armed && playing() && cur_scene() != live.target)
            engine_scene(cur_scene(), SCENE_BAR);
        live.armed = live.back = 0;
        live_release();
        memset(live.level, 0, 4);
    }
    if (live.back) {
        int left = 600000 - (int)(plat_ms() - live.start) * proj.tempo_x10;
        if (left <= 0) left = live.back = 0;
        for (int i = 0; i < 4; ++i) live.level[i] = live.from[i] * left / 600000;
    }
    if (active) {
        if (!pats.scene[live.target].used) live.target = cur_scene();
        for (int i = 0; i < 16; ++i) {
            const int8_t *r = matrix[i];
            if (!r[0] || (r[3] && !(live.keys & (1u << (r[3]-1))))) continue;
            int x = r[0] <= 4 ? live.level[r[0]-1] : (live.keys >> (r[0]-5) & 1u) * 100;
            if (i == 1) x = clampi(2*x-100, 0, 100);
            sum[r[1]] += x * r[2];
        }
    }
    for (int i = 0; i < 8; ++i) {
        int v = sum[i] / 100;
        if (v != live.sent[i]) live_mod(i, live.sent[i] = v);
    }
}
