// SPDX-License-Identifier: MPL-2.0
static void harmony_name(char *text, uint8_t v)
{
    s_cat(s_cat(text,NOTE_NAME[v & 15]),hm_suffix[v >> 4]);
}
static __attribute__((noinline)) void draw_harmony(void)
{
    harmony_init();
    hm_block_t b = harmony.edit;
    hm_state_t *h = &seq.hm;
    const hm_move_t *m = &hm_moves[b.move];
    unsigned playing_slot = h->slot, pos = h->pos, mode = h->active, request = h->request;
    unsigned voice = h->out, chord = h->chord;
    uint32_t hash = hash_u(hash_tag(0x48434d31u),b.move | b.root<<8 | b.time<<12 | b.color<<16);
    hash = hash_u(hash,proj.harmony.count | harmony.selected<<4 | voice<<8 | playing_slot<<12 | pos<<16);
    hash = hash_u(hash,mode | request<<4 | chord<<8 | harmony.audition<<16);
    for (int i=0;i<proj.harmony.count;i++)
        hash = hash_u(hash,proj.harmony.block[i].root | proj.harmony.block[i].move<<8);
    if (!begin_main(hash)) return;
    char t[40];
    const char *status = request == HM_CHAIN ? "Cue chain" : request == HM_MOVE ? "Cue move" :
        mode == HM_CHAIN ? "Chain" : mode == HM_MOVE ? "Loop" : mode == HM_PREVIEW ? "Hear" : "Ready";
    char *end=s_cat(s_cat(s_cat(t,NOTE_NAME[b.root]),m->minor?"m  ":"  "),status);
    if (mode==HM_CHAIN && !request) num_s(playing_slot+1,s_cat(end," "));
    if (mode && !request) {
        char n[16];
        harmony_name(n,(uint8_t)chord);
        s_cat(s_cat(t+s_len(t),"  "),n);
    }
    text_fit(4,0,&FONT_B,t,183,cap_ink[1]);
    s_cat(s_cat(t,"Out "),LINK_NAME[voice]);
    text_c(211,1,&FONT_XS,t,cap_ink[0]);
    /* Preview the editable move even while a different one is playing. */
    int base = 0;
    if (m->count>4 && mode==HM_MOVE && pos<m->count) base = (int)pos/4*4;
    int count = m->count > 4 ? 4 : m->count;
    for (int i=0;i<count;i++) {
        uint8_t v = hm_chord(b,base+i);
        int x=240*i/count, width=240/count;
        int on = mode && v==chord && (mode!=HM_MOVE || pos==(unsigned)(base+i));
        cv_round(x+1,21,width-3,21,4,on?cap_ink[2]:K_PANEL);
        harmony_name(t,v);
        text_fit(x+4,LARGE ? 22 : 24,&FONT_XS,t,width-8,on?CAP_BLACK:K_TEXT);
    }
    int y = LARGE ? 44 : 52;
    for (int i=0;i<HM_SLOTS;i++) {
        int x=30*i+1, used=i<proj.harmony.count, hot=mode==HM_CHAIN && playing_slot==(unsigned)i;
        cv_round(x,y,27,19,4,hot?cap_ink[2]:used?cap_well[0]:K_PANEL);
        if (used) {
            hm_block_t a = proj.harmony.block[i];
            s_cat(s_cat(t,NOTE_NAME[a.root]),hm_moves[a.move].minor?"m":"");
        } else num_s((unsigned)i+1,t);
        text_c(x+13,y+2,&FONT_XS,t,hot?CAP_BLACK:used?cap_ink[0]:K_DIM);
        if (used && i==harmony.selected) cv_rect(x+3,y+17,21,2,cap_ink[3]);
    }
    if (!LARGE) {
        text_c(120,76,&FONT_XS,"9 Add   10 Set   11 Del   12 Key",K_DIM);
        text_c(120,96,&FONT_XS,"13 Move  14 Chain  15 Off  16 Hear",K_TEXT);
    } else text_c(120,63,&FONT_XS,"13 Play 14 All 15 Off 16 Hear",K_TEXT);
    main_blit();
}
