// SPDX-License-Identifier: MPL-2.0
/* HOME on the FM-1. The first 12 indices are the physical panel, then
 * the first four white keys. Keep the same geometry in both font sizes. */
enum { HOME_BACK = 12, HOME_HARMONY, HOME_BAND, HOME_BASS, HOME_OPEN_MS = 180, HOME_PIN_MS = 650 };
#define HOME_BIT (1u << B_HOME)
static const uint8_t home_order[] = {
    B_FX, B_SEL, B_ENV, B_LFO, B_EDIT, B_GLO, B_ARP, B_SEQ, HOME_BACK, HOME_HARMONY, HOME_BAND, HOME_BASS
};
static const char *const home_name[] = {
    "Throws","Pitch","Voice","LFO","Sound","Route","Close","Spore","Chord","Feel","Redo","Undo",
    "Back","Harmony","Band","Role"
};
static const char *const home_label[] = {
    "FX","SEL","ENV","LFO","EDIT","GLO","HOME","SAVE","ARP","SEQ","PLAY","REC","W1","W2","W3","W4"
};
typedef struct {
    uint8_t dest, trk, inst, page, live, write, sound, bar, want, cut, hold, from;
    int8_t oct;
    uint8_t list, sub, row, top, kind, id;
} home_pos_t;
static struct {
    home_pos_t trail[4];
    uint32_t buttons, keys, body, hash;
    uint8_t depth, used, pinned, focus, beat, start, armed;
} home;

static int home_instrument(void) { return mod_sel() ? ui.last_inst % NTRK : inst_trk(); }
static int home_ready(void)
{
#if LOOM_CARD
    if (cfb.on) return 0;
#endif
    return !ui.ask && !(lst.open && lst.bt) && !ui.chordmode && !recording() && !learn.track && !live.armed;
}
static int home_show(void)
{
    return home.pinned || (!home.used && ui.btn == HOME_BIT && home_ready() &&
                          plat_ms() - ui.btn_t[B_HOME] >= HOME_OPEN_MS);
}
static int home_blocked(int i, int t)
{
    if (i == HOME_BASS)
        return t>=NTRK || is_midi(t) || proj.trk[t].par[TP_ENGINE]==EG_SLICE;
    if (i == HOME_BACK) return !home.depth;
    if (i == B_ARP) return is_drum(t) || pl_type(t) > PL_STRUM;
    if (i==B_SAVE && (lst.open || ui.keys)) return 1;
    if (home.pinned && (i == B_SAVE || i == B_REC)) return 1;
    return (i == B_SAVE || i == B_LFO || i == B_ENV) && is_midi(t);
}
static void home_glyph(int i, int x, int y, int size, uint16_t ink)
{
    static const uint8_t icon[16][7] = {
        {0,6,6,22,22,86,87}, {8,28,42,8,42,28,8}, {127,85,85,85,127,73,127},
        {0,32,80,73,5,2,0}, {8,26,57,121,57,26,8}, {8,8,62,34,34,119,34},
        {8,28,62,127,54,54,54}, {8,42,28,127,28,42,8}, {28,28,0,28,0,28,28},
        {8,8,8,16,36,74,4}, {0,4,2,127,2,4,0}, {0,16,32,127,32,16,0},
        {0,16,32,126,33,17,14}, {3,24,99,24,99,24,96}, {21,0,21,0,21,0,127}, {60,66,99,66,13,16,32}
    };
    static const uint8_t lock[7] = {28,34,34,127,119,119,127};
    static const uint8_t transport[7] = {64,96,116,124,116,96,64};
    const uint8_t *rows = i<0 ? lock : (i==B_PLAY && home.pinned ? transport : icon[i]);
    for (int r=0; r<7; ++r)
        for (int c=0; c<7; ++c)
            if (rows[r] & (64>>c)) cv_rect(x+c*size,y+r*size,size,size,ink);
}
/* HOME + upper key selects a track by number, independent of its role. */
static uint32_t home_tracks(void)
{
    if (ui.rec_armed || ui.keys) return 0;
    uint32_t mask=0;
    for (int t=0; t<NTRK; ++t) mask |= 1u<<BLACK_K[t];
    return mask;
}
#include "shroom_edit.c"
static void draw_home_map(void)
{
    int height=240-HDR_H, t=home_instrument(), active=home.pinned ? home_order[home.focus] : B_HOME;
    uint32_t age=plat_ms()-ui.btn_t[B_HOME];
    int fill=home.pinned || age>=HOME_PIN_MS ? 116 : (int)(age-HOME_OPEN_MS)*116/(HOME_PIN_MS-HOME_OPEN_MS);
    unsigned upper=home_tracks(), edits=quick_lights(), blocked=0;
    for (int i=0; i<=HOME_BASS; ++i)
        if (home_blocked(i,t)) blocked |= 1u<<i;
    uint32_t body=hash_u(hash_tag(0x484f4d45u+height),blocked | (unsigned)active<<16 |
                     (unsigned)home.depth<<27 | (unsigned)home.pinned<<30 | (unsigned)!!upper<<31);
    body=hash_u(body,edits);
    /* The hold animation only changes the first strip. */
    uint32_t h=hash_u(body,home.pinned ? home.beat : fill);
    if (ui.sig[1]==h) return;
    int progress=home.body==body && ui.sig[1]==home.hash;
    home.body=body;
    home.hash=h;
    ui.sig[1]=h;
    ui.sig[2]=ui.sig[3]=ui.sig[4]=ui.sig[5]=0;
    uint16_t blue=cap_ink[0], mint=cap_ink[1], gold=cap_ink[2];
    for (int r0=0; r0<height; r0+=CV_ROWS) {
        strip_begin(height,r0,K_BG);
        if (home.pinned) {
            home_glyph(active,7,3,3,mint);
            text_fit(36,1,&FONT_S,home_name[active],144,K_TEXT);
            text_c(211,2,&FONT_S,home_label[active],mint);
        } else {
            text_c(120,1,&FONT_S,fill==116 ? "Release HOME" : "Hold HOME",gold);
        }
        cv_rect(4,26,232,3,K_LINE);
        if (home.pinned) {
            /* Four equal parts of the bar, in phase with the physical search light. */
            for (int i=0; i<4; ++i)
                cv_rect(4+i*58,26,56,3,home.beat==3-i ? mint : cap_well[1]);
        } else if (fill) cv_rect(120-fill,26,2*fill,3,gold);
        for (int i=0; i<=HOME_BASS; ++i) {
            int white=i>=HOME_BACK;
            int x=white ? (i-HOME_BACK)*60+2 : i%6*40+2;
            int y=white ? 120 : 34+i/6*43, w=white ? 56 : 36;
            int off=(blocked>>i)&1, on=i==active;
            uint16_t color=on ? mint : off ? K_DIM : white ? gold : blue;
            cv_round(x,y,w,40,5,on ? mint : off ? CAP_BLACK : K_PANEL);
            home_glyph(off ? -1 : i,x+(w-14)/2,y+4,2,on ? CAP_BLACK : color);
            text_c(x+w/2,y+19,&LFONT_XS,home_label[i],on ? CAP_BLACK : color);
        }
        for (int i=0; i<16; i++) {
            int on=i+HOME_BACK==active;
            cv_round(1+i*15,164,13,16,2,on ? mint : (edits>>WHITE_K[i])&1u ? cap_ink[3] : i<4 && !(blocked>>(i+HOME_BACK)&1) ? gold : K_LINE);
            if (i && WHITE_K[i]-WHITE_K[i-1]==2) {
                cv_rect(i*15-5,164,10,11,CAP_BLACK);
                if (edits & (1u<<(WHITE_K[i]-1))) cv_rect(i*15-3,164,6,9,mint);
                if (upper & (1u<<(WHITE_K[i]-1))) cv_rect(i*15-3,164,6,9,blue);
            }
        }
        for (int i=0; i<home.depth; ++i) cv_rect(11+10*i,155,7,2,active==HOME_BACK ? CAP_BLACK : gold);
        if (edits) {
            static const char *const labels[]={"B9 COPY","B10 PASTE","B11 DUP","W5 CLR"};
            for (int j=0;j<4;j++) {
                int bit=j==3 ? WHITE_K[4] : BLACK_K[8+j];
                if (edits & (1u<<bit)) text_c(30+60*j,184,&LFONT_XS,labels[j],cap_ink[j]);
            }
        } else text_c(120,184,&FONT_XS,upper ? "B1-B8  >  T1-T8" : "TAP KEY",K_TEXT);
        cv_blit(0,(uint32_t)(HDR_H+r0));
        if (progress) break;
    }
}
