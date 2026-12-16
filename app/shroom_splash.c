// SPDX-License-Identifier: MPL-2.0
/* Night garden. Coordinates are absolute, clipped to one LCD strip at a time. */
enum { SPROUT_LAST = 18, NIGHT = RGB(4,5,21), PEARL = RGB(242,255,215) };
static const uint16_t garden[][6] = {
    {RGB(6,47,63), RGB(8,117,127), RGB(12,191,148), RGB(103,255,143), RGB(211,255,111), PEARL},
    {RGB(25,21,65), RGB(54,36,115), RGB(94,57,195), RGB(158,112,255), RGB(225,178,255), PEARL},
    {RGB(8,33,66), RGB(7,74,114), RGB(0,132,180), RGB(23,214,220), RGB(117,255,243), PEARL},
    {RGB(53,15,56), RGB(114,25,92), RGB(204,45,116), RGB(255,98,125), RGB(255,185,105), PEARL}
};

static void sprout(int x, int floor, int r, int color, int hero)
{
    const uint16_t *p = garden[color];
    int lip = floor - r*4/5, top = lip - r*3/4;
    if (r < 3 || floor + cv_oy < 0 || top + cv_oy >= 60) return;
    /* Curved stalk, flared foot and luminous edge. */
    for (int y = 0; y <= floor-lip; ++y) {
        int w = r/9 + 1 + y*y/(4*r);
        int a = x + y*(floor-lip-y)/r/2 - w;
        cv_rect(a, lip+y, 2*w, 1, p[1]);
        cv_rect(a+1, lip+y, w, 1, p[3]);
        cv_rect(a+1, lip+y, w/2+1, 1, p[5]);
        cv_pset(a+2*w-1, lip+y, p[3]);
    }
    /* Bell silhouette and radiating gills. */
    for (int i = -r; i <= r; ++i) {
        int u = i*i/r;
        int a = top + u/2 + u*u/(4*r);
        int b = lip - (r-u)/9;
        int c = lip + (r-u)/5;
        int h = b-a;
        cv_rect(x+i, a, 1, h+1, p[2]);
        cv_rect(x+i, a, 1, h*2/3, p[3]);
        cv_rect(x+i, a, 1, h/3+1, p[4]);
        cv_rect(x+i, b, 1, c-b+1, p[0]);
        cv_pset(x+i, c, p[2]);
        if (hero) cv_rect(x+i, a-1, 1, 2, p[4]);
        cv_pset(x+i, a, p[5]);
    }
    for (int i = -8; i <= 8; ++i) {
        int dx = i*r/9, arc = r-dx*dx/r;
        cv_line(x+dx, lip-arc/9, x+dx*3/5, lip+arc/6, p[2+(i&1)]);
    }
    for (int i = -r; i <= r; ++i)
        cv_rect(x+i, lip-(r-i*i/r)/9, 1, hero ? 3 : 1, p[5]);
    if (hero && r >= 24) {
        for (int j = 0; j < 3; ++j) {
            int a = x + (j-1)*r/2, b = top + (j == 1 ? 2 : r/6);
            cv_rect(a-2,b,5,1,PEARL);
            cv_rect(a,b-3,1,7,PEARL);
        }
    }
    if (r >= 12) {
        static const int8_t dots[][3] = {
            {-34,30,4},{-19,17,6},{-4,27,3},{8,12,4},{23,23,6},{37,33,2},{-25,33,2},{9,31,2}
        };
        for (int j = 0; j < 8; ++j) {
            int w = 1+r*dots[j][2]/60;
            int a = x+r*dots[j][0]/60, b = top+r*dots[j][1]/60;
            cv_round(a-w, b-w, 2*w+1, 2*w, w, p[5]);
        }
    }
}

static void sprout_frame(int f, int full)
{
    /* x, ground, radius, palette, first frame. Far silhouettes first. */
    static const uint8_t caps[][5] = {
        {5,110,34,1,11},{232,108,31,2,12},{38,113,22,2,12},{198,118,23,1,11},
        {2,65,21,2,13},{237,62,24,1,13},{44,77,13,1,14},{197,73,11,3,14},
        {8,170,41,2,9},{227,169,44,1,10},{53,171,33,1,8},{184,171,29,3,9},
        {26,202,36,3,10},{214,214,42,2,10},{73,200,25,2,11},{169,199,24,1,12},
        {104,205,20,1,12},{138,198,15,3,13},{5,244,43,1,13},{238,245,39,3,12},
        {49,252,38,2,14},{189,247,33,1,14},{85,251,29,3,14},{145,252,39,2,14},
        {113,247,20,1,15},{16,41,20,1,15},{236,32,17,3,15}
    };
    static const uint8_t rise[] = {3,6,10,16,24,33,43,52,59,63,61,60};
    int r = f < 12 ? rise[f] : 60;
    for (int y0 = 0; y0 < 240; y0 += 60) {
        if (!full && f && ((y0 == 0 && f < 7) || (y0 == 180 && f < 11))) continue;
        cv_begin(240, 60, NIGHT);
        cv_oy = -y0;
        /* Concentric falloff behind the cap, with a second pulse as the garden opens. */
        int glow = r + 23 + (f > 11 ? (f-11)*2 : 0);
        for (int y = y0; y < y0+60; ++y) {
            int dy = y-(167-r);
            for (int x = 0; x < 240; ++x) {
                int d = (x-120)*(x-120) + dy*dy;
                if (d >= glow*glow) continue;
                int v = 64 - 64*d/(glow*glow);
                v = v*v/64;
                if (y >= 168) v = v*clampi(180-y,0,12)/12;
                cv_pset(x, y, RGB(4+v/5, 5+2*v, 21+v));
            }
        }
        for (int j = 0; j < 70; ++j) {
            int x = (j*73+17)%239, y = 60+(j*j*17+j*31+173-f*(1+j%3))%177;
            if (y >= 177 && f < 11) continue;
            cv_pset(x, y, garden[j%3][2]);
            if ((j+f)%11 == 0) {
                cv_rect(x-2,y,5,1,PEARL);
                cv_rect(x,y-3,1,7,PEARL);
            }
        }
        for (int j = 0; j < 240; ++j) {
            int dx = j-120, y = 166 + dx*dx/1350;
            cv_rect(j,y,1,180-y,garden[0][0]);
            cv_rect(j,y,1,1+(j*37%11)/5,garden[0][j%3 ? 1 : 2]);
            if (j%7 == 0) cv_pset(j,y+5,garden[0][2]);
        }
        /* Branching threads below the soil. */
        for (int j = -4; j <= 4; ++j) {
            int a = 120+j*14, b = 120+j*25;
            cv_line(120,169,a,179,garden[0][2]);
            cv_line(a,179,b,196,garden[2][2]);
            cv_line(b,196,b-j*3,219,garden[1][2]);
            cv_line(b,196,b+13,203,garden[2][1]);
            cv_line(b+13,203,b+17,212,garden[1][1]);
        }
        for (unsigned j = 0; j < sizeof caps / sizeof caps[0]; ++j) {
            const uint8_t *a = caps[j];
            if (j == 12) sprout(120, 168, r, 0, 1);
            sprout(a[0], a[1], a[2]*clampi(f-a[4],0,3)/3, a[3], 0);
        }
        if (!y0) {
            /* Hand-cut five-column wordmark, independent of the resource flash. */
            static const uint8_t logo[][5] = {
                {38,73,73,73,50},{127,8,8,8,127},{127,9,25,41,70},
                {62,65,65,65,62},{62,65,65,65,62},{127,2,12,2,127}
            };
            for (int i = 0; i < 30; ++i)
                for (int j = 0; j < 7; ++j)
                    if (logo[i/5][i%5] & (1<<j))
                        cv_round(42+i*4+i/5*7, 9+j*4, 5, 5, 1, j<4 ? PEARL : garden[0][4]);
            text_c(120, 41, &LFONT_S, APP_VERSION, garden[2][4]);
        }
        cv_oy = 0;
        cv_blit(0,y0);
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
        sprout_frame(f, 0);
#ifndef PLAT_HOST
        while (plat_ticks24()-start < 56000u * PLAT_TICKS_PER_US) {}
#endif
    }
}
