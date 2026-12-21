#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Run from the repository root. Pull the predicate and types from this checkout.
set -eu
d=$(mktemp -d)
trap 'rm -f "$d/links.c" "$d/links";rmdir "$d"' EXIT
cat > "$d/links.c" <<'C'
#include <stdio.h>
#include "harmony.h"
static struct {
    hm_band_t band;
    hm_chain_t harmony;
    hm_block_t local[NSCENE];
} proj;
C
sed -n '/^static int sb_harmony(int n)/,/^}/p' app/shroom_song.c >> "$d/links.c"
cat >> "$d/links.c" <<'C'
int main(void)
{
    int tests = 0;
    for (int local=0; local<2; local++)
        for (int count=0; count<=HM_SLOTS; count++)
            for (int link=0; link<=HL_STOP; link++) {
                int expected = local;
                proj.local[3].degrees = local;
                proj.band.link[3] = link;
                proj.harmony.count = count;
                for (int j=0; j<count; j++)
                    if (link==j+1 || link==HL_CHAIN) expected = 1;
                if (!!sb_harmony(3)!=expected) {
                    printf("FAIL local %d count %d link %d\n", local, count, link);
                    return 1;
                }
                tests++;
            }
    printf("sb_harmony: %d cases passed (local x count x link)\n",tests);
}
C
cc -std=c11 -Iapp/seq -Iapp/dsp -Iapp -Ibase/include "$d/links.c" -o "$d/links"
"$d/links"
