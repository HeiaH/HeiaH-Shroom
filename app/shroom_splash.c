// SPDX-License-Identifier: MPL-2.0
/* Ringflug. Coordinates are absolute, clipped to one LCD strip at a time. */
enum { SPROUT_LAST = 36, NIGHT = RGB(4, 5, 21), PEARL = RGB(242, 255, 215) };
static const uint16_t garden[][6] = {
    {RGB(6, 47, 63), RGB(8, 117, 127), RGB(12, 191, 148), RGB(103, 255, 143), RGB(211, 255, 111), PEARL},
    {RGB(25, 21, 65), RGB(54, 36, 115), RGB(94, 57, 195), RGB(158, 112, 255), RGB(225, 178, 255), PEARL},
    {RGB(8, 33, 66), RGB(7, 74, 114), RGB(0, 132, 180), RGB(23, 214, 220), RGB(117, 255, 243), PEARL},
    {RGB(53, 15, 56), RGB(114, 25, 92), RGB(204, 45, 116), RGB(255, 98, 125), RGB(255, 185, 105), PEARL}};

/* Root positions and emergence times are fixed. The camera rises from the
 * rf_front rf_mushroom, tilts and moves its aim into the clearing. +Y is up. */
typedef struct {
    float x, y, z;
} rf_Point;
typedef struct {
    int x, y;
} rf_Pix;
typedef struct {
    int8_t x, z;
    uint8_t r, h, col, day;
} rf_Seed;
static const rf_Seed rf_grove[] = {
    {0, 78, 29, 28, 0, 0},     {34, 81, 14, 18, 2, 16},   {53, 61, 18, 22, 1, 20},   {68, 39, 10, 14, 3, 24},
    {78, 17, 19, 21, 0, 28},   {87, -10, 13, 16, 1, 36},  {68, -32, 17, 21, 2, 40},  {64, -56, 12, 17, 0, 43},
    {40, -70, 21, 23, 3, 45},  {14, -83, 11, 16, 1, 51},  {-8, -77, 16, 19, 0, 55},  {-36, -78, 15, 21, 2, 50},
    {-57, -58, 19, 24, 1, 45}, {-78, -35, 12, 14, 3, 39}, {-77, -13, 17, 17, 2, 34}, {-84, 12, 12, 16, 0, 29},
    {-65, 35, 19, 25, 1, 22},  {-51, 60, 13, 14, 2, 19},  {-31, 75, 14, 18, 3, 14},  {25, 64, 7, 9, 3, 26},
    {47, 91, 8, 10, 1, 30},    {55, 43, 7, 9, 0, 36},     {85, 43, 8, 10, 2, 42},    {69, -7, 8, 11, 3, 48},
    {90, -30, 6, 9, 3, 53},    {54, -38, 6, 8, 1, 55},    {23, -63, 8, 10, 2, 58},   {-23, -66, 6, 9, 3, 55},
    {-23, -90, 7, 9, 1, 49},   {-54, -83, 5, 7, 0, 52},   {-87, -51, 7, 10, 0, 53},  {-61, -29, 6, 10, 0, 47},
    {-91, -2, 7, 8, 1, 37},    {-65, 12, 6, 8, 3, 34},    {-86, 27, 6, 8, 2, 44},    {-72, 52, 8, 10, 3, 32},
    {-36, 58, 6, 8, 0, 26},    {-22, 94, 7, 9, 2, 28},    {17, 104, 8, 11, 1, 28}};
#define RF_SEEDS ((int)(sizeof rf_grove / sizeof rf_grove[0]))
#define RF_PI 3.14159265f
static struct {
    float co, si, c, s, dist, aim, alt, phase, camY;
    int falloff, band;
    uint8_t order[RF_SEEDS];
    float dep[RF_SEEDS];
} rf_cam;
static float rf_sat(float x)
{
    return x < 0 ? 0 : x > 1 ? 1 : x;
}
static float rf_ease(float a, float b, float x)
{
    x = rf_sat((x - a) / (b - a));
    return x * x * (3 - 2 * x);
}
static float rf_sine(float x)
{
    while (x > RF_PI)
        x -= 2 * RF_PI;
    while (x < -RF_PI)
        x += 2 * RF_PI;
    if (x > 1.5707963f)
        x = RF_PI - x;
    if (x < -1.5707963f)
        x = -RF_PI - x;
    float q = x * x;
    return x * (1 + q * (-0.16666656f + q * (.00833216f + q * (-.00019809f + q * .000002607f))));
}
static float rf_cosine(float x)
{
    return rf_sine(x + 1.5707963f);
}
static float rf_depth(rf_Point p)
{
    return rf_cam.dist - (p.y - rf_cam.alt) * rf_cam.s -
           (p.x * rf_cam.si + (p.z - rf_cam.aim) * rf_cam.co) * rf_cam.c;
}
static rf_Pix rf_project(rf_Point p)
{
    float x = p.x * rf_cam.co - (p.z - rf_cam.aim) * rf_cam.si;
    float z = p.x * rf_cam.si + (p.z - rf_cam.aim) * rf_cam.co;
    float y = (p.y - rf_cam.alt) * rf_cam.c - z * rf_cam.s;
    float sz = 174 / rf_depth(p);
    return (rf_Pix){(int)(120.5f + sz * x), (int)(120.5f - sz * y)};
}
static uint16_t rf_blend565(int a, int b, int w)
{
    w = clampi(w, 0, 256);
    return (uint16_t)((((a & 0xf800) * (256 - w) + (b & 0xf800) * w) >> 8 & 0xf800) |
                      (((a & 31) * (256 - w) + (b & 31) * w) >> 8) |
                      (((a & 2016) * (256 - w) + (b & 2016) * w) >> 8 & 2016));
}
static uint16_t rf_ink(int col, int step)
{
    int j = clampi(step, 0, 1279);
    return rf_blend565(NIGHT, rf_blend565(garden[col][j >> 8], garden[col][(j >> 8) + 1], j & 255),
                       rf_cam.falloff);
}
static int rf_sq(int a)
{
    return a * a;
}
static void rf_light(rf_Pix p, int radius, uint16_t color, int strength)
{
    if (radius < 2 || strength < 1)
        return;
    int q = radius * radius;
    int x0 = clampi(p.x - radius, 0, 240), x1 = clampi(p.x + radius, 0, 240);
    int y0 = clampi(p.y - radius, rf_cam.band, rf_cam.band + 60),
        y1 = clampi(p.y + radius, rf_cam.band, rf_cam.band + 60);
    for (int y = y0; y < y1; y++) {
        int r = q - rf_sq(y - p.y);
        for (int x = x0; x < x1; x++) {
            int b = r - rf_sq(x - p.x);
            if (b > 0) {
                int a = b * 256 / q;
                cv_blend(x, y, color, a * a * strength >> 16);
            }
        }
    }
}
static void rf_sparkle(rf_Pix p, int n, uint16_t k)
{
    cv_rect(p.x - n, p.y, 2 * n + 1, 1, k);
    cv_rect(p.x, p.y - n, 1, n * 2 + 1, k);
}
static void rf_stroke(rf_Point a, rf_Point b, uint16_t c)
{
    rf_Pix p = rf_project(a), q = rf_project(b);
    if ((p.y < rf_cam.band && q.y < rf_cam.band) || (p.y >= rf_cam.band + 60 && q.y >= rf_cam.band + 60))
        return;
    cv_line(p.x, p.y, q.x, q.y, c);
}
static unsigned rf_rng(unsigned *k)
{
    *k = *k * 1664525u + 1013904223u;
    return *k >> 16;
}
static rf_Point rf_basepoint(int i)
{
    return (rf_Point){rf_grove[i].x, 0, rf_grove[i].z};
}
static float rf_scaleof(int i)
{
    float a = rf_grove[i].day * .01f;
    if (i && rf_cam.phase <= a)
        return 0;
    float t = rf_sat((rf_cam.phase - a) / (i ? .225f : .285f));
    return (.105f + .895f * t * t * (3 - 2 * t) + .08f * rf_ease(.38f, .8f, t) * (1 - rf_ease(.8f, 1, t)));
}
// The only projection-specific rasterizer. A convex, projected 3D contour
// becomes spans within the current 60-line band. No depth or texture buffer.
static int16_t rf_edges[60][2];
static void rf_edge(rf_Pix a, rf_Pix b)
{
    if (a.y > b.y) {
        rf_Pix t = a;
        a = b;
        b = t;
    }
    if (a.y == b.y)
        return;
    int m = clampi(a.y - rf_cam.band, 0, 60), n = clampi(b.y - rf_cam.band, 0, 60);
    if (m >= n)
        return;
    int dx = 1024 * (b.x - a.x) / (b.y - a.y), x = a.x * 1024 + dx * (rf_cam.band + m - a.y) + 512;
    for (int y = m; y < n; y++, x += dx) {
        int px = x >> 10;
        if (rf_edges[y][0] > px)
            rf_edges[y][0] = px;
        if (rf_edges[y][1] < px)
            rf_edges[y][1] = px;
    }
}
static void rf_polygon(rf_Pix *pts, int count, uint16_t c)
{
    int top = 60, end = 0;
    for (int i = 0; i < count; i++) {
        int y = pts[i].y - rf_cam.band;
        if (top > y)
            top = y;
        if (end < y)
            end = y;
    }
    if (top < 0)
        top = 0;
    if (end > 60)
        end = 60;
    if (top >= end)
        return;
    for (int y = top; y < end; y++) {
        rf_edges[y][0] = 30000;
        rf_edges[y][1] = -30000;
    }
    for (int i = 0; i < count; i++)
        rf_edge(pts[i], pts[i ? i - 1 : count - 1]);
    for (int y = top; y < end; y++)
        if (rf_edges[y][1] >= rf_edges[y][0])
            cv_rect(rf_edges[y][0], rf_cam.band + y, rf_edges[y][1] - rf_edges[y][0] + 1, 1, c);
}
static float rf_side[32], rf_front[32];
static rf_Point rf_rim(rf_Point p, float radius, int j)
{
    return (rf_Point){p.x + radius * rf_side[j], p.y, p.z + radius * rf_front[j]};
}
static void rf_disc(rf_Point p, float r, int step, uint16_t c)
{
    rf_Pix pts[16];
    int n = 0;
    for (int j = 0; j < 32; j += step)
        pts[n++] = rf_project(rf_rim(p, r, j));
    rf_polygon(pts, n, c);
}
static void rf_stem(rf_Point b, rf_Point lip, float r, int col)
{
    // Curved, tapered silhouette projected in the camera's horizontal plane.
    for (int layer = 0; layer < 4; layer++) {
        float shift = layer == 0 ? 0 : layer == 1 ? -.026f : layer == 2 ? -.041f : -.094f;
        float width = layer == 0 ? .175f : layer == 1 ? .14f : layer == 2 ? .102f : .026f;
        rf_Pix pts[14];
        for (int j = 0; j <= 6; j++) {
            float u = j / 6.f;
            rf_Point p = {b.x + u * (lip.x - b.x) + r * .36f * u * (1 - u), b.y + u * lip.y,
                          b.z + u * (lip.z - b.z)};
            float w = width * (.75f + .75f * (1 - u) * (1 - u) + u * u * u * .38f);
            for (int k = 0; k < 2; k++) {
                float t = (shift + (k ? 1 : -1) * w) * r;
                pts[k ? 13 - j : j] = rf_project((rf_Point){p.x + rf_cam.co * t, p.y, p.z - rf_cam.si * t});
            }
        }
        rf_polygon(pts, 14, rf_ink(col, layer == 0 ? 180 : layer == 1 ? 470 : layer == 2 ? 745 : 1220));
    }
}
static void rf_mushroom(int i)
{
    const rf_Seed *seed = &rf_grove[i];
    rf_Point root = rf_basepoint(i);
    float s = rf_scaleof(i);
    float r = seed->r * s;
    if (r < .7f)
        return;
    rf_Point cap = {root.x + ((i % 5) - 2) * .049f * r, seed->h * s, root.z + ((i % 3) - 1) * .045f * r};
    rf_Pix center = rf_project(cap), foot = rf_project(root);
    float z = rf_depth(cap), px = r * 174 / z;
    int range = (int)(2.05f * px + 4);
    if ((center.y + range < rf_cam.band && foot.y + 4 < rf_cam.band) ||
        (center.y - range > rf_cam.band + 60 && foot.y > rf_cam.band + 60) || center.x + range < 0 ||
        center.x - range >= 240)
        return;
    int col = seed->col;
    rf_cam.falloff =
        clampi(255 - (int)((z - rf_cam.dist) * 2.1f * (1 - rf_ease(.46f, .90f, rf_cam.phase))), 50, 256);
    /* 16 or 8 vertices per rim, including the underside discs. */
    int step = px > 10 ? 2 : 4;
    if (!i) {
        rf_Point a = cap;
        a.y += r * .28f;
        rf_light(rf_project(a), (int)(px * 1.98f), garden[col][2], 175 * rf_cam.falloff / 256);
    }
    rf_stem(root, cap, r, col);
    // Stacked rings of a bell, with a continuous silhouette between levels.
    /* Adjacent faces share corners. Project each vertex only once per strip. */
    rf_Pix rims[2][16];
    int layers = i ? 5 : 10;
    float height = r * (.79f + .055f * ((i * 13 % 5) - 2));
    for (int k = 0; k < layers; k++) {
        float a = (float)k / layers;
        float rad = r * (1 - a * a);
        float h = height * (1 - (1 - a * a) * (1 - a * a));
        rf_Point p = {cap.x - .075f * r * a, h + cap.y, cap.z - .048f * r * a};
        int tone = (int)(310 + 635 * a);
        rf_Pix *curr = rims[k & 1], *prev = rims[1 - (k & 1)];
        int count = 32 / step;
        for (int j = 0; j < count; j++)
            curr[j] = rf_project(rf_rim(p, rad, j * step));
        if (k) {
            float v = (float)(k - 1) / layers;
            for (int j = 0; j < count; j++) {
                int next = j + 1 == count ? 0 : j + 1;
                rf_Pix quad[4] = {prev[j], prev[next], curr[next], curr[j]};
                int w = (int)((-148 * rf_side[j * step] - 75 * rf_front[j * step]) * (1 - v * v));
                rf_polygon(quad, 4, rf_ink(col, tone + w));
            }
        }
        if (k == layers - 1)
            rf_polygon(curr, count, rf_ink(col, tone + 26));
    }
    // Uneven ivory spots follow local tangents as the camera passes the crown.
    static const int8_t spots[][3] = {{-58, 31, 11}, {-31, 63, 15}, {8, 37, 10},   {38, 54, 13},  {65, 12, 9},
                                      {-23, 5, 17},  {16, -20, 11}, {-59, -22, 9}, {-18, -62, 9}, {50, -47, 10},
                                      {30, 77, 5},   {-50, 58, 5},  {0, 78, 7},    {-74, 0, 5},   {-43, -45, 5}};
    float sn = rf_front[(i * 7) & 31], cs = rf_side[(i * 7) & 31];
    for (int k = 0; k < (i ? 7 : 15); k++) {
        float u = (spots[k][0] * cs - spots[k][1] * sn) * .01f, v = (spots[k][0] * sn + spots[k][1] * cs) * .01f;
        if (!i) {
            u = spots[k][0] * .01f;
            v = spots[k][1] * .01f;
        }
        float y = 1 - u * u - v * v;
        rf_Point o = {cap.x + r * (u - .06f * y), cap.y + height * y, cap.z + r * (v - .04f * y)};
        if (rf_cam.camY - o.y +
                (2 * height / r) * (u * (rf_cam.si * rf_cam.dist * rf_cam.c - o.x) +
                                    v * (rf_cam.aim + rf_cam.co * rf_cam.dist * rf_cam.c - o.z)) <
            0)
            continue;
        rf_Pix pts[8];
        for (int j = 0; j < 8; j++) {
            float a = rf_side[j * 4] * spots[k][2] * .008f, b = rf_front[j * 4] * spots[k][2] * .008f;
            pts[j] = rf_project((rf_Point){o.x + a * r, o.y - height * 2 * (a * u + b * v), o.z + b * r});
        }
        rf_polygon(pts, 8, rf_ink(col, k % 3 ? 1260 : 1160));
    }
    // The underside is visible only from below the rim plane.
    if (rf_cam.camY < cap.y) {
        rf_disc(cap, r, step, rf_ink(col, 90));
        for (int j = 0; j < 32; j += step)
            rf_stroke(rf_rim(cap, r * .13f, j), rf_rim(cap, r * .94f, j),
                      rf_ink(col, 438 + ((j / step) & 1) * 190));
        rf_disc(cap, r * .18f, step, rf_ink(col, 760));
    }
    for (int j = 0; j < 32; j += step) {
        int j2 = (j + step) & 31;
        if (rf_cam.camY < cap.y || rf_cam.si * rf_side[j] + rf_cam.co * rf_front[j] > 0)
            rf_stroke(rf_rim(cap, r, j), rf_rim(cap, r, j2), rf_ink(col, 1030));
    }
    if (!i) {
        rf_Point a = {cap.x - r * .26f, cap.y + height * .81f, cap.z + r * .35f};
        rf_sparkle(rf_project(a), (int)(px * .061f), PEARL);
    }
}
static void rf_meadow(void)
{

    for (int i = 0; i < RF_SEEDS; i++) {
        rf_Point b = rf_basepoint(i);
        float s = rf_scaleof(i);
        if (s < .1f)
            continue;
        float rad = rf_grove[i].r * s;
        int col = rf_grove[i].col;

        rf_disc(b, rad * .36f, 4, NIGHT);
        unsigned st = i * 349 + 47;
        for (int j = 0; j < 4; j++) {
            int d = rf_rng(&st) & 31;
            float v = (rf_rng(&st) % 85 + 35) * .01f * rad;
            rf_Point a = rf_rim(b, v * .32f, d);
            rf_Point c = rf_rim(b, v * .69f, (d + 2) & 31), e = rf_rim(b, v, d);
            e.y = rad * (.05f + .18f * (j % 3));
            rf_stroke(a, c, garden[0][0]);
            rf_stroke(c, e, garden[col][j % 3]);
            if (j % 2)
                cv_pset(rf_project(e).x, rf_project(e).y, garden[col][3]);
        }
    }
}
static void rf_spores(int near)
{
    unsigned k = 436;
    for (int j = 0; j < 90; j++) {
        float x = (int)(rf_rng(&k) % 310) - 155, z = (int)(rf_rng(&k) % 284) - 180;
        float y = (int)(rf_rng(&k) % 80) + rf_cam.phase * (j % 19 + 11);
        int color = rf_rng(&k) % 4;
        if (near != (j % 5 == 0))
            continue;
        rf_Point pt = {x + 4 * rf_sine(rf_cam.phase * 6 + j % 9), y, z};
        if (rf_depth(pt) < 34)
            continue;
        rf_Pix p = rf_project(pt);
        if ((rf_cam.phase > .78f && rf_sq(p.x - 120) + rf_sq(p.y - 120) < 3000) || p.x < 0 || p.x >= 240)
            continue;
        int c = (int)(135 + 118 * rf_sine(rf_cam.phase * 11 + j % 34));

        if (near && c > 152) {
            rf_sparkle(p, c > 220 ? 2 : 1, garden[color][4]);
        } else if (!near)
            cv_pset(p.x, p.y, rf_blend565(NIGHT, garden[color][3], c));
    }
}
static void rf_wordmark(void)
{
    static const uint8_t logo[][5] = {{38, 73, 73, 73, 50}, {127, 8, 8, 8, 127},  {127, 9, 25, 41, 70},
                                      {62, 65, 65, 65, 62}, {62, 65, 65, 65, 62}, {127, 2, 12, 2, 127}};
    for (int i = 0; i < 30; i++) {
        int x = 68 + i * 3 + i / 5 * 3;
        float a = rf_ease(.775f + i * .003f, .90f + i * .003f, rf_cam.phase);
        for (int j = 0; j < 7; j++)
            if (a > 0 && (logo[i / 5][i % 5] & (1 << j))) {
                int y = 108 + 3 * j + (int)(7 * (1 - a));
                cv_rect(x, y + 2, 3, 3, rf_blend565(NIGHT, garden[0][1], (int)(a * 216)));
                cv_rect(x, y, 3, 3, rf_blend565(NIGHT, j > 4 ? garden[0][4] : PEARL, (int)(a * 256)));
            }
    }
    static const uint16_t knobs[4] = {RGB(144, 201, 255), RGB(103, 255, 179), RGB(255, 205, 39),
                                      RGB(255, 96, 15)};
    for (int i = 0; i < 4; i++)
        if (rf_cam.phase > .894f + .026f * i)
            rf_sparkle((rf_Pix){102 + i * 12, 139}, 2, knobs[i]);
}
static void sprout_frame(int f)
{
    float t = rf_cam.phase = (float)f / SPROUT_LAST;
    float pitch = -.070f + 1.6407963f * rf_ease(.247f, .868f, t);
    float pan = -.083f + (.083f + 32 * RF_PI / 180) * rf_ease(.18f, .95f, t);
    rf_cam.c = rf_cosine(pitch);
    rf_cam.s = rf_sine(pitch);
    rf_cam.si = rf_sine(pan);
    rf_cam.co = rf_cosine(pan);
    rf_cam.alt = 15 + 7 * rf_ease(0, .31f, t) - 10 * rf_ease(.47f, .89f, t);
    rf_cam.aim = 78 * (1 - rf_ease(.34f, .90f, t));
    rf_cam.dist = 69 - 5 * rf_ease(.19f, .37f, t) + 128 * rf_ease(.39f, .91f, t);

    rf_cam.camY = rf_cam.alt + rf_cam.s * rf_cam.dist;
    for (int j = 0; j < 32; j++) {
        rf_side[j] = rf_sine(2 * RF_PI * j / 32);
        rf_front[j] = rf_cosine(2 * RF_PI * j / 32);
    }
    for (int i = 0; i < RF_SEEDS; i++) {
        rf_Point p = rf_basepoint(i);
        p.y = rf_grove[i].h * rf_scaleof(i);
        rf_cam.dep[i] = rf_depth(p);
        int j = i;
        while (j && rf_cam.dep[rf_cam.order[j - 1]] < rf_cam.dep[i]) {
            rf_cam.order[j] = rf_cam.order[j - 1];
            j--;
        }
        rf_cam.order[j] = i;
    }
    for (rf_cam.band = 0; rf_cam.band < 240; rf_cam.band += 60) {
        cv_begin(240, 60, NIGHT);
        cv_oy = -rf_cam.band;
        rf_meadow();
        rf_spores(0);
        for (int i = 0; i < RF_SEEDS; i++)
            rf_mushroom(rf_cam.order[i]);
        rf_spores(1);
        if (t > .77f)
            rf_wordmark();
        if (f >= SPROUT_LAST - 3 && rf_cam.band == 60)
            text_c(120, 88, &LFONT_S, APP_VERSION, garden[2][4]);
        cv_oy = 0;
        cv_blit(0, rf_cam.band);
    }
}

void app_splash(void)
{
    res_load();
    for (int f = 0; f <= SPROUT_LAST; ++f) {
#ifndef PLAT_HOST
        fm1_wdt_feed();
        uint32_t start = plat_ticks24();
#endif
        sprout_frame(f);
#ifndef PLAT_HOST
        /* Leave the version visible before the regular screen takes over. */
        while (plat_ticks24() - start < 44000u * PLAT_TICKS_PER_US) {
        }
        if (f == SPROUT_LAST)
            for (int hold = 0; hold < 5; hold++) {
                fm1_wdt_feed();
                start = plat_ticks24();
                while (plat_ticks24() - start < 50000u * PLAT_TICKS_PER_US) {
                }
            }
#endif
    }
}
