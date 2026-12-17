// SPDX-License-Identifier: MPL-2.0
/* Optional host probe. The release of a recorded note belongs to its original
 * pattern even if the scene switches to a different pattern or to PAT_NONE. */
#define main sequencer_tests
#include "seq_test.c"
#undef main

static int record_across_scene(int from, int to, int other)
{
    cur = "record-across-scene";
    reset();
    const int t = 2;  /* T3 */
    P.scene[0].pat[t] = from;
    P.scene[1].used = 1;
    P.scene[1].pat[t] = to;
    const int target = to == PAT_NONE ? 0 : to;
    if (from != target) {
        step_t *p = pat_stw(&P, &P.pat[t][target], 15);
        p->note[0] = other;
        p->vel = 94;
        p->len = 3;
    }
    seq_init(&S, &P, par);
    S.clock = SEQ_CLK_INTERNAL;
    S.rec_target = t;
    S.rec = 1;
    start();
    run(14 * L16);
    seq_cue_scene(&S, 1, 0);
    run(L16);
    CHECK(S.scene == 0 && S.ppat[t] == from && seq_rec_pos(&S, t) == 15);
    seq_key(&S, t, 60, 1, 99);
    run(2 * L16);
    CHECK(S.scene == 1 && S.rec && S.rec_note[0] == 60);
    step_t *src = pat_stw(&P, &P.pat[t][from], 15);
    step_t *dst = pat_stw(&P, &P.pat[t][target], 15);
    CHECK(src->note[0] == 60 && src->len == 0);
    CHECK(src == dst || (dst->note[0] == other && dst->len == 3));
    seq_key(&S, t, 60, 0, 0);
    run(256);
    int ok = src->len == 8 && (src == dst || dst->len == 3);
    printf("%s T3 P%d to %s, other note %d: source length %d, target length %d\n",
           ok ? "ok" : "FAIL", from + 1, to == PAT_NONE ? "-" : to ? "P2" : "P1",
           other, src->len, dst->len);
    stop();
    return !ok;
}

int main(void)
{
    int failed = record_across_scene(0, 0, 60);
    failed |= record_across_scene(0, 1, 60);
    failed |= record_across_scene(0, 1, 62);
    failed |= record_across_scene(1, PAT_NONE, 60);
    return failed;
}
