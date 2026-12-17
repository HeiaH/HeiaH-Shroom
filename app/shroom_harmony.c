// SPDX-License-Identifier: MPL-2.0
/* The fourth EDIT page of the Conductor. The scratch move only becomes part
 * of the project on Add or Replace. Editing never mutates a running chain. */
static struct {
    hm_block_t edit;
    uint8_t ready, selected, audition, erase;
    uint32_t erase_at;
} harmony;

static void harmony_init(void)
{
    if (harmony.ready) return;
    harmony.ready = 1;
    harmony.selected = harmony.audition = harmony.erase = 0;
    harmony.edit = proj.harmony.count ? proj.harmony.block[0] :
        (hm_block_t){0, (uint8_t)(seq.brain_key % 12), 0, 1};
}
static int harmony_first(int group)
{
    int i=0;
    while (i < HM_MOVES && hm_moves[i].group < group) i++;
    return i;
}
static void harmony_knobs(knob_t *k)
{
    static const char *const color[] = {"Orig","Triad","7th","9th","Sus4","9/13"};
    static const char *const time[] = {"1/4","1/2","Bar","2 bar"};
    harmony_init();
    hm_block_t b = harmony.edit;
    const hm_move_t *m = &hm_moves[b.move];
    int first = harmony_first(m->group);
    kv(&k[0],"STYLE",m->style,m->group,9);
    kv(&k[1],"MOVE",m->name,b.move-first,harmony_first(m->group+1)-first-1);
    kname(&k[2],"COLOR",color,b.color,HM_COLORS);
    kname(&k[3],"TIME",time,b.time,HM_TIMES);
}
