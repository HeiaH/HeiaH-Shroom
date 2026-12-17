// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>

/* HC01 stores the count followed by count four-byte records. IDs are append-only. */
enum { HM_SLOTS = 8, HM_COLORS = 6, HM_TIMES = 4, HM_BRIDGE = 19, HM_MOVES = 27 };
typedef struct { uint8_t move, root, color, time; } hm_block_t;
typedef struct { hm_block_t block[HM_SLOTS]; uint8_t count; } hm_chain_t;
typedef struct {
    const char *style, *name;
    uint8_t group, minor, count, chord[12];
} hm_move_t;
extern const hm_move_t hm_moves[HM_MOVES];
extern const char *const hm_suffix[];
uint8_t hm_chord(hm_block_t block, unsigned index);
static inline int hm_valid(hm_block_t b)
{
    return b.move < HM_MOVES && b.root < 12 && b.color < HM_COLORS && b.time < HM_TIMES;
}
enum { HM_IDLE, HM_MOVE, HM_CHAIN, HM_PREVIEW, HM_OFF };
typedef struct {
    /* UI publishes a snapshot under plat_lock. Audio owns the running copy. */
    hm_chain_t queued, run;
    volatile uint8_t request, active, slot, pos, chord, out, audition;
    volatile uint32_t word;
    uint32_t sounding, remaining, prior;
    uint8_t track, left;
} hm_state_t;
