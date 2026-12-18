// SPDX-License-Identifier: MPL-2.0
/* HOME edits. A separate snapshot, never a pointer into a playing pattern.
 * Only step data travels. Keep lane automation at its destination. */
enum { QE_STEP=1, QE_ROW, QE_BAR, QE_SCENE };
enum { QE_COPY, QE_PASTE, QE_DUP, QE_CLEAR };
typedef struct {
    uint8_t kind, tr, pt, kit, snd, pos, mod;
    union { step_t step[16]; scene_t scene; } data;
} quick_clip_t;
static quick_clip_t quick_clip;
static struct {
    quick_clip_t src;
    unsigned before, after;
    uint8_t op, tr, pt, snd, pos, scene;
    char target[24], source[32];
} quick;
static void quick_apply(void);

static int quick_scope(void)
{
    int t=sel_trk();
    if (lst.open || !home_ready() || ui.lockpg || ui.trickpg || (ui.held_multi && ui.held)) return 0;
    if (ui.page==P_ARRANGE) return ui.keys ? 0 : QE_SCENE;
    if (!steps_page(ui.page) || mod_sel() || t>=NTRK || pat_none(t)) return 0;
    if (ui.held) return QE_STEP;
    if (ui.keys) return 0;
    return is_drum(t) ? QE_ROW : QE_BAR;
}
static int quick_can_paste(int scope)
{
    return scope && scope==quick_clip.kind &&
        (scope==QE_SCENE || quick_clip.kit==!!is_drum(sel_trk()));
}
static unsigned quick_lights(void)
{
    int scope=quick_scope();
    if (!scope) return 0;
    return (1u<<BLACK_K[8]) | (quick_can_paste(scope) ? 1u<<BLACK_K[9] : 0u) |
           (1u<<BLACK_K[10]) | (scope!=QE_SCENE && !(ui.keys & (1u<<WHITE_K[4])) ? 1u<<WHITE_K[4] : 0u);
}
static void quick_draw(void)
{
    uint32_t h=hash_u(hash_tag(0x51454454),quick.before | quick.after<<16);
    if (!begin_main(hash_s(hash_s(h,ui.ask_q),quick.source))) return;
    text_fit(8,3,&FONT_S,quick.source,222,K_TEXT);
    for (int j=0;j<2;j++) {
        unsigned mask=j ? quick.after : quick.before;
        int y=27+j*23;
        text_c(29,y,&FONT_XS,j ? "NEW" : "OLD",j ? cap_ink[1] : cap_ink[3]);
        int inc=quick.src.kind==QE_SCENE ? 22 : 11;
        for (int i=0;i*inc<176;i++)
            cv_round(57+inc*i,y,inc-2,15,2,(mask>>i)&1 ? cap_ink[j ? 1 : 3] : K_LINE);
    }
    text_c(120,74,&FONT_XS,quick.src.kind==QE_SCENE ? "PATTERN LINKS" : "KEEP TARGET LOCKS",K_DIM);
    main_blit();
}
