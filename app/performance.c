// SPDX-License-Identifier: MPL-2.0
/* 0 drum filter, 1 snare send, 2..9 weave gates, 10..49 retain the 0.4.3 mapping.
 * 50..113 add eight controls per track. Sources 29..52 are matrix-only keys. */
static int live_track(int d) { return d < 50 ? (d-10)/5 : (d-50)/8; }
static int live_control(int d) { return d < 50 ? d%5 : 5 + (d-50)%8; }
/* Short labels for the four knob fields. */
static const char *const live_dest[] = {"Vol","FX1","FX2","Cut","Res","Atk","Dec","Sus","Rel","Env","LFO","Mx1","Mx2"};
/* Only the 16 routes can produce offsets. Keep one slot per distinct destination. */
enum { LIVE_ROWS = sizeof proj.routes / sizeof proj.routes[0] };
typedef struct {
    int16_t value[LIVE_ROWS];
    uint8_t dest[LIVE_ROWS], count;
} live_values_t;
static int live_find(const live_values_t *v, int d)
{
    int i = 0;
    while (i < v->count && v->dest[i] != d) ++i;
    return i;
}
static struct {
    live_values_t sent;
    int row, target, armed, back, entered;
    uint32_t keys, native, start;
    uint8_t level[4], from[4];
} live;
static int routing(void) { return (ui.keys >> 25) & 1u; }
static void live_mod(int dest, int offset)
{
    static const uint16_t param[] = {TP_LEVEL, TP_SEND1, TP_SEND2, TP_CUT, TP_RES,
        TP_A, TP_D, TP_S, TP_R, TP_FENV, TP_LAMT, TP_CMIX, TP_S2MIX};
    if (!dest) {
        engine_master(MS_DFILT, clampi(proj.master[MS_DFILT] + offset, 0, 127));
        return;
    }
    int t = dest == 1 ? 0 : live_track(dest);
    int p = dest == 1 ? TP_DRUM(1, DP_SEND2) : param[live_control(dest)];
    int v = proj.trk[t].par[p];
    if (p == TP_LEVEL) offset = offset * v / 100;
    engine_set(t, p, clampi(v + offset, 0, 127));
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

    int active = ui.page == P_THROWS;
    if (!active && !live.entered) return;
    live_values_t next = {0};
    int32_t sum[LIVE_ROWS] = {0}; /* full precision until all contributions are combined */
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
        for (int i = 0; i < LIVE_ROWS; ++i) {
            const int8_t *r = proj.routes[i];
            if (!r[0] || (r[3] && !(live.keys & (1u << (r[3]-1))))) continue;
            int x = r[0] <= 4 ? live.level[r[0]-1] : (live.keys >> ((r[0]-5)%24) & 1u) * 100;
            if (r[0] == 1 && r[1] == 15) x = clampi(2*x-100, 0, 100);
            int contribution = x * r[2];
            if (!contribution) continue;
            int j = live_find(&next, r[1]);
            if (j == next.count) next.dest[next.count++] = r[1];
            sum[j] += contribution;
        }
    }
    unsigned weave = 0;
    for (int j = 0; j < next.count; ++j) {
        int d = next.dest[j], v = sum[j] / 100;
        if (d >= 2 && d < 10) {
            unsigned bit = 1u << (d-2);
            if (v >= ((seq.wv_macro & bit) ? 50 : 60)) weave |= bit;
        } else next.value[j] = v;
    }
    /* Restore destinations that disappeared on key-up, rerouting or page exit. */
    for (int j = 0; j < live.sent.count; ++j) {
        int d = live.sent.dest[j];
        if (live.sent.value[j] && live_find(&next, d) == next.count) live_mod(d, 0);
    }
    for (int j = 0; j < next.count; ++j) {
        int d = next.dest[j], prev = live_find(&live.sent, d);
        int old = prev < live.sent.count ? live.sent.value[prev] : 0;
        if (next.value[j] != old) live_mod(d, next.value[j]);
    }
    live.sent = next;
    seq.wv_macro = weave;
}
