// SPDX-License-Identifier: MPL-2.0
/* MYCEL's signs: the pictures the tutorial and every page after it share. One language for the whole instrument:
 *   a dark button with white letters is that button on the FM-1, a round knob in its colour is that knob,
 *   a hand shows what to press, a mushroom is a sound that is set, seven colours are the seven chords.
 * On the panel dark means not there, a glow means ready, bright means chosen, blinking means this one next. */
static uint16_t bk_paper = RGB(8,13,19), bk_strip = RGB(22,29,39);   /* the view's own colour, and its bars' (bk_colour) */
#define BK_BG bk_paper
#define BK_WELL RGB(22,29,39)
#define BK_INK RGB(234,242,239)
#define BK_MID RGB(163,178,188)
#define BK_EDGE RGB(60,72,84)
#define BK_RED RGB(255,72,72)
#define TU_PINK RGB(236,120,190)
#define TU_PINK_DIM RGB(92,48,82)
#define TU_CREAM RGB(255,232,206)
#define TU_BODY RGB(40,45,54)
#define TU_TRAY RGB(20,23,29)
#define TU_OFFC RGB(62,68,79)
#define TU_FREE RGB(140,152,166)
#define TU_GREEN RGB(70,220,110)
#define TU_CAP RGB(13,14,17)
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
        round_box(x + part[i][0], y + part[i][1], part[i][2], part[i][3], part[i][4], i < 2 ? BK_BG : TU_CREAM);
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
static void sg_speaker(int x,int y,int n,uint16_t c);
/* a knob from end to end: the way it stands is lit, the end to go to is big, the light runs there; two mushrooms, one for each
 * end, grow while it is heard (tu_sweep) */
static void tu_ends(int cx, int cy, const tu_hint_t *h)
{
    static const int8_t arc[11][2] = {{-5,9},{-9,5},{-10,0},{-9,-5},{-5,-9},{0,-10},{5,-9},{9,-5},{10,0},{9,5},{5,9}};
    const uint16_t cap = cap_ink[h->id - EN_K1];
    const int at = h->n * 10 / 16, goal = h->way > 0 ? 10 : 0, far = h->way > 0 ? 10 - at : at, hear = h->kind == TU_HEAR;
    const int run = at + h->way * (int)(tu_ph % (unsigned)(far + 2));
    for (int i = 0; i < 11; i++) {
        const int lead = !hear && i == run, big = i == goal;
        const int r = big ? (hear || tu_ph & 4u ? 7 : 5) : lead ? 5 : i <= at ? 3 : 2;
        tu_oval(cx + arc[i][0] * 39 / 10, cy + arc[i][1] * 39 / 10, r, r, 0, lead || big ? BK_INK : i <= at ? cap : TU_OFFC);
    }
    const int ground = cy + 38 < 120 ? cy + 38 : 120;
    for (int i = 0; i < 2; i++) {                    /* left the low end, right the high one, as on the knob */
        const int mine = i ? 1 : 3, x = 201 + 25 * i, grown = tu.leg > mine ? 16 : tu.leg == mine ? tu_heard(tu_ear()) : 0;
        cv_rect(x - 9, ground, 19, 2, tu.leg / 2 == !i ? BK_INK : TU_PINK_DIM);
        if (grown)
            tu_shroom(x, ground, 3 + grown * 9 / 16, TU_PINK, TU_CREAM);
    }
    if (hear)
        sg_speaker(214, cy - 20, 1 + (int)(tu_ph / 2u % 3u), BK_INK);
    tu_oval(cx, cy, 30, 30, 0, TU_TRAY);
    tu_oval(cx, cy, 27, 27, 0, cap);
    for (int i = 5; i < 10; i++)
        tu_oval(cx + arc[at][0] * i / 4, cy + arc[at][1] * i / 4, 2, 2, 0, TU_CAP);
}
static void tu_knob(int cx, int cy, const tu_hint_t *h)
{
    if (h->way) {
        tu_ends(cx, cy, h);
        return;
    }
    const int enc = h->id, n = h->n, of = h->of, hear = h->kind == TU_HEAR;
    static const int8_t arc[12][2] = {{0,-10},{5,-9},{9,-5},{10,0},{9,5},{5,9},{0,10},{-5,9},{-9,5},{-10,0},{-9,-5},{-5,-9}};
    const uint16_t cap = enc >= EN_K1 ? cap_ink[enc - EN_K1] : RGB(74,80,92);
    const int a = hear ? 0 : tu_ph % 12u;
    for (int i = 0; i < 12; i++) {                   /* light that runs clockwise: turn it */
        const int lead = hear ? 3 : (a + 12 - i) % 12, r = lead < 3 ? 5 - lead : 2;
        tu_oval(cx + arc[i][0] * 39 / 10, cy + arc[i][1] * 39 / 10, r, r, 0, lead < 3 ? BK_INK : TU_OFFC);
    }
    if (hear)                                        /* (it waits: listen) */
        sg_speaker(216, cy - 20, 1 + (int)(tu_ph / 2u % 3u), BK_INK);
    if (of > 1) {                                    /* and every click lets a mushroom grow, up to its line */
        const int ground = cy + 42 < 120 ? cy + 42 : 120;
        cv_rect(cx + 52, ground - 40, 36, 2, TU_OFFC);
        cv_rect(cx + 52, ground, 36, 2, TU_PINK_DIM);
        tu_shroom(cx + 70, ground, 5 + 16 * n / of, TU_PINK, TU_CREAM);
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
static void tu_keys(int cx, int k, int reach, int hand, int down)   /* the target and its neighbours, white below, black above */
{
    const int white = ordinal(WHITE_K, 16, k) >= 0;
    round_box(cx - reach, 30, 2 * reach, 78, 10, TU_TRAY);
    for (int i = 0; i < NKEYS; i++) {
        const int x = cx + (tu_key_x(i) - tu_key_x(k)) * 15, w = ordinal(WHITE_K, 16, i) >= 0, on = i == k;
        if (x - 12 < cx - reach + 2 || x + 12 > cx + reach - 2)
            continue;
        round_box(x - 11, (w ? 64 : 35) + (on && down ? 2 : 0), 22, w ? 40 : 25, 11, on ? (down ? BK_INK : TU_PINK) : TU_OFFC);
    }
    if (hand)
        tu_hand(cx, (white ? 90 : 53) + (down ? 0 : 9));
}

/* the kit's eleven sounds as drum machines and scores draw them, 13 x 13 (scale 1), the middle at x, y */
static void sg_kit(int sound, int x, int y, int scale, uint16_t c)
{
    static const uint16_t rows[NDRUM][13] = {
        {0x1f0,0x60c,0x802,0x9f2,0x1209,0x1209,0x1209,0x1209,0x9f2,0x802,0x60c,0xbfa,0x1803}, /* kick */
        {0x1001,0x802,0x60c,0x110,0xffe,0x1001,0x1fff,0x1495,0x12a5,0x1495,0x1fff,0xffe,0x0}, /* snare */
        {0x40,0x40,0xe0,0x7fc,0x1fff,0x40,0x1fff,0x7fc,0x40,0x40,0xa0,0x110,0x208}, /* hat closed */
        {0xe0,0x7fc,0x1fff,0x40,0x40,0x40,0x1fff,0x7fc,0x40,0x40,0xa0,0x110,0x208}, /* hat open */
        {0x1110,0x920,0x0,0x150,0x154,0xd54,0x5f4,0x7fc,0x3fc,0x3fc,0x1f8,0x1f8,0x0}, /* clap */
        {0x7fc,0x802,0x1001,0x1803,0x17fd,0x1001,0x1001,0x1001,0x1001,0x1001,0x802,0xffe,0x802}, /* low tom */
        {0x0,0x0,0x7fc,0x802,0x1803,0x17fd,0x1001,0x1001,0x802,0x7fc,0x0,0x0,0x0}, /* high tom */
        {0x3f8,0x404,0x60c,0x5f4,0x802,0x802,0x802,0x802,0x404,0x404,0x208,0x208,0x3f8}, /* conga */
        {0x3c,0x7e,0xff,0xff,0xff,0xfe,0x17c,0x380,0x700,0xe00,0x1c00,0x1800,0x0}, /* shaker */
        {0x1803,0x1803,0x1903,0x1a83,0x1c47,0x182b,0x1813,0x1803,0x1803,0x1fff,0x1fff,0xc06,0x0}, /* string */
        {0xe0,0xa0,0xe0,0x1f0,0x110,0x318,0x208,0x208,0x60c,0x404,0x404,0xc06,0xffe}, /* fm */
    };
    for (int r = 0; r < 13; r++)
        for (int i = 0, n; i < 13; i += n) {         /* (a run at a time) */
            for (n = 0; i + n < 13 && rows[sound][r] >> (12 - i - n) & 1; n++) { }
            if (n)
                cv_rect(x + scale * (i - 6) - scale / 2, y + scale * (r - 6) - scale / 2, scale * n, scale, c);
            else
                n = 1;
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

/* ---- the free instrument: signs about 34 wide and 26 high round x, y; v of max is the value, so the picture turns
 * with its knob */
#define BK_GREEN TU_GREEN
#define BK_DIM RGB(46,56,68)
enum { SG_TEMPO, SG_LENGTH, SG_SWING, SG_LEVEL, SG_PATTERN, SG_DIVIDE, SG_FILTER, SG_TAIL, SG_WAVE, SG_SPACE, SG_ECHO,
       SG_PAN, SG_KEY, SG_PHRASE, SG_COLOR, SG_BASS, SG_FORCE, SG_CHANCE, SG_PITCH, SG_SCALE, SG_GROOVE, SG_FX, SG_ARP, SG_NONE };
/* the seven chords of the key, one colour each (their boxes, their keys); the eighth is the first, higher */
static const uint16_t bk_degree[9]={RGB(46,56,68),RGB(255,92,92),RGB(255,160,60),RGB(255,224,80),RGB(120,220,110),
                                    RGB(80,200,220),RGB(130,140,255),RGB(220,120,230),RGB(255,150,150)};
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
    cv_linef(x,y-6*d,x,y+6*d,c,3.0f);cv_linef(x-5,y+d,x,y+6*d,c,3.0f);cv_linef(x+5,y+d,x,y+6*d,c,3.0f);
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
static void sg_button(int cx,int cy,int b,uint16_t rim)
{
    round_box(cx-18,cy-9,36,19,5,rim);
    round_box(cx-17,cy-8,34,17,4,TU_CAP);
    text_c(cx,cy-7,&FONT_XS,tu_label[b],b==B_REC?BK_RED:BK_INK);
}
static void sg_knob(int cx,int cy,int r,uint16_t cap,int v,int max)
{
    static const int8_t dir[11][2]={{-7,7},{-10,4},{-10,-1},{-9,-5},{-5,-9},{0,-10},{5,-9},{9,-5},{10,-1},{10,4},{7,7}};
    const int8_t *d=dir[clampi(v*10/(max?max:1),0,10)];
    tu_oval(cx,cy,r,r,0,TU_TRAY);tu_oval(cx,cy,r-2,r-2,0,cap);
    cv_linef(cx+d[0]*r/25.0f,cy+d[1]*r/25.0f,cx+d[0]*r/13.0f,cy+d[1]*r/13.0f,cap==BK_EDGE?BK_INK:BK_BG,2.5f);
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
    case SG_SWING:                                          /* every second ball later */
        for(int i=0;i<4;i++)tu_oval(x-15+10*i+(i&1?q/4:0),i&1?y+4:y-4,4,4,0,i&1?c:BK_MID);
        break;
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
    case SG_FORCE:tu_shroom(x,y+11,4+q/2,c,TU_CREAM);break;
    case SG_CHANCE:                                         /* a die: six eyes always, one hardly ever */
        cv_round(x-11,y-11,22,22,5,c);
        for(int i=0,n=1+q*5/16;i<n;i++)tu_oval(x-5+10*(i&1),y-6+6*(i/2),2,2,0,BK_BG);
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
/* a track's instrument */
static void sg_track(int t,int x,int y,uint16_t c)          /* 13..15 square, its middle at x, y */
{
    const int r=role_at(t);
    if(is_drum(t)){start_icon(0,x-6,y-6,c,1);return;}
    if(t==1&&seq_bk_bass(&seq,t)){start_icon(3,x-6,y-6,c,1);return;}
    if(r==ROLE_BASS)start_icon(1,x-6,y-6,c,1);
    else if(r==ROLE_LEAD)start_icon(2,x-6,y-6,c,1);
    else if(r==ROLE_CHORD)start_icon(3,x-6,y-6,c,1);
    else home_glyph(role_glyph[r],x-7,y-7,2,c);
}
static void sg_sleep(int x,int y,int r)                     /* not there yet: it is asleep */
{
    tu_shroom(x,y,r,BK_EDGE,BK_MID);
    if(r<9)return;
    for(int i=0;i<3;i++){
        int s=3+i*2,a=x+r+4+i*9,b=y-r-6-i*10;
        cv_linef(a,b,a+s,b,BK_MID,2.0f);cv_linef(a+s,b,a,b+s,BK_MID,2.0f);cv_linef(a,b+s,a+s,b+s,BK_MID,2.0f);
    }
}
