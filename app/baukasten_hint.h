// SPDX-License-Identifier: MPL-2.0
/* The small keyboard can lend its strip to a single, currently available grip.
 * Two bars to read each card. Calculate once per frame: no input, storage or
 * undo side effects. Idle at the project tempo, even with transport stopped. */
enum {
    TIP_NONE, TIP_SEQ, TIP_MUTE, TIP_KEYS, TIP_GROOVE, TIP_SONG, TIP_LIVE,
    TIP_BACK, TIP_UNDO, TIP_REDO, TIP_TRASH, TIP_TRACKS, TIP_MORE,
    TIP_PRESET, TIP_STEP, TIP_COPY, TIP_PASTE, TIP_LIST
};
static int bk_hint(void)
{
    if(!bk.page || bk.page==BK_PROJECT || bk_wide() || ta_on() || ui.keys || ui.btn ||
       ui.held || bk_pending() || bk_saying() || seq.rec || ui.rec_armed || learn.track ||
       dp.hold || tu_chapter() || latch_track)return TIP_NONE;
    const unsigned bar=tu_bars();
    unsigned part=(plat_ms()-ui.act_t)/(2u*bar);
    if(!part)return TIP_NONE;
    /* The first tip belongs to the page. Rotate the rest, skipping irrelevant
     * gestures. Deep pages have their own rules, including pages with no bin. */
    if(dp_deep())return part&1 ? TIP_BACK : TIP_LIST;
    int first=bk.module==2?TIP_KEYS:bk.module?TIP_MORE:
              bk.page==BK_GRID?TIP_STEP:bk.page==BK_MIX?TIP_MUTE:
              bk.page==BK_SOUND?TIP_PRESET:TIP_TRACKS;
    const int more=dp_front()!=DF_NONE && dp_count();
    if((first==TIP_MORE&&!more)||bk.module==3||bk.module==5)first=TIP_TRACKS;
    int available[10],n=0;
    available[n++]=first;
    if(bk_bin())available[n++]=TIP_TRASH;
    if(undo.valid&&!recording())available[n++]=undo.redo?TIP_REDO:TIP_UNDO;
    if(!bk.module&&bk.page==BK_GRID){
        if(!pat_none(sel_trk()))available[n++]=TIP_COPY;
        if(quick_clip.kind)available[n++]=TIP_PASTE;
    }else if(!bk.module&&bk.page==BK_OVERVIEW){
        available[n++]=TIP_SEQ;
        if(!(bk.hidden&1))available[n++]=TIP_GROOVE;
        if(!(bk.hidden&2))available[n++]=TIP_KEYS;
        available[n++]=TIP_SONG;
        available[n++]=TIP_LIVE;
    }
    if(first!=TIP_MORE&&more)available[n++]=TIP_MORE;
    if(first!=TIP_TRACKS)available[n++]=TIP_TRACKS;
    return available[(part-1u)%(unsigned)n];
}
/* Pulse only the first button. Turning a knob and destructive actions
 * get no flashing button. Never pair a visible hint with an unrelated REC. */
static int bk_cue_button(int hint)
{
    switch(hint){
    case TIP_NONE:return -1;
    case TIP_SEQ:case TIP_STEP:return B_SEQ;
    case TIP_MUTE:return B_GLO;
    case TIP_LIST:return B_SEL;
    case TIP_TRASH:case TIP_BACK:case TIP_MORE:case TIP_PRESET:return NB;
    default:return B_HOME;
    }
}
static void bk_hint_strip(int hint)
{
    /* A chevron separates taps. An underlined step is drawn on the grid. */
    static const struct {const char *left,*right,*result;uint8_t mark;} cue[]={
        [TIP_SEQ]={"SEQ","SEQ","STEPS",R3_LOAN},
        [TIP_MUTE]={"GLO","","MUTE",R3_MUTE},
        [TIP_KEYS]={"HOME","W2","CHORDS",R3_HARMONY},
        [TIP_GROOVE]={"HOME","W1","GROOVE",R3_GROOVE},
        [TIP_SONG]={"HOME","W4","SONG",R3_SONG},
        [TIP_LIVE]={"HOME","W5","LIVE",R3_LIVE},
        [TIP_BACK]={"SELECT","<","BACK",R3_UNDO},
        [TIP_UNDO]={"HOME","REC","UNDO",R3_UNDO},
        [TIP_REDO]={"HOME","PLAY","REDO",R3_REDO},
        [TIP_TRASH]={"HOME","W16","CLEAR",R3_CLEAR},
        [TIP_TRACKS]={"HOME","B1-B8","TRACK",R3_BANK},
        [TIP_MORE]={"SELECT",">","MORE",R3_LOAN},
        [TIP_PRESET]={"PRESETS",">","SOUND",R3_NOTE},
        [TIP_STEP]={"SEQ","","STEPS",R3_LOAN},
        [TIP_COPY]={"HOME","B9","COPY",R3_COPY},
        [TIP_PASTE]={"HOME","B10","PASTE",R3_PASTE},
        [TIP_LIST]={"SEL","","LIST",R3_BANK}
    };
    const char *a=cue[hint].left,*b=cue[hint].right,*result=cue[hint].result;
    const uint16_t ink=hint==TIP_TRASH?BK_NO:TU_PINK;
    if(hint==TIP_TRASH){
        static const char *const what[]={"","TRACK","DRUM","CHORDS","FX","ARP","LFO","SONG"};
        result=what[bk_bin()];
    }
    cv_round(4,149,232,29,4,LS_PANEL);
    cv_frame(*b?9:30,153,51,21,3,LS_LINE,LS_HOLE);
    r3_label(*b?35:56,160,a,BK_INK);
    if(*b){
        if(*b=='<'||*b=='>')sg_turn(91,163,12,-1,*b=='>'?1:-1);
        else{
            r3_label(68,160,">",LS_LINE);
            cv_frame(76,153,43,21,3,LS_LINE,LS_HOLE);
            r3_label(98,160,b,BK_INK);
        }
    }
    cv_rect(127,160,10,2,LS_LINE);cv_rect(127,165,10,2,LS_LINE);
    r3_icon(cue[hint].mark,155,163,ink);
    r3_label(199,160,result,ink);
}
