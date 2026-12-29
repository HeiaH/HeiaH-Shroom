// SPDX-License-Identifier: MPL-2.0
/* MYCEL's signs: the pictures the tutorial and every page after it share. One language for the whole instrument:
 *   a dark button with white letters is that button on the FM-1, a round knob in its colour is that knob,
 *   a hand shows what to press, a mushroom is a sound that is set, seven colours are the seven chords.
 * On the panel dark means not there, a glow means ready, bright means chosen, blinking means this one next. */
/* The look: punched tape at night, drawn by ChatGPT (rounds 1b, 1c), chosen by HeiaH. One rule for every colour:
 *   lilac = chosen, your sound; the four knob colours = those four knobs; the seven chord colours = chords;
 *   green = plays, yes; red = records, no; cream = signs, words, steps that are set. All the rest is the paper's one tone.
 * That tone is this table alone, ls_look picks it (the workshop's TONE): 1 anthracite, 2 blue-grey, 3 fir green. */
static const uint16_t ls_tone[3][10] = {
    {RGB(8,8,8), RGB(24,24,24), RGB(40,40,40), RGB(56,56,56), RGB(72,72,72), RGB(96,96,96), RGB(128,128,128), RGB(152,152,152), RGB(192,192,192), RGB(54,40,72)},
    {RGB(6,10,16), RGB(14,20,30), RGB(24,34,48), RGB(36,50,66), RGB(50,67,86), RGB(68,88,110), RGB(104,128,152), RGB(134,156,178), RGB(176,196,214), RGB(54,42,82)},
    {RGB(5,12,10), RGB(12,24,20), RGB(20,38,32), RGB(30,54,46), RGB(42,72,62), RGB(58,94,82), RGB(98,134,120), RGB(128,160,146), RGB(172,200,186), RGB(54,42,72)}};
#define LS(n) (ls_tone[ls_look - 1][n])
#define LS_HOLE LS(0)                                 /* punched out; black keys, buttons */
#define LS_CASE LS(1)                                 /* behind everything */
#define LS_PANEL LS(2)                                /* the header, a knob's field */
#define LS_TAPE LS(3)                                 /* the tape's paper */
#define LS_RAIL LS(4)                                 /* the same, twice as thick */
#define LS_KEY LS(5)                                  /* a white key */
#define LS_LIP LS(6)                                  /* the light on a cut edge */
#define LS_QUIET LS(7)                                /* a mark that is not on */
#define LS_LINE LS(8)                                 /* a button's rim, brackets */
#define LS_BED LS(9)                                  /* under what is chosen */
#define BK_BLACK LS_HOLE
#define BK_LIGHT RGB(255,243,214)
#define BK_BG LS_CASE
#define BK_WELL LS_TAPE
#define BK_DIM LS_KEY
#define BK_EDGE LS_LIP
#define BK_MID LS_QUIET
#define BK_INK BK_LIGHT
#define BK_RED RGB(255,69,90)                         /* records */
#define BK_NO RGB(255,105,82)
#define TU_PINK RGB(214,166,255)                      /* chosen */
#define TU_PINK_DIM RGB(128,96,160)
#define TU_CREAM BK_LIGHT
#define TU_BODY LS_PANEL
#define TU_TRAY LS_HOLE
#define TU_OFFC LS_RAIL
#define TU_FREE LS_QUIET
#define TU_GREEN RGB(57,223,148)
#define TU_CAP LS_HOLE
static int bk_second;                                 /* the keys do something else now (bk_stage): they fill the picture */
static uint32_t tu_now, tu_dance;                     /* taken once for a whole picture: it is drawn in four bands */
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
        round_box(x + part[i][0], y + part[i][1], part[i][2], part[i][3], part[i][4], i < 2 ? BK_BLACK : TU_CREAM);
    for (int i = 0; i < 3; i++)
        cv_rect(x - 4 + 6 * i, y + 21, 1, 7, RGB(196,150,120));
}
static int tu_down(void) { return (tu_ph & 7u) >= 4u; }   /* the hand presses */
static void tu_poke(int x, int y) { tu_hand(x, y + (tu_down() ? 0 : 9)); }

/* ---- the controls as they look on the panel */
static const char *const tu_label[NB] = {"FX", "SEL", "ENV", "LFO", "EDIT", "GLO", "HOME", "SAVE", "ARP", "SEQ", "PLAY",
                                         "REC", "OCT-", "OCT+"};
static void tu_button(int cx, int cy, int b, int down)
{
    const int y = cy - 24 + (down ? 2 : 0);
    round_box(cx - 44, cy - 24, 88, 62, 7, TU_TRAY);
    round_box(cx - 42, y, 84, down ? 56 : 59, 6, LS_LIP);
    round_box(cx - 42, y, 84, 56, 6, down ? BK_LIGHT : LS_LINE);
    round_box(cx - 40, y + 2, 80, 52, 5, TU_CAP);
    if (b == B_PLAY) {
        text_c(cx, y + 2, &FONT_B, "PLAY", BK_LIGHT);
        text_c(cx, y + 18, &FONT_B, "STOP", BK_LIGHT);
    } else {
        const int big = text_w(&FONT_L, tu_label[b]) <= 76;
        text_c(cx, y + (big ? 3 : 9), big ? &FONT_L : &FONT_B, tu_label[b], b == B_REC ? BK_RED : BK_LIGHT);
    }
}
static void sg_speaker(int x,int y,int n,uint16_t c);
/* A knob to turn: an arrow round it that grows the way to turn, its head with it, holds, and starts again. In degrees, 0 is
 * up, clockwise. */
static float tu_dx(int deg)                          /* its sine */
{
    static const uint8_t tab[7] = {0, 66, 128, 181, 222, 247, 255};   /* (every 15 degrees) */
    deg = ((deg % 360) + 360) % 360;
    const int neg = deg >= 180, d = neg ? deg - 180 : deg, a = d > 90 ? 180 - d : d, i = a / 15;
    const float v = ((float)tab[i] + (a % 15 ? (float)((tab[i + 1] - tab[i]) * (a % 15)) / 15.0f : 0.0f)) / 255.0f;
    return neg ? -v : v;
}
static void tu_arc(int cx, int cy, float r, int from, int to, uint16_t c, float w)
{
    const int way = to > from ? 1 : -1;
    for (int a = from; a != to;) {
        const int left = (to - a) * way, b = a + way * (left < 12 ? left : 12);
        cv_linef((float)cx + r * tu_dx(a), (float)cy - r * tu_dx(a + 90), (float)cx + r * tu_dx(b), (float)cy - r * tu_dx(b + 90), c, w);
        a = b;
    }
}
static void tu_arrow(int cx, int cy, int from, int to)
{
    const int way = to > from ? 1 : -1, p = clampi((int)tu_ph + 1, 1, 11), span = (to - from) * way;
    const int len = clampi(span * p / 11, 14, 360), tip = from + way * len, back = tip - way * (9 + p);
    const float size = 7.0f + 0.7f * (float)p, r = 40.0f;   /* the head: across, and it lies along the way */
    tu_arc(cx, cy, r, from, back, BK_INK, 8.0f);
    const float tx = (float)cx + r * tu_dx(tip), ty = (float)cy - r * tu_dx(tip + 90);
    const float ox = tu_dx(back), oy = -tu_dx(back + 90);
    for (float q = -size; q <= size; q += 1.0f)      /* (from the tip to its broad end) */
        cv_linef(tx, ty, (float)cx + (r + q) * ox, (float)cy + (r + q) * oy, BK_INK, 2.0f);
}
static void sg_speaker(int x,int y,int n,uint16_t c);
static void tu_cap(int cx, int cy, int deg, uint16_t cap, uint16_t mark)   /* the knob itself, as it stands */
{
    tu_oval(cx, cy, 30, 30, 0, TU_TRAY);
    tu_oval(cx, cy, 27, 27, 0, cap);
    cv_linef((float)cx + 12.0f * tu_dx(deg), (float)cy - 12.0f * tu_dx(deg + 90), (float)cx + 23.0f * tu_dx(deg), (float)cy - 23.0f * tu_dx(deg + 90), mark, 5.0f);
}
/* a knob from end to end: how far it is turned is lit, the arrow goes from there to the end; two mushrooms, one for each end,
 * grow while it is heard (tu_sweep) */
static void tu_ends(int cx, int cy, const tu_hint_t *h)
{
    const uint16_t cap = cap_ink[h->id - EN_K1];
    const int at = -140 + 280 * h->n / 16, end = h->way > 0 ? 140 : -140;
    tu_arc(cx, cy, 40.0f, -140, 140, TU_OFFC, 4.0f);
    if (at > -140)
        tu_arc(cx, cy, 40.0f, -140, at, cap, 4.0f);
    if (h->kind == TU_HEAR)
        sg_speaker(214, cy - 20, 1 + (int)(tu_ph / 2u % 3u), BK_INK);
    else                                             /* (near the end: still long enough to be seen as an arrow) */
        tu_arrow(cx, cy, h->way > 0 ? clampi(at, -140, 80) : clampi(at, -80, 140), end);
    const int ground = cy + 38 < 120 ? cy + 38 : 120;
    for (int i = 0; i < 2; i++) {                    /* left the low end, right the high one, as on the knob */
        const int mine = i ? 1 : 3, x = 205 + 23 * i, grown = tu.leg > mine ? 16 : tu.leg == mine ? tu_heard(tu_ear()) : 0;
        cv_rect(x - 9, ground, 19, 2, tu.leg / 2 == !i ? BK_INK : TU_PINK_DIM);
        if (grown)
            tu_shroom(x, ground, 3 + grown * 9 / 16, TU_PINK, TU_CREAM);
    }
    tu_cap(cx, cy, at, cap, TU_CAP);
}
static void tu_knob(int cx, int cy, const tu_hint_t *h)
{
    if (h->way) {
        tu_ends(cx, cy, h);
        return;
    }
    const int enc = h->id, n = h->n, of = h->of, hear = h->kind == TU_HEAR;
    const uint16_t cap = enc >= EN_K1 ? cap_ink[enc - EN_K1] : BK_EDGE;
    if (hear)                                        /* (it waits: listen) */
        sg_speaker(216, cy - 20, 1 + (int)(tu_ph / 2u % 3u), BK_INK);
    else
        tu_arrow(cx, cy, -100, 100);
    if (of > 1) {                                    /* and every click lets a mushroom grow, up to its line */
        const int ground = cy + 42 < 120 ? cy + 42 : 120;
        cv_rect(cx + 54, ground - 40, 36, 2, TU_OFFC);
        cv_rect(cx + 54, ground, 36, 2, TU_PINK_DIM);
        tu_shroom(cx + 72, ground, 5 + 16 * n / of, TU_PINK, TU_CREAM);
    }
    tu_cap(cx, cy, hear ? 0 : -60 + 120 * clampi((int)tu_ph + 1, 1, 11) / 11, cap, enc >= EN_K1 ? BK_BLACK : BK_LIGHT);
}
static int tu_key_x(int k)                           /* a key's middle, in half white keys */
{
    const int w = ordinal(WHITE_K, 16, k);
    return w >= 0 ? 2 * w + 1 : (k - ordinal(BLACK_K, 11, k)) * 2;
}
static void tu_keys(int cx, int k, int reach, int hand, int down)   /* the target and its neighbours, white below, black above */
{
    const int white = ordinal(WHITE_K, 16, k) >= 0;
    round_box(cx - reach, 30, 2 * reach, 78, 10, TU_TRAY);
    for (int i = 0; i < NKEYS; i++) {
        const int x = cx + (tu_key_x(i) - tu_key_x(k)) * 15, w = ordinal(WHITE_K, 16, i) >= 0, on = i == k;
        if (x - 12 < cx - reach + 2 || x + 12 > cx + reach - 2)
            continue;
        round_box(x - 11, (w ? 64 : 35) + (on && down ? 2 : 0), 22, w ? 40 : 25, 11, on ? (down ? BK_LIGHT : TU_PINK) : TU_OFFC);
    }
    if (hand)
        tu_hand(cx, (white ? 90 : 53) + (down ? 0 : 9));
}

/* the kit's eleven sounds as drum machines and scores draw them, 13 x 13 (scale 1), the middle at x, y */
/* n rows of w bits, k times as big, the middle at x, y */
static void sg_bits(const uint16_t *row, int w, int n, int x, int y, int k, uint16_t c)
{
    for (int r = 0; r < n; r++)
        for (int i = 0, m; i < w; i += m) {          /* (a run at a time) */
            for (m = 0; i + m < w && row[r] >> (w - 1 - i - m) & 1; m++) { }
            if (m)
                cv_rect(x + k * (i - w / 2) - k / 2, y + k * (r - n / 2) - k / 2, k * m, k, c);
            else
                m = 1;
        }
}
static void sg_kit(int sound, int x, int y, int scale, uint16_t c)
{
    static const uint16_t rows[NDRUM][13] = {
        {0x1f0,0x60c,0x802,0x9f2,0x1209,0x1209,0x1209,0x1209,0x9f2,0x802,0x60c,0xbfa,0x1803}, /* kick */
        {0x1001,0x802,0x60c,0x110,0xffe,0x1001,0x1fff,0x1495,0x12a5,0x1495,0x1fff,0xffe,0x0}, /* snare */
        {0x0,0x40,0xe0,0x7fc,0x1fff,0x0,0x1fff,0x7fc,0x40,0x40,0xa0,0x110,0x208}, /* hat closed: lid on */
        {0xe,0x7e,0x3f8,0xfc0,0x1e00,0x0,0x0,0x1fff,0x7fc,0x40,0xa0,0x110,0x208}, /* hat open: lid up */
        {0x1110,0x920,0x0,0x150,0x154,0xd54,0x5f4,0x7fc,0x3fc,0x3fc,0x1f8,0x1f8,0x0}, /* clap */
        {0x7fc,0x802,0x1001,0x1803,0x17fd,0x1001,0x1001,0x1001,0x1001,0x1001,0x802,0xffe,0x802}, /* low tom */
        {0x0,0x0,0x7fc,0x802,0x1803,0x17fd,0x1001,0x1001,0x802,0x7fc,0x0,0x0,0x0}, /* high tom */
        {0x3f8,0x404,0x60c,0x5f4,0x802,0x802,0x802,0x802,0x404,0x404,0x208,0x208,0x3f8}, /* conga */
        {0x3c,0x7e,0xff,0xff,0xff,0xfe,0x17c,0x380,0x700,0xe00,0x1c00,0x1800,0x0}, /* shaker */
        {0x1803,0x1803,0x1903,0x1a83,0x1c47,0x182b,0x1813,0x1803,0x1803,0x1fff,0x1fff,0xc06,0x0}, /* string */
        {0xe0,0xa0,0xe0,0x1f0,0x110,0x318,0x208,0x208,0x60c,0x404,0x404,0xc06,0xffe}, /* fm */
    };
    sg_bits(rows[sound], 13, 13, x, y, scale, c);
}
static void tu_turtle(int x, int y)
{
    tu_oval(x + 15, y - 4, 5, 5, 0, RGB(120,210,120));
    cv_rect(x - 9, y, 5, 6, RGB(120,210,120));
    cv_rect(x + 4, y, 5, 6, RGB(120,210,120));
    tu_oval(x, y + 1, 13, 12, 1, RGB(60,150,80));
    tu_oval(x, y - 4, 4, 3, 0, RGB(120,210,120));
    cv_rect(x + 17, y - 6, 2, 2, BK_BLACK);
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
    cv_rect(x + 12, y - 9, 2, 2, BK_BLACK);
}

/* ---- the free instrument: signs about 34 wide and 26 high round x, y; v of max is the value, so the picture turns
 * with its knob */
#define BK_GREEN TU_GREEN
enum { SG_TEMPO, SG_LENGTH, SG_SWING, SG_LEVEL, SG_PATTERN, SG_DIVIDE, SG_FILTER, SG_TAIL, SG_WAVE, SG_SPACE, SG_ECHO,
       SG_PAN, SG_KEY, SG_PHRASE, SG_COLOR, SG_BASS, SG_FORCE, SG_CHANCE, SG_PITCH, SG_SCALE, SG_GROOVE, SG_FX, SG_ARP, SG_REC, SG_NONE, SG_GATE, SG_MOVE, SG_TUNE, SG_SONG, SG_LIVE };
/* the seven chords of the key, one colour each (their boxes, their keys); the eighth is the first, higher */
static const uint16_t bk_degree[9]={RGB(50,67,86),RGB(255,150,132),RGB(255,190,115),RGB(239,235,132),RGB(173,219,99),
                                    RGB(66,215,206),RGB(115,154,255),RGB(255,146,189),RGB(255,150,132)};
static void sg_wave(int x,int y,int n,int kind,uint16_t c)  /* loudspeaker's arcs, n of three */
{
    for(int i=0;i<3;i++)cv_linef(x+i*5,y-3-3*i,x+i*5,y+3+3*i,i<n?c:kind,2.0f);
}
static void sg_speaker(int x,int y,int n,uint16_t c)
{
    cv_rect(x-13,y-4,5,8,c);
    for(int i=0;i<7;i++)cv_rect(x-8+i,y-4-i,1,8+2*i,c);
    sg_wave(x+4,y,n,BK_DIM,c);
}
static void sg_box(int x,int y,int w,uint16_t c)            /* an open box, its floor on y */
{
    cv_rect(x-w,y-w,3,w,c);cv_rect(x+w-2,y-w,3,w,c);cv_rect(x-w,y-2,2*w+1,3,c);
}
static void sg_tick(int x,int y,int r,uint16_t c)
{
    cv_linef(x-r,y,x-r/3,y+r*2/3,c,4.0f);cv_linef(x-r/3,y+r*2/3,x+r,y-r*2/3,c,4.0f);
}
static void sg_cross(int x,int y,int r,uint16_t c)
{
    cv_linef(x-r,y-r,x+r,y+r,c,4.0f);cv_linef(x+r,y-r,x-r,y+r,c,4.0f);
}
static void sg_arrow(int x,int y,int d,uint16_t c)          /* d<0 up, d>0 down */
{
    const int w=2+3*(d<0?-d:d);                              /* (+-2: twice as big) */
    cv_linef(x,y-6*d,x,y+6*d,c,3.0f);cv_linef(x-w,y+(d>1?4:d<-1?-4:d),x,y+6*d,c,3.0f);cv_linef(x+w,y+(d>1?4:d<-1?-4:d),x,y+6*d,c,3.0f);
}
static void sg_back(int x,int y,int d,uint16_t c)           /* one step back (d -1), or forth again */
{
    cv_linef(x-8*d,y+6,x+2*d,y+6,c,2.5f);cv_linef(x+2*d,y+6,x+7*d,y+1,c,2.5f);
    cv_linef(x+7*d,y+1,x+2*d,y-4,c,2.5f);cv_linef(x+2*d,y-4,x-7*d,y-4,c,2.5f);
    cv_linef(x-7*d,y-4,x-2*d,y-9,c,2.5f);cv_linef(x-7*d,y-4,x-2*d,y+1,c,2.5f);
}
/* one beat of the bar, r wide: the ONE is bigger and pink, so where it starts over is seen, not counted */
static void sg_beat(int x,int y,int i,int on,int r)
{
    if(on&&!i)tu_oval(x,y,r+2,r+2,0,BK_INK);
    tu_oval(x,y,r+(on&&i?1:0),r+(on&&i?1:0),0,i?(on?BK_INK:BK_EDGE):on?TU_PINK:TU_PINK_DIM);
}
/* a button of the panel, as it looks there: dark, white letters */
static void sg_cap(int cx,int cy,int b,int w,int h,uint16_t rim)
{
    round_box(cx-w/2,cy-h/2,w,h+2,3,LS_LIP);
    round_box(cx-w/2,cy-h/2,w,h,3,rim);
    round_box(cx-w/2+1,cy-h/2+1,w-2,h-2,2,TU_CAP);
    text_c(cx,cy-7,&FONT_XS,tu_label[b],b==B_REC?BK_RED:BK_LIGHT);
}
static void sg_button(int cx,int cy,int b,uint16_t rim) {sg_cap(cx,cy,b,36,19,rim);}
static void sg_knob(int cx,int cy,int r,uint16_t cap,int v,int max)
{
    static const int8_t dir[11][2]={{-7,7},{-10,4},{-10,-1},{-9,-5},{-5,-9},{0,-10},{5,-9},{9,-5},{10,-1},{10,4},{7,7}};
    const int8_t *d=dir[clampi(v*10/(max?max:1),0,10)];
    tu_oval(cx,cy,r,r,0,TU_TRAY);tu_oval(cx,cy,r-2,r-2,0,cap);
    cv_linef(cx+d[0]*r/25.0f,cy+d[1]*r/25.0f,cx+d[0]*r/13.0f,cy+d[1]*r/13.0f,cap==BK_EDGE||cap==BK_EDGE?BK_LIGHT:BK_BLACK,2.5f);
}
static void sg_draw(int id,int x,int y,int v,int max,uint16_t c)
{
    const int q=max>0?clampi(v*16/max,0,16):0;              /* sixteenths of the way */
    switch(id){
    case SG_TEMPO:
        if(v<100)tu_turtle(x-3,y+5);else tu_hare(x-1,y+7);
        break;
    case SG_LENGTH:                                         /* a ruler, filled as far as it plays */
        for(int i=0;i<4;i++)cv_round(x-17+9*i,y-5,8,11,2,i*max<v*4?c:BK_DIM);
        cv_linef(x-16,y+11,x+16,y+11,c,2.0f);
        break;
    case SG_SWING:{                                         /* a swing: hangs still, or goes far to both sides */
        const int far=q?4+11*q/16:0,up=q*q/32;
        cv_rect(x-17,y-11,35,2,BK_MID);
        if(q){cv_linef(x,y-9,x-far,y+7-up,BK_DIM,2.0f);tu_oval(x-far,y+7-up,4,4,0,BK_DIM);}
        cv_linef(x,y-9,x+far,y+7-up,c,2.0f);tu_oval(x+far,y+7-up,4,4,0,c);
        break;
    }
    case SG_LEVEL:sg_speaker(x,y,v?1+q/6:0,c);break;
    case SG_PATTERN:                                        /* eight pages, one is open */
        for(int i=0;i<8;i++)cv_round(x-17+9*(i%4),y-9+10*(i/4),7,8,2,i==(v&15)-1||(v>15&&i==(v&15))?c:BK_DIM);   /* (16: two) */
        break;
    case SG_DIVIDE:                                         /* many quick ones, or few slow ones */
        for(int n=8-(v>6?6:v),i=0;i<n;i++)cv_round(x-17+35*i/n,y-9,35/n-1>1?35/n-1:1,18,35/n>6?3:0,c);
        break;
    case SG_FILTER:                                         /* the hill's edge goes right as it opens */
        for(int i=0;i<34;i++){
            int h=i<6+q*3/2?16:16-3*(i-6-q*3/2);
            if(h>0)cv_rect(x-17+i,y+8-h,1,h,c);
        }
        break;
    case SG_TAIL:                                           /* how long it rings on */
        for(int i=0;i<34;i++){
            int h=i<3?6*i+4:20-20*(i-3)/(2+2*q);
            if(h>0)cv_rect(x-17+i,y+9-h,1,h,c);
        }
        break;
    case SG_WAVE:                                           /* round and soft, or jagged */
        for(int i=0;i<34;i++){
            static const int8_t soft[17]={0,3,5,7,8,7,5,3,0,-3,-5,-7,-8,-7,-5,-3,0};
            int j=i%17,edge=j<8?j:j<9?0:j-17,h=(soft[j]*(16-q)+edge*q)/16;
            cv_rect(x-17+i,y+h-1,1,3,c);
        }
        break;
    case SG_SPACE:                                          /* the same mushroom in a bigger and bigger cave */
        for(int i=0;i<2;i++){
            int r=8+q*(i?7:4)/16+i*2;
            for(int a=-r;a<=r;a++){
                float h=f_sqrt1((float)(r*r-a*a)+1.0f);
                cv_rect(x+a,y+8-(int)h,1,2,i?BK_DIM:c);
            }
        }
        tu_shroom(x,y+9,5,c,TU_CREAM);
        break;
    case SG_ECHO:                                           /* again, again, smaller */
        for(int i=0;i<4;i++)tu_oval(x-12+9*i,y,6-i,6-i,0,i*5<=q?c:BK_DIM);
        break;
    case SG_PAN:
        cv_rect(x-15,y+6,31,2,BK_DIM);
        cv_rect(x-17,y-7,3,14,BK_MID);cv_rect(x+15,y-7,3,14,BK_MID);
        tu_shroom(x-10+q*20/16,y+7,6,c,TU_CREAM);
        break;
    case SG_KEY:{                                           /* which key is home */
        static const uint8_t place[12]={0,1,2,3,4,6,7,8,9,10,11,12};
        int at=place[v%12];
        for(int w=0;w<7;w++)cv_rect(x-17+5*w,y-9,4,19,at==2*w?c:BK_MID);
        for(int w=0;w<6;w++)if(w!=2){cv_rect(x-15+5*w,y-9,5,11,TU_CAP);cv_rect(x-14+5*w,y-9,3,10,at==2*w+1?c:BK_EDGE);}
        break;
    }
    case SG_PHRASE:                                         /* the chords' own colours */
        for(int i=0;i<4;i++)cv_round(x-17+9*i,y-7,8,15,3,bk_degree[clampi((int)((unsigned)v>>4*i&15),0,8)]);
        break;
    case SG_COLOR:                                          /* how many sound together */
        for(int i=0,n=3+(v>1)+(v>2);i<n;i++)tu_shroom(x+(i<3?10*i-10:10*i-35),y+(i<3?11:0),5,c,TU_CREAM);
        break;
    case SG_BASS:tu_shroom(x,y+12,13,v?c:BK_DIM,v?TU_CREAM:BK_EDGE);break;
    case SG_FORCE:                                          /* soft, or hard: four bars, each higher */
        for(int i=0;i<4;i++)cv_round(x-17+9*i,y+4-5*i,7,6+5*i,1,q>4*i?c:BK_DIM);
        break;
    case SG_GATE:                                           /* one note from here to there: short, or as long as it goes */
        cv_rect(x-15,y-1,31,3,BK_DIM);
        cv_rect(x-17,y-8,2,17,BK_MID);cv_rect(x+16,y-8,2,17,BK_MID);
        cv_round(x-15,y-5,4+27*q/16,11,2,c);
        break;
    case SG_CHANCE:                                         /* a die: six eyes always, one hardly ever */
        cv_round(x-11,y-11,22,22,5,c);
        for(int i=0,n=1+q*5/16;i<n;i++)tu_oval(x-5+10*(i&1),y-6+6*(i/2),2,2,0,BK_BLACK);
        break;
    case SG_SCALE:                                          /* stairs from home to home: five big steps, seven, twelve small ones */
        for(int i=0;i<=v;i++){
            const int a=36*i/(v+1),w=36*(i+1)/(v+1)-a-1,h=5+16*i/v;
            cv_rect(x-18+a,y+11-h,w,h,i%v?c:BK_INK);
        }
        break;
    case SG_PITCH:
        for(int i=0;i<5;i++)cv_rect(x-15,y-10+5*i,31,1,BK_DIM);
        tu_oval(x,y+10-q*20/16,5,4,0,c);
        break;
    }
}
/* ---- punched tape: a hole, a piece of tape with a notch at both ends, a row of the feeder's small holes */
static void ls_hole(int x,int y,int w,int h,uint16_t rim) {cv_round(x,y,w,h,1,rim);cv_rect(x+1,y+1,w-2,h-2,LS_HOLE);}
static void ls_tape(int x,int y,int w,int h,uint16_t c)
{
    round_box(x,y,w,h,2,c);
    for(int i=0;i<2;i++)tu_oval(i?x+w-1:x,y+h/2,1,1,0,LS_CASE);
}
static void ls_feed(int x,int y,int w) {for(int i=0;i+3<=w;i+=5)cv_rect(x+i,y,3,2,LS_HOLE);}
/* what a track is, 15 x 15, the middle at x, y; s: how big it may be, on: what is under it. SG_HARMONY: the module, not a track */
enum { SG_HARMONY = NROLE + 1 };
static void sg_role(int role,int x,int y,int s,uint16_t c,uint16_t on)
{
    static const uint16_t rows[NROLE+2][15]={
        {0x18,0x3c,0x3e,0x76,0xe3,0xe3,0x1c1,0x41c1,0x41c0,0x6380,0x6380,0x3700,0x3e00,0x1e00,0xc00},
        {0x3fff,0x7fff,0x700f,0x7fff,0xf,0x3fff,0x7fff,0x700f,0x7fff,0xf,0x3fff,0x7fff,0x700f,0x7ffc,0x3ff8},
        {0x1c0,0x7f0,0x7f0,0xff8,0x1ffc,0x3ffe,0x7fff,0x7fff,0x7fff,0x3ffe,0x1ffc,0x0,0x0,0x1ffc,0x1ffc},
        {0x7,0x7f,0x1fff,0x1fff,0x1fc7,0x1807,0x1807,0x181f,0x183f,0x187f,0x3c7f,0x7e3e,0x7e1c,0x3c00,0x1800},
        {0x2222,0x6223,0x6223,0x6223,0x6223,0x6223,0x6223,0x6223,0x7777,0x7777,0x7777,0x7777,0x7777,0x7777,0x3776},
        {0x1,0x400f,0x7fff,0x7fff,0x76db,0x76da,0x76de,0x76dc,0x76dc,0x76f8,0x76e0,0x77c0,0x7700,0x7e00,0x7800},
        {0x20c,0x23f,0x73f,0x70c,0x70c,0xf80,0xf80,0x1fe0,0x7ffc,0x1fe0,0xf80,0x700,0x700,0x200,0x200},
        {0x6003,0x7007,0x380e,0x1c1c,0x1ffc,0x3ffe,0x6003,0x6003,0x7fff,0x7fff,0x6f7b,0x7497,0x7bef,0x3ffe,0x1ffc},
        {0x1c0,0x3e0,0x630,0x630,0x630,0x3e0,0x1c0,0x0,0x1c1c,0x3e3e,0x6363,0x6363,0x6363,0x3e3e,0x1c1c}   /* three rings: three notes at once */
    };
    const int k=s<23?1:s<39?2:s<53?3:4;
    (void)on;
    sg_bits(rows[role],15,15,x,y,k,c);
}
/* something switched off: struck through */
static void sg_slash(int x,int y,int r,uint16_t on)
{
    const float w=r>20?7.0f:3.0f;
    cv_linef(x-r,y-r,x+r,y+r,on==BK_LIGHT?BK_LIGHT:BK_BLACK,w+4.0f);cv_linef(x-r,y-r,x+r,y+r,on==BK_LIGHT?BK_BLACK:BK_LIGHT,w);
}
/* silent: the loudspeaker crossed out, by ChatGPT */
static void sg_silent(int x,int y,int k,uint16_t c)
{
    static const uint16_t rows[15]={0x6000,0x3080,0x1984,0xc82,0x1692,0x7b09,0x7d89,0x7ec9,0x7f69,0x7fb1,0xf9a,0x78c,0x386,0x183,0x81};
    sg_bits(rows,15,15,x,y,k,c);
}
/* what the last three upper keys do with a page, by ChatGPT: take a copy, put it down, twice as long */
static void sg_page(int i,int x,int y,uint16_t c)
{
    static const uint16_t rows[3][13]={
        {0x7f8,0x408,0x408,0x4ff,0x4ff,0x4ff,0x4ff,0x4ff,0x4ff,0x4ff,0x6ff,0xff,0xff},
        {0x70,0x70,0x272,0x3fe,0x1fc,0xf8,0x70,0x20,0x0,0x603,0x603,0x7ff,0x3fe},
        {0x0,0x7df,0x7df,0x7df,0x7df,0x7df,0x7df,0x7df,0x7df,0x7df,0x7df,0x0,0x0}
    };
    sg_bits(rows[i],11,13,x,y,1,c);
}
static void sg_trash(int x,int y,int k,uint16_t c)
{
    static const uint16_t rows[12]={0x1f0,0x1fff,0x1fff,0x0,0xffe,0xc06,0xd56,0xd56,0xd56,0xd56,0xc06,0xffe};
    sg_bits(rows,13,12,x,y,k,c);
}
/* a track's instrument */
static int sg_role_of(int t) {return t==1&&seq_bk_bass(&seq,t)?ROLE_CHORD:is_drum(t)?ROLE_KIT:role_at(t);}
static void sg_track(int t,int x,int y,uint16_t c) {sg_role(sg_role_of(t),x,y,16,c,c==BK_BLACK?TU_PINK:BK_BG);}
static void sg_bass_too(int x,int y,int along,uint16_t c,uint16_t on)   /* what a press makes of it: with the chords, or no more */
{
    sg_role(ROLE_BASS,x,y,28,c,on);
    if(along){sg_slash(x,y,14,on);return;}
    const uint16_t g=on==TU_PINK?BK_BLACK:BK_GREEN;
    cv_rect(x+3,y+5,17,15,on);cv_rect(x+5,y+11,13,4,g);cv_rect(x+10,y+6,4,14,g);
}
static void sg_sleep(int x,int y,int r)                     /* not there yet: it is asleep */
{
    tu_shroom(x,y,r,BK_EDGE,BK_MID);
    if(r<9)return;
    for(int i=0;i<(r<13?2:3);i++){                         /* (on a card: two) */
        int s=3+i*2,a=x+r+1+i*8,b=y-r-6-i*9;
        cv_linef(a,b,a+s,b,BK_MID,2.0f);cv_linef(a+s,b,a,b+s,BK_MID,2.0f);cv_linef(a,b+s,a+s,b+s,BK_MID,2.0f);
    }
}
