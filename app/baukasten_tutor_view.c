// SPDX-License-Identifier: MPL-2.0
/* The tutorial's screen (baukasten_tutor.c). No words: the only letters are those printed on the FM-1's own buttons and
 * knobs, drawn as they look there. Top: a mushroom for each thing learnt. Middle: the control, big, and a hand that shows
 * what to do. Bottom: the whole FM-1 with that control lit where it really is. */
#define TU_PINK RGB(236,120,190)
#define TU_PINK_DIM RGB(92,48,82)
#define TU_CREAM RGB(255,232,206)
#define TU_BODY RGB(40,45,54)
#define TU_TRAY RGB(20,23,29)
#define TU_OFFC RGB(62,68,79)
#define TU_FREE RGB(140,152,166)
#define TU_GREEN RGB(70,220,110)
#define TU_CAP RGB(13,14,17)
enum { TU_MAP_Y = 128, TU_MID = 80 };
static unsigned tu_ph;                               /* 0..15: the picture's clock, 1.6 s round */

/* an ellipse with soft ends, or its upper half */
static void tu_oval(int cx, int cy, int rx, int ry, int half, uint16_t c)
{
    for (int j = -ry; j <= (half ? 0 : ry); j++) {
        const float q = 1.0f - (float)(j * j) / ((float)(ry * ry) + 0.5f * ry + 0.2f);
        if (q <= 0.0f)
            continue;
        const float x = q * 1024.0f <= 1.0f ? 0.0f : (float)rx * f_sqrt1(q * 1024.0f) / 32.0f;
        const int n = (int)x;
        cv_rect(cx - n, cy + j, 2 * n + 1, 1, c);
        cv_blend(cx - n - 1, cy + j, c, (uint32_t)((x - (float)n) * 255.0f));
        cv_blend(cx + n + 1, cy + j, c, (uint32_t)((x - (float)n) * 255.0f));
    }
}
/* a mushroom r wide each way, standing on y */
static void tu_shroom(int x, int y, int r, uint16_t cap, uint16_t stem)
{
    const int h = r * 5 / 6 > 1 ? r * 5 / 6 : 1, w = r * 2 / 3 | 1;
    cv_rect(x - w / 2, y - h, w, h, stem);
    if (r > 6)
        tu_oval(x, y - 1, w / 2 + 1, 2, 0, stem);
    tu_oval(x, y - h, r, r, 1, cap);
    if (r > 5) {
        tu_oval(x - r / 2, y - h - r / 3, r / 6, r / 6, 0, TU_CREAM);
        tu_oval(x + r / 3, y - h - r / 2, r / 5, r / 5, 0, TU_CREAM);
        tu_oval(x + r * 2 / 3, y - h - r / 6, r / 9, r / 9, 0, TU_CREAM);
    }
}
/* a hand from below, its fingertip at x, y */
static void tu_hand(int x, int y)
{
    static const int8_t part[4][5] = {{-7,-2,14,30,7}, {-13,18,30,24,9}, {-5,0,10,28,5}, {-11,20,26,20,7}};
    for (int i = 0; i < 4; i++)
        round_box(x + part[i][0], y + part[i][1], part[i][2], part[i][3], part[i][4], i < 2 ? BK_BG : TU_CREAM);
    for (int i = 0; i < 3; i++)
        cv_rect(x - 4 + 6 * i, y + 21, 1, 7, RGB(196,150,120));
}
static int tu_down(void) { return (tu_ph & 7u) >= 4u; }   /* the hand presses */
static void tu_poke(int x, int y) { tu_hand(x, y + (tu_down() ? 0 : 9)); }
static void tu_dots(int x, int y, int n, int of)
{
    for (int i = 0; i < of; i++) {
        const int at = x - 8 * (of - 1) + 16 * i;
        tu_oval(at, y, 5, 5, 0, i < n ? TU_PINK : i == n && tu_down() ? BK_INK : TU_OFFC);
    }
}

/* ---- the controls as they look on the panel */
static const char *const tu_label[NB] = {"FX", "SEL", "ENV", "LFO", "EDIT", "GLO", "HOME", "SAVE", "ARP", "SEQ", "PLAY",
                                         "REC", "OCT-", "OCT+"};
static void tu_button(int cx, int cy, int b, int down)
{
    const int y = cy - 24 + (down ? 2 : 0);
    round_box(cx - 44, cy - 24, 88, 62, 11, TU_TRAY);
    round_box(cx - 42, y, 84, 56, 10, down ? BK_INK : TU_FREE);
    round_box(cx - 40, y + 2, 80, 52, 8, TU_CAP);
    if (b == B_PLAY) {
        text_c(cx, y + 2, &FONT_B, "PLAY", BK_INK);
        text_c(cx, y + 18, &FONT_B, "STOP", BK_INK);
    } else {
        const int big = text_w(&FONT_L, tu_label[b]) <= 76;
        text_c(cx, y + (big ? 3 : 9), big ? &FONT_L : &FONT_B, tu_label[b], b == B_REC ? BK_RED : BK_INK);
    }
}
static void tu_knob(int cx, int cy, int enc, int n, int of)
{
    static const int8_t arc[12][2] = {{0,-10},{5,-9},{9,-5},{10,0},{9,5},{5,9},{0,10},{-5,9},{-9,5},{-10,0},{-9,-5},{-5,-9}};
    const uint16_t cap = enc >= EN_K1 ? cap_ink[enc - EN_K1] : RGB(74,80,92);
    const int a = tu_ph % 12u, full = of ? (n * 12 + of - 1) / of : 0;
    for (int i = 0; i < 12; i++) {                   /* the way done, and light that runs clockwise */
        const int lead = (a + 12 - i) % 12;
        tu_oval(cx + arc[i][0] * 39 / 10, cy + arc[i][1] * 39 / 10, i < full ? 5 : lead < 3 ? 5 - lead : 2,
                i < full ? 5 : lead < 3 ? 5 - lead : 2, 0, i < full ? TU_PINK : lead < 3 ? BK_INK : TU_OFFC);
    }
    tu_oval(cx, cy, 30, 30, 0, TU_TRAY);
    tu_oval(cx, cy, 27, 27, 0, cap);
    for (int i = 5; i < 10; i++)
        tu_oval(cx + arc[a][0] * i / 4, cy + arc[a][1] * i / 4, 2, 2, 0, enc >= EN_K1 ? BK_BG : BK_INK);
}
static int tu_key_x(int k)                           /* a key's middle, in half white keys */
{
    const int w = ordinal(WHITE_K, 16, k);
    return w >= 0 ? 2 * w + 1 : (k - ordinal(BLACK_K, 11, k)) * 2;
}
static void tu_keys(int cx, int k, int reach, int hand)   /* the target and its neighbours, white below, black above */
{
    const int white = ordinal(WHITE_K, 16, k) >= 0, down = hand && tu_down();
    round_box(cx - reach, 30, 2 * reach, 78, 10, TU_TRAY);
    for (int i = 0; i < NKEYS; i++) {
        const int x = cx + (tu_key_x(i) - tu_key_x(k)) * 15, w = ordinal(WHITE_K, 16, i) >= 0, on = i == k;
        if (x - 12 < cx - reach + 2 || x + 12 > cx + reach - 2)
            continue;
        round_box(x - 11, (w ? 64 : 35) + (on && down ? 2 : 0), 22, w ? 40 : 25, 11, on ? (down ? BK_INK : TU_PINK) : TU_OFFC);
    }
    if (hand)
        tu_poke(cx, white ? 90 : 53);
}

/* ---- what it is for: small pictures at the left */
static void tu_drum(int x, int y, int kind, uint16_t c)   /* kick from the front, snare with sticks, two cymbals */
{
    if (kind == 0) {
        tu_oval(x, y, 11, 11, 0, c);
        tu_oval(x, y, 8, 8, 0, BK_BG);
        tu_oval(x, y, 4, 4, 0, c);
    } else if (kind == 1) {
        cv_linef(x - 11, y - 11, x + 1, y - 3, c, 2.0f);
        cv_linef(x + 11, y - 11, x - 1, y - 3, c, 2.0f);
        cv_rect(x - 10, y, 21, 8, c);
        tu_oval(x, y, 10, 3, 0, BK_BG);
        tu_oval(x, y, 8, 2, 0, c);
        tu_oval(x, y + 8, 10, 2, 0, c);
    } else {
        cv_rect(x, y - 10, 2, 20, c);
        tu_oval(x, y - 2, 11, 3, 1, c);
        tu_oval(x, y + 3, 11, 3, 1, c);
        cv_linef(x, y + 9, x - 6, y + 12, c, 1.5f);
        cv_linef(x, y + 9, x + 7, y + 12, c, 1.5f);
    }
}
static void tu_turtle(int x, int y)
{
    tu_oval(x + 15, y - 4, 5, 5, 0, RGB(120,210,120));
    cv_rect(x - 9, y, 5, 6, RGB(120,210,120));
    cv_rect(x + 4, y, 5, 6, RGB(120,210,120));
    tu_oval(x, y + 1, 13, 12, 1, RGB(60,150,80));
    tu_oval(x, y - 4, 4, 3, 0, RGB(120,210,120));
    cv_rect(x + 17, y - 6, 2, 2, BK_BG);
}
static void tu_hare(int x, int y)
{
    const uint16_t c = RGB(222,200,176);
    tu_oval(x - 3, y, 12, 7, 0, c);
    tu_oval(x + 10, y - 8, 6, 5, 0, c);
    tu_oval(x + 5, y - 19, 2, 8, 0, c);
    tu_oval(x + 10, y - 20, 2, 8, 0, c);
    tu_oval(x - 15, y - 2, 3, 3, 0, BK_INK);
    cv_linef(x - 9, y + 5, x - 16, y + 9, c, 3.0f);
    cv_linef(x + 5, y + 4, x + 14, y + 8, c, 3.0f);
    cv_rect(x + 12, y - 9, 2, 2, BK_BG);
}
static void tu_picture(int step, int x, int y)
{
    const int hop = tu_down() ? 3 : 0;
    switch (step) {
    case TU_DRUM: case TU_KICK: case TU_SNARE: case TU_HAT:
        tu_drum(x, y - hop, step == TU_SNARE ? 1 : step == TU_HAT ? 2 : step == TU_DRUM ? clampi(tu.count, 0, 2) : 0, BK_INK);
        break;
    case TU_PLAY:
        for (int i = 0; i < 24; i++)
            cv_rect(x - 10, y - 12 + i, i < 12 ? 2 * i + 1 : 2 * (24 - i), 1, TU_GREEN);
        break;
    case TU_KIT:                                     /* another drum, and another */
        tu_drum(x, y - 14, (int)(tu_ph / 5u) % 3, cap_ink[(tu_ph / 5u) % 4u]);
        tu_drum(x, y + 16, (int)(tu_ph / 5u + 1) % 3, cap_ink[(tu_ph / 5u + 1) % 4u]);
        break;
    case TU_BASS:                                    /* low: one big one */
        tu_shroom(x, y + 20 - hop, 22, TU_PINK, TU_CREAM);
        break;
    case TU_CHORD:                                   /* three at once */
        tu_shroom(x - 14, y + 18 - hop, 10, cap_ink[0], TU_CREAM);
        tu_shroom(x + 14, y + 18 - hop, 10, cap_ink[1], TU_CREAM);
        tu_shroom(x, y + 6 - hop, 10, cap_ink[2], TU_CREAM);
        break;
    case TU_TUNE:                                    /* one after the other, up */
        for (int i = 0; i < 3; i++)
            tu_shroom(x - 15 + 15 * i, y + 20 - 11 * i - ((int)(tu_ph / 3u) % 3 == i ? 5 : 0), 7, TU_PINK, TU_CREAM);
        break;
    case TU_OCT:
        if (tu.count < 2)
            tu_shroom(x, y - 14 - hop, 7, TU_PINK, TU_CREAM);
        else
            tu_shroom(x, y + 24 - hop, 22, TU_PINK, TU_CREAM);
        break;
    case TU_SOUND:
        for (int i = 0; i < 4; i++)
            tu_oval(x - 11 + 22 * (i & 1), y - 11 + 22 * (i >> 1), tu.turned[i] >= 6 ? 9 : 6, tu.turned[i] >= 6 ? 9 : 6, 0,
                    cap_ink[i]);
        break;
    case TU_TEMPO:
        tu_turtle(x - 2, y + 24);
        tu_hare(x, y - 8);
        break;
    case TU_MUTE:
        tu_drum(x, y, 0, BK_INK);                    /* what comes next: silent, or heard again */
        if (!tu.count)
            cv_linef(x - 15, y - 15, x + 15, y + 15, BK_RED, 4.0f);
        else
            for (int i = 0; i < 2 && tu_down(); i++) {
                cv_linef(x - 16 - 5 * i, y - 7 - 3 * i, x - 16 - 5 * i, y + 7 + 3 * i, BK_INK, 2.0f);
                cv_linef(x + 16 + 5 * i, y - 7 - 3 * i, x + 16 + 5 * i, y + 7 + 3 * i, BK_INK, 2.0f);
            }
        break;
    default:                                         /* a mushroom into its box */
        tu_shroom(x, y - 4 + hop * 2, 10, TU_PINK, TU_CREAM);
        cv_rect(x - 18, y + 6, 4, 20, BK_INK);
        cv_rect(x + 15, y + 6, 4, 20, BK_INK);
        cv_rect(x - 18, y + 24, 37, 4, BK_INK);
    }
}

/* ---- the middle */
static void tu_grid(void)                            /* three drums, sixteen boxes: fill the ones that blink */
{
    static const uint16_t want[] = {0x1111, 0x1010, 0x4444};
    const int now = tu.step == TU_KICK ? 0 : tu.step == TU_SNARE ? 1 : 2, at = playing() ? eng_step[0] & 15 : -1;
    for (int r = 0; r < 3; r++) {
        const int y = 28 + 33 * r, mine = r == now;
        tu_drum(17, y + 14 - (mine && ui.dsound != r && tu_down() ? 3 : 0), r, mine ? BK_INK : r < now ? TU_FREE : TU_OFFC);
        for (int i = 0; i < 16; i++) {
            const int x = 36 + 12 * i + i / 4 * 3, set = kit_has(ui_step(tpat(0), i), r + 1);
            const int ask = mine && !set && want[r] >> i & 1u, next = ask && tu.h.kind == TU_KEY && tu.h.id == WHITE_K[i];
            cv_round(x, y, 11, 28, 4, i == at ? BK_INK : next && tu_down() ? BK_INK : ask ? TU_FREE : BK_WELL);
            if (ask)
                cv_round(x + 2, y + 2, 7, 24, 3, BK_BG);
            if (set)
                tu_shroom(x + 5, y + 21, 5, r <= now ? TU_PINK : TU_PINK_DIM, i == at ? TU_OFFC : TU_CREAM);
        }
    }
}
static void tu_notes(int n, int of)                  /* any white key: a mushroom for every note played */
{
    const int hop = (int)(tu_ph / 4u) % 4;
    round_box(58, 52, 178, 60, 12, TU_TRAY);
    for (int i = 0; i < 6; i++)
        round_box(65 + 28 * i, 58, 24, 48, 12, i == hop + 1 && tu_down() ? BK_INK : TU_PINK);
    for (int i = 0; i < of; i++) {
        if (i < n)
            tu_shroom(94 + 34 * i, 46, 10, TU_PINK, TU_CREAM);
        else
            tu_oval(94 + 34 * i, 42, 3, 3, 0, TU_OFFC);
    }
    if (seq_writing())
        tu_oval(224, 36, 7, 7, 0, tu_ph & 4u ? BK_RED : RGB(120,30,30));
    tu_hand(77 + 28 * (hop + 1), 82 + (tu_down() ? 0 : 8));
}
static void tu_middle(void)
{
    const tu_hint_t *h = &tu.h;
    const int down = tu_down(), grid = tu.step == TU_KICK || tu.step == TU_SNARE || tu.step == TU_HAT;
    const int held = (ui.btn & HOME_BIT) != 0;
    if (grid && h->kind == TU_KEY && !h->hold) {
        tu_grid();
        return;
    }
    tu_picture(tu.step, 29, TU_MID - 4);
    switch (h->kind) {
    case TU_BTN:
        tu_button(146, 58, h->id, down);
        tu_poke(146, 82);
        if (h->of > 1)
            tu_dots(212, 58, h->n, h->of);
        break;
    case TU_ENC:
        tu_knob(146, TU_MID - 6, h->id, h->n, h->of);
        if (h->id < EN_K1)                           /* (its name as printed over it) */
            text_c(210, 34, &FONT_XS, h->id == EN_SELECT ? "SELECT" : "PRESETS", BK_INK);
        break;
    case TU_KEY:
        if (h->hold) {                               /* one hand stays, the other plays */
            tu_button(104, 58, B_HOME, held || down);
            tu_hand(104, 82 + (held || down ? 0 : 9));
            tu_keys(194, h->id, 42, held);
        } else
            tu_keys(146, h->id, 88, 1);
        break;
    case TU_WHITE: tu_notes(h->n, h->of); break;
    }
}
static void tu_reward(void)                          /* one more mushroom */
{
    const unsigned t = plat_ms() - tu.party;
    const int r = clampi((int)t / 14, 4, 36), up = t > 700u ? (int)(t / 120u & 1u) * 4 : 0;
    static const int8_t ray[8][2] = {{0,-10},{7,-7},{10,0},{7,7},{0,10},{-7,7},{-10,0},{-7,-7}};
    for (int i = 0; i < 8; i++) {
        const int d = clampi((int)t / 12, 0, 62) + 6 * (i & 1);
        tu_oval(120 + ray[i][0] * d * 14 / 100, 74 + ray[i][1] * d * 7 / 100, 4, 4, 0, cap_ink[i & 3]);
    }
    tu_shroom(120, 116 - up, r, TU_PINK, TU_CREAM);
}

/* ---- the FM-1, small: 240 x 110, everything where it is */
static uint16_t tu_shade(int lit, int freed, int target)
{
    return target ? (tu_ph & 3u) < 2u ? BK_INK : TU_PINK : lit ? BK_INK : freed ? TU_FREE : TU_OFFC;
}
static void tu_ring(int cx, int cy, int rx, int ry)
{
    const int g = 3 + (int)(tu_ph & 3u) * 2 + (tu.nope && plat_ms() - tu.nope < 500u ? 5 : 0);
    cv_frame(cx - rx - g, cy - ry - g, 2 * (rx + g), 2 * (ry + g), (rx < ry ? rx : ry) + g, BK_INK, TU_BODY);
    round_box(cx - rx - g + 2, cy - ry - g + 2, 2 * (rx + g) - 4, 2 * (ry + g) - 4, (rx < ry ? rx : ry) + g - 2, TU_BODY);
}
static void tu_map(void)
{
    const tu_hint_t *h = &tu.h;
    const int held = (ui.btn & HOME_BIT) != 0, y0 = TU_MAP_Y;
    round_box(0, y0, 240, 111, 11, TU_BODY);
    round_box(72, y0 + 7, 57, 41, 6, BK_BG);
    tu_shroom(100, y0 + 38, 11, TU_PINK_DIM, TU_OFFC);
    round_box(8, y0 + 57, 224, 48, 7, TU_TRAY);
    for (int pass = 0; pass < 2; pass++) {           /* the target last: its ring lies over its neighbours */
        for (int i = 0; i < 8; i++) {                /* MASTER, SELECT, PRESETS, ALGORITHM, K1..K4 */
            static const int8_t enc[] = {-1, EN_SELECT, EN_PRESET, EN_ALGO, EN_K1, EN_K2, EN_K3, EN_K4};
            const int x = i < 4 ? 25 + 27 * (i & 1) : 146 + 25 * (i - 4), y = y0 + (i < 4 ? 14 + 18 * (i >> 1) : 14);
            const int target = h->kind == TU_ENC && enc[i] == h->id;
            if (target != pass)
                continue;
            if (target)
                tu_ring(x, y, 7, 7);
            tu_oval(x, y, 7, 7, 0, i > 3 ? cap_ink[i - 4] : target ? tu_shade(0, 0, 1) : TU_OFFC);
            cv_rect(x, y - 6, 1, 5, i > 3 || target ? BK_BG : TU_FREE);
        }
        for (int b = 0; b < NB; b++) {
            const int oct = b >= B_OCTDN, col = b % 6;
            const int x = oct ? b == B_OCTDN ? 27 : 51 : 146 + 15 * col, y = y0 + (oct ? 49 : b < 6 ? 33 : 44);
            const int target = (h->kind == TU_BTN && h->id == b) || (h->hold && b == B_HOME);
            if (target != pass)
                continue;
            if (target)
                tu_ring(x, y, oct ? 10 : 7, 4);
            round_box(x - (oct ? 10 : 6), y - 4, oct ? 20 : 13, 8, 2,
                      target && b == B_HOME && held ? BK_INK : tu_shade(ui.btn >> b & 1u, tu_free_btn(b), target));
        }
        for (int k = 0; k < NKEYS; k++) {
            const int w = ordinal(WHITE_K, 16, k) >= 0, x = 12 + tu_key_x(k) * 27 / 4;
            const int target = (h->kind == TU_KEY && h->id == k) || (h->kind == TU_WHITE && w);
            if ((target && h->kind == TU_KEY) != pass)
                continue;
            if (target && h->kind == TU_KEY)
                tu_ring(x, y0 + (w ? 90 : 68), 5, w ? 11 : 7);
            round_box(x - 5, y0 + (w ? 79 : 61), 11, w ? 22 : 14, 5, tu_shade(ui.keys >> k & 1u, tu_free_key(k), target));
        }
    }
    if ((tu.step == TU_KICK || tu.step == TU_SNARE || tu.step == TU_HAT) && h->kind == TU_KEY && !h->hold)
        tu_poke(12 + tu_key_x(h->id) * 27 / 4, y0 + (ordinal(WHITE_K, 16, h->id) >= 0 ? 88 : 68));   /* (the middle is the grid) */
}
static void tu_garden(void)                          /* what is learnt, along the thread they grow from */
{
    const int n = tu.slot >= NPROJ && tu.step >= TU_N ? TU_SAVE : TU_N;
    cv_rect(4, 22, 232, 1, TU_PINK_DIM);
    for (int i = 0; i < n; i++) {
        const int x = 120 + (2 * i + 1 - n) * 17 / 2, now = i == tu.step && !tu_party();
        if (i < tu.step)
            tu_shroom(x, 22, 7, TU_PINK, TU_CREAM);
        else
            tu_oval(x, 22, now && tu_down() ? 4 : 2, now && tu_down() ? 4 : 2, 0, now ? BK_INK : TU_PINK_DIM);
    }
}
static void tu_end(void)                             /* all of them, dancing to the child's own song */
{
    const int beat = playing() ? eng_step[0] / 2 & 1 : tu_ph >> 2 & 1;
    for (int i = 0; i < 14; i++) {
        const int row = i / 5, x = 28 + 46 * (i % 5) + (row == 2 ? 23 : 0);
        const int up = (i + beat) & 1 ? 12 : 0;
        tu_shroom(x, 78 + 72 * row - up, 16 + i % 3 * 3, i % 4 ? cap_ink[i & 3] : TU_PINK, TU_CREAM);
    }
    cv_rect(0, 224, 240, 2, TU_PINK_DIM);
}
static void tu_draw(void)
{
    const uint32_t now = plat_ms(), all = (1u << NKEYS) - 1u;
    tu_ph = now / 100u & 15u;
    /* the lights: the next control blinks, what is unlocked glows, the rest is dark */
    const tu_hint_t *h = &tu.h;
    const int blink = now % 600u < 380u, held = (ui.btn & HOME_BIT) != 0, wait = h->hold && !held;
    uint32_t btn = ui.btn, key = ui.keys, dbtn = 0, dkey = 0, mkey = 0, tb = 0, tk = 0;
    if (tu.on == TU_FINALE) {
        const uint32_t s = now / 90u;
        key = 1u << (s % NKEYS) | 1u << ((s + 9u) % NKEYS) | 1u << ((s + 18u) % NKEYS);
        dkey = all & ~key;
        btn = 1u << (s % NB);
        dbtn = ((1u << NB) - 1u) & ~btn;
    } else {
        for (int b = 0; b < NB; b++)
            if (tu_free_btn(b))
                dbtn |= 1u << b;
        for (int k = 0; k < NKEYS; k++)
            if (tu_free_key(k))
                dkey |= 1u << k;
        if (bk_mode() == BK_STEPS && !pat_none(sel_trk()))   /* the steps that are set, as on the grid page */
            for (int i = 0; i < 16; i++) {
                const step_t *st = ui_step(sel_tpat(), step_shown(i));
                if (sel_drum() ? kit_has(st, sel_dsound() + 1) : !step_empty(st))
                    mkey |= 1u << WHITE_K[i];
            }
        if (h->kind == TU_BTN)
            tb = 1u << h->id;
        else if (wait)
            tb = HOME_BIT;
        else if (h->kind == TU_KEY)
            tk = 1u << h->id;
        else if (h->kind == TU_WHITE)
            for (int i = 0; i < 16; i++)
                tk |= 1u << WHITE_K[i];
        if (seq.rec)
            btn |= 1u << B_REC;
        if (blink)
            btn |= tb, key |= tk;
        else
            btn &= ~(tb & ~ui.btn), dbtn &= ~tb, dkey &= ~tk, mkey &= ~tk;
    }
    if (btn & 1u << B_PLAY || dbtn & 1u << B_PLAY) {  /* PLAY: green, never red */
        const int on = btn >> B_PLAY & 1u;
        btn = (btn & ~(1u << B_PLAY)) | (on ? LED_PLAY_GREEN : 0u);
        dbtn = (dbtn & ~(1u << B_PLAY)) | (on ? 0u : LED_PLAY_GREEN);
    }
    mkey &= ~key;
    plat_lights(btn, key, dbtn & ~btn, dkey & ~key & ~mkey, 1);
    plat_lights_mid(0, mkey);
    /* one quarter of the screen a frame: it moves all the time, and the sound comes first */
    const int y = (int)(ui.frame % (240 / CV_ROWS)) * CV_ROWS;
    uint32_t sig = hash_pair(0x54555430u + tu_ph, tu.step | tu.count << 8 | (uint32_t)tu.on << 16 | (uint32_t)held << 20);
    sig = hash_u(sig, h->kind | h->id << 8 | h->hold << 16 | h->n << 20 | (uint32_t)tu_party() << 28);
    sig = hash_u(sig, ui.keys);
    sig = hash_u(sig, ui.btn);
    sig = hash_u(sig, (uint32_t)eng_step[0]);
    if (tu_party() || tu.on == TU_FINALE)
        sig = hash_u(sig, now / 60u);
    if (ui.sig[y / CV_ROWS] == sig)
        return;
    ui.sig[y / CV_ROWS] = sig;
    strip_begin(240, y, BK_BG);
    if (tu.on == TU_FINALE)
        tu_end();
    else {
        if (y < 30)
            tu_garden();
        if (y < TU_MAP_Y) {
            if (tu_party())
                tu_reward();
            else
                tu_middle();
        }
        if (y + CV_ROWS > TU_MAP_Y)
            tu_map();
    }
    cv_blit(0, y);
}
