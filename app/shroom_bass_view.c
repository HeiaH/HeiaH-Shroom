// SPDX-License-Identifier: MPL-2.0
/* An overlay: the selected page, pattern and PLAY/WRITE mode stay put. */
static struct {
    uint32_t keys;
    uint8_t on, trk, pos, shape, preview, confirm, matched;
} bass;

static int bass_count(void) { return BASS_GROUP[BASS_GROUPS].first; }
static int bass_group(void)
{
    int g=0;
    while (g+1<BASS_GROUPS && bass.pos>=BASS_GROUP[g+1].first) ++g;
    return g;
}
static const preset_t *bass_pick(void) { return &PRESETS[BASS_INDEX[bass.pos]]; }

static void draw_bass(void)
{
    const int height=240-HDR_H, g=bass_group(), t=bass.trk;
    const preset_t *pr=bass_pick();
    int acid=pr->engine==EG_ACID;
    char number[12], original[NAME_LEN+1];
    memcpy(original,proj.trk[t].name,NAME_LEN);
    original[NAME_LEN]=0;
    num_s(bass_count(),s_cat(num_s(bass.pos+1,number),"/"));
    uint32_t h=hash_u(hash_tag(0x42415353u),bass.pos | bass.shape<<8 | bass.preview<<12 | bass.confirm<<16);
    h=hash_u(h,bass.keys);
    if (ui.sig[1]==h) return;
    ui.sig[1]=h;
    uint16_t accent=cap_ink[bass.preview ? 1 : 3];
    const char *value[]={BASS_GROUP[g].name,number,
        !bass.shape ? "Auto" : bass.shape==1 ? (acid ? "Fast" : "Snap") : (acid ? "Slow" : "Slide"),
        bass.preview ? "B" : "A"};
    static const char *const label[]={"TYPE","SOUND","FEEL","A / B"};
    for (int r=0;r<height;r+=CV_ROWS) {
        strip_begin(height,r,K_BG);
        home_glyph(HOME_BASS,6,5,3,accent);
        cv_text(34,2,&FONT_S,"BASS",K_TEXT);
        cv_text(95,2,&FONT_S,TRACK_NAME[t],accent);
        text_r(234,3,&FONT_XS,EG_NAME[bass.preview ? pr->engine : proj.trk[t].par[TP_ENGINE]%NENGINE],K_DIM);
        cv_round(4,32,232,42,6,K_PANEL);
        text_fit(12,36,&FONT_L,bass.preview ? pr->name : original[0] ? original : "Original",213,accent);
        /* Show B even while listening to A. */
        cv_text(7,77,&FONT_XS,bass.preview ? "A" : "B",K_DIM);
        text_fit(30,77,&FONT_XS,bass.preview ? (original[0] ? original : "Original") : pr->name,205,K_TEXT);
        for (int j=0;j<16;j++) {
            int k=WHITE_K[j];
            cv_round(1+j*15,101,13,21,2,bass.keys>>k&1u ? accent : K_DIM);
            if (j && k-WHITE_K[j-1]==2)
                cv_rect(j*15-4,101,8,12,bass.keys>>(k-1)&1u ? accent : CAP_BLACK);
        }
        for (int i=0;i<4;i++) {
            int x=60*i;
            cv_round(x+1,127,58,49,4,cap_well[i]);
            cv_rect(x+5,128,50,3,cap_ink[i]);
            text_c(x+30,133,&LFONT_XS,label[i],cap_ink[i]);
            text_c(x+30,152,&LFONT_XS,value[i],K_TEXT);
        }
        text_c(120,181,&FONT_XS,bass.keys ? "Release keys" : bass.confirm ? "Edited! SEL again" :
            bass.preview ? "SEL set   HOME back" : "K2 try   HOME back",accent);
        cv_blit(0,(uint32_t)(HDR_H+r));
    }
}
