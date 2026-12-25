/* SPDX-License-Identifier: MPL-2.0
 * MYCEL's chords do not jump: every tone of a key has one place, whatever the chord and however often the song goes round.
 *   sh tests/baukasten/voicing.sh */
#include <stdio.h>
#include <stdlib.h>
#include "seq.h"

unsigned pat_lock(void) { return 0; }
void pat_unlock(unsigned f) { (void)f; }
static int bad;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); bad++; } } while (0)
static int unpack(uint32_t w, int *n) { int c = 0; for (; w; w >>= 8) n[c++] = (int)(w & 255); return c; }

int main(void)
{
    int worst = 0;
    CHECK(hm_place(HV_AUTO) == 0 && !hm_wide(HV_AUTO) && hm_voice(0, 0) == HV_AUTO);
    for (int wide = 0; wide < 2; wide++) for (int place = -HP_LOW; place < HP_N - HP_LOW; place++) {
        const int v = hm_voice(place, wide);
        CHECK(v < HV_ALL && hm_place(v) == place && hm_wide(v) == wide);
        for (int minor = 0; minor < 2; minor++) for (int root = 0; root < 12; root++) for (int color = 1; color < HM_COLORS; color++) {
            hm_block_t key = {(uint8_t)(minor ? 2 : 0), (uint8_t)root, (uint8_t)color, 2, 0};
            int at[12] = {0}, first[8][4], count[8];
            for (int d = 1; d < 8; d++) {
                key.degrees = (uint32_t)d;
                const uint8_t c = hm_chord(key, 0);
                int *n = first[d];
                unsigned pcs = 0;
                count[d] = unpack(hm_placed(c, key, v), n);
                for (int i = 0; i < count[d]; i++) {
                    CHECK(n[i] >= 43 && n[i] <= 91 && (!i || n[i] > n[i - 1]));
                    pcs |= 1u << n[i] % 12;
                    if (!wide) {                        /* a tone two chords share is the same key in both */
                        CHECK(!at[n[i] % 12] || at[n[i] % 12] == n[i]);
                        at[n[i] % 12] = n[i];
                    }
                }
                CHECK(pcs == hm_tones(c) && !(pcs & ~hm_fives(c)));
            }
            if (color == 1 && !wide)                    /* triads: no voice goes further than a fourth, whichever follows which */
                for (int a = 1; a < 8; a++) for (int b = 1; b < 8; b++) for (int i = 0; i < 3; i++) {
                    const int s = abs(first[a][i] - first[b][i]);
                    if (s > worst) worst = s;
                }
        }
    }
    printf("widest step of a voice between two triads: %d semitones\n", worst);
    CHECK(worst <= 5);
    const hm_block_t c = {0, 0, 1, 2, 0};               /* C major, middle: C 55 60 64, G 55 59 62, Am 57 60 64, F 57 60 65 */
    CHECK(hm_placed(0x00, c, 0) == 0x403c37u && hm_placed(0x07, c, 0) == 0x3e3b37u);
    CHECK(hm_placed(0x19, c, 0) == 0x403c39u && hm_placed(0x05, c, 0) == 0x413c39u);
    CHECK(hm_placed(0x00, c, hm_voice(1, 0)) == 0x43403cu && hm_placed(0x00, c, hm_voice(2, 0)) == 0x484340u);
    CHECK(hm_placed(0x00, c, hm_voice(-1, 0)) == 0x3c3734u);
    /* what goes with the chord: C D E G A on C, F G A C D on F, A C D E G on Am */
    CHECK(hm_fives(0x00) == 0x295u && hm_fives(0x05) == 0x2a5u && hm_fives(0x19) == 0x295u);
    printf(bad ? "voicing: %d FAILED\n" : "voicing ok\n", bad);
    return bad != 0;
}
