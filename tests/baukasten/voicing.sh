#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# MYCEL's chord places (app/seq/harmony.c hm_placed) against the sequencer alone.
set -eu
cd "$(dirname "$0")/../.."
mkdir -p build/host
${CC:-cc} -O2 -ffp-contract=off -std=c99 -Wall -Wextra -Wdouble-promotion -Werror -DPLAT_HOST -DSHROOM_BAUKASTEN=1 \
    -Iapp -Iapp/seq -Iapp/dsp -Ibase/include -o build/host/voicing tests/baukasten/voicing.c app/seq/seq.c app/seq/pattern.c
build/host/voicing
