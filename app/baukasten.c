// SPDX-License-Identifier: MPL-2.0
/* MYCEL (the kit of SHROOM 012), Standard and card. One instrument, one underlying core page.
 * No second sequencer, project copy or framebuffer. */
enum { BK_START, BK_OVERVIEW, BK_GRID, BK_SOUND, BK_MIX, BK_PROJECT };
enum { BK_PLAY, BK_STEPS, BK_MUTES, BK_PLACES, BK_DEGREES, BK_HOME, BK_PARTS, BK_DEEP };
#define BKM_DEEP 10                                 /* bk.module: the pages behind a page (baukasten_deep.c) */
enum { BK_MENU=1, BK_SLOT, BK_ADD, BK_MODULES, BK_DETAILS };
static struct {
    uint8_t page, last[NTRK], module, loan, pinned, menu, row, place;
    uint8_t hidden, empty_place, guard, writing;
    uint8_t hand[NKEYS], focus, pending, turned;    /* turned: the knob whose number shows, 1..4 */
    uint32_t since, turn_at, turned_at, saved_at;
    uint8_t aud_key, aud_trk, aud_n, aud[8];        /* a grid key heard while it is down: its key + 1, its notes */
} bk;


static const uint8_t bk_entry[]={0,1,4,2};
static uint8_t tu_pending;                          /* this power-on starts the tutorial (app_splash) */

static void tu_open(void);
#include "baukasten_harmony.c"
#include "baukasten_groove.c"
#include "baukasten_fx.c"
#include "baukasten_arp.c"
#include "baukasten_env.c"
#include "baukasten_song.c"
#include "baukasten_live.c"
#include "baukasten_tape.c"
#include "baukasten_melody.c"
#include "baukasten_deep.c"
/* something is being tried out: SEL keeps it, HOME lets it go */
static int bk_pending(void)
{
    return bk.module==BKM_DEEP ? 0 : bk.module==2 ? bh_pending() : bk.module==9 ? fx_pending() : bk.module==8 ? ar_pending() : bk.module>5 ? mo_pending() :
           bk.module==3 ? ml_pending() : bk.module==4 ? so_pending() : bk.module==5 ? lv_pending() : bg_pending();
}
/* The preview has one owner. Only HOME/SEL may abandon or keep a draft.
 * Live's build-up is a transient performance gesture, not a project edit. */
static int bk_locked(void) {return bk.module!=5 && bk_pending();}
static void bk_preview_hint(void) {say_no("PREVIEW","SEL TAKE / HOME BACK");}
/* ENV, LFO, ARP and FX (6..9): a button of their own, a place on every track that has notes, a sound */
static const uint8_t bk_buttons[4]={B_ENV,B_LFO,B_ARP,B_FX};
static int bk_tries(int n) {return n==3||(n>5&&n<BKM_DEEP);}             /* Melody and those four: opened on a track, all of it tried */
static int bk_can(int n) {return n==3 ? ml_open() : n==9 ? fx_open() : n==8 ? ar_open() : mo_open();}
static int bk_open(void)
{
    if(!bk_can(bk.module))return 0;
    if(bk.module==6||bk.module==7)mo_begin();
    return 1;
}
static void bk_close(void) {if(bk.module==BKM_DEEP)dp_close();else if(bk.module==9)fx_close();else if(bk.module==8)ar_close();else if(bk.module>5)mo_close();else if(bk.module==3)ml_close();}
static int bk_open_on(void) {return bk.module==9 ? fx.trk : bk.module==8 ? ar.trk : bk.module==3 ? mel.trk : mo.trk;}   /* the track it is on */

/* HOME opens the card and it stays open, the finger comes off: the next key or button is taken from it. Nothing is held. */
static int bk_map(void) {return bk.pinned;}
/* The same mode gates the interrupt prediction, key dispatch and both
 * displays. Never infer release ownership from the current page. */
static int bk_mode(void)
{
    if (bk.pinned) return BK_HOME;
    if (!ui.ask && !bk.menu && !lst.open && dp_keys_own()) return BK_DEEP;
    if (bk.module==4 && !ui.ask && !bk.menu) return BK_PARTS;
    if (!bk.loan || ui.ask || bk.menu) return BK_PLAY;
    if (bk.module) return bk.module==2 ? BK_DEGREES : BK_PLAY;
    return bk.page==BK_GRID ? BK_STEPS : bk.page==BK_MIX ? BK_MUTES :
           bk.page==BK_PROJECT ? BK_PLACES : BK_PLAY;
}
/* Which keys fit: the choice being tried in Harmony, else the song's */
static unsigned bk_keys_now(void) {return bk.module==2 ? bh.keys : proj.rsv[3]&BK_KEYS;}
/* The key the song is in: its chords', else the brain's, else C. */
static void bk_song_key(int *key,int *scale)
{
    hm_block_t b=bk.module==2 ? bh.edit : scene_harmony(cur_scene());
    *key=b.root%12;
    const int five=bk_keys_now()==BK_KEYS_FIVE;
    *scale=hm_moves[b.move].minor ? (five ? BS_PENTA_MIN : BS_MINOR) : five ? BS_PENTA : BS_MAJOR;
}
static int bk_in_key(int t) {return bk_keys_now() && !is_drum(t) && !is_midi(t);}
/* Chords play, and this track does not go along with them: its keys stay where they are. Each plays its own note of the
 * whole key whatever chord it is; the lights go along instead, so one sees which notes stay and where the others move. */
static int bk_stays(int t)
{
    return bk_in_key(t) && !proj.trk[t].par[TP_BRAIN] && (bk.module==2||proj.local[cur_scene()].degrees);
}
static int bk_slot(void);
static uint8_t bk_chord_now(void)                   /* the one that sounds; stopped: the one PLAY begins with, or the one looked at */
{
    if(playing()&&seq.hm.word)return seq.hm.chord;
    hm_block_t b=bk.module==2 ? bh.edit : scene_harmony(cur_scene());
    int i=bk.module==2 ? bk_slot() : 0;
    while(i<7&&!(b.degrees>>(4*i)&15u))i++;
    return hm_chord(b,(unsigned)i);
}
static int bk_scale_has(int note)
{
    int key,scale;
    bk_song_key(&key,&scale);
    return !bk_keys_now() || scale_snap(note,key,scale)==note;
}
/* What a key plays. A key outside the song's key plays its neighbour in it: nothing sounds wrong, no key is dead. */
static int bk_note(int t,int k)
{
    if(is_drum(t))return key_sound(k);
    int note=key_note(k),key,scale;
    if(!bk_in_key(t))return note;
    bk_song_key(&key,&scale);
    if(bk_stays(t)){
        if(hm_tones(bk_chord_now())>>note%12&1u)return note;   /* (a chord's own note, even from outside the key) */
        scale=scale==BS_PENTA_MIN?BS_MINOR:scale==BS_PENTA?BS_MAJOR:scale;
    }
    return scale_snap(note,key,scale);
}
/* A key on a melodic track: 0 not in the key, 1 in it, 2 where it is at home, or a note of the chord that sounds */
static int bk_fits(int t,int k)
{
    if(is_drum(t)||is_midi(t))return 1;
    int key,scale,note=key_note(k);
    bk_song_key(&key,&scale);
    if((bk.module==2||proj.local[cur_scene()].degrees) && !proj.trk[t].par[TP_BRAIN]){
        const uint8_t c=bk_chord_now();
        if(hm_tones(c)>>note%12&1u)return 2;
        if(bk_keys_now()==BK_KEYS_FIVE)return hm_fives(c)>>note%12&1u;
        return !bk_keys_now()||scale_snap(note,key,scale)==note;
    }
    return note%12==key ? 2 : !bk_in_key(t)||scale_snap(note,key,scale)==note;
}
/* It may be pressed, lit or not: the tutorial takes no key away because a chord has changed */
static int bk_free(int t,int k) {return bk_fits(t,k)||(bk_stays(t)&&bk_note(t,k)==key_note(k));}
static void bk_hush(void)
{
    for(int i=0;i<bk.aud_n;i++)engine_key(bk.aud_trk,bk.aud[i],0,0);
    bk.aud_n=bk.aud_key=0;
}
/* The grid's keys play nothing by themselves: let what they choose or set be heard. */
static void bk_hear(int k,int t,const uint8_t *note,int n)
{
    bk_hush();
    if(recording())return;
    bk.aud_key=(uint8_t)(k+1);bk.aud_trk=(uint8_t)t;
    for(int i=0;i<n && i<8;i++){
        bk.aud[bk.aud_n++]=note[i];
        engine_key(t,note[i],1,100);
    }
}
static int tu_key_route(int k);
static int tu_teaching(void);
static int tu_two_now(void);
static int bk_step_value(int i,int *max,char *name);
static void bk_predict(void)
{
    int t=sel_trk(), ok=bk_mode()==BK_PLAY && !seq.rec_wait && !latch_track;
    for(int i=0;i<NKEYS;i++) tk_route[i]=ok && tu_key_route(i) ? TK_PACK(t,bk_note(t,i)) : 0;
}
static void bk_drop_step(void)
{
    if(dp.step&&lst.open)dp_list_shut();               /* (the list was that step's) */
    if(dp.hold)dp_hold_off();
    ui.held=ui.held_used=ui.held_multi=0;
    bk.writing=0;
}
static void bk_exit(void)
{
    if(bk.module==2) bh_close();
    if(bk.module==1) bg_close();
    if(bk.module==4) so_close();
    if(bk.module==5) lv_close();
    bk_close();
    dp_list_shut();learn_close();
    bk.module=bk.loan=bk.menu=bk.pinned=0;
    ta.on=0;
    bk_drop_step();
}
static void bk_page(int n)
{
    bk_exit();
    bk.page=n;
    ui.page=n==BK_MIX ? P_MIX : n==BK_SOUND ? P_ENGINE : P_STEPS;
    if(n==BK_GRID || n==BK_SOUND) bk.last[sel_trk()]=n;
}
static void bk_track(int t,int browse)
{
    if(recording()){say_no("STOP REC",0);return;}
    int p=bk.page,was=sel_trk();
    if(was!=t){
        latch_end();learn_close();                         /* (before the notes they hold are forgotten) */
        bk_drop_step();
        proj.trk_sel=ui.last_inst=(uint8_t)t;
        ui.bar=ui.oct=ui.dsound=ui.nchord=0;
        int key,scale;
        bk_song_key(&key,&scale);
        ui.rem[0]=(uint8_t)(key+(t==1?48:60));ui.nrem=1;   /* what a step gets before a key was played: the song's home */
        seq.rec_target=(uint8_t)t;
    }
    bk.menu=bk.pinned=0;
    if(bk.module || p==BK_MIX)return;
    if(browse && p==BK_OVERVIEW)return;
    bk_page(bk.last[t] ? bk.last[t] : (p==BK_GRID||p==BK_SOUND) ? p : BK_OVERVIEW);
}
/* out of Groove by HOME: the instrument one came from, unless another was picked there */
static void bk_leave(void)
{
    const int back=bk.module==1&&!sel_trk()&&!recording() ? bg.back : 0;
    if(back)bk_track(back,0);
    bk_exit();
}
static int tu_chapter(void);
static int tu_lesson(void);
static int bk_saying(void);
static void bk_enter(int n)
{
    if(bk.page==BK_START) bk_page(BK_OVERVIEW);
    if(n==bk.module){
        if(n==2){
            if(bh.held){bh.held=0;bh_off();}
            bk.loan^=1;
        }
        else bk_leave();
        return;
    }
    bk_exit();
    if(n<3 && bk.hidden>>(n-1)&1u){                /* (FX has a button of its own: always there) */
        bk.pending=n;bk.menu=BK_ADD;bk.row=0;
        return;
    }
    if(n==2 && !bh_open())return;
    if(n==1 && !bg_open())return;
    if(n==4 && !so_open())return;
    if(n==5 && !lv_open())return;
    if(bk_tries(n) && !bk_can(n))return;
    bk.module=n;
    if(n==3)ml_start(ML_UP);                       /* (it answers at once) */
    if(n==6||n==7)mo_begin();
    if(n==1){
        bg.back=(uint8_t)sel_trk();
        if(sel_trk())bk_track(0,0);                /* (the keys play the drums over it) */
        bg_heard_open();
    }
    if(n!=2)tu_open();                             /* (the first time: its own short chapter) */
}
/* HOME. Something open or asked: no to it, and that is all. Else the card, over the page one is on; HOME once more: all the
 * way to the front (the overview, nothing open) */
static int bk_dismiss(void)
{
    if(ui.ask){
        if(dp_deep()){dp_ask_end(0);return 1;}
        ask_end(0);
        if(bk.module==2 && bh.draft){bh_close();bh_open();}
        return 1;
    }
    if(bk.menu){bk.menu=0;return 1;}
    if(!bk.module&&bk.page==BK_PROJECT){bk_page(BK_OVERVIEW);return 1;}
    if(dp_list_back())return 1;
    if(ui.rec_armed){ui.rec_armed=0;return 1;}
    if(tu_chapter()){if(dp_deep())dp_leave();else bk_leave();return 1;}   /* (the way out, whatever is being tried) */
    if(!bk.module||dp_deep())return 0;
    if(bk.module==2 && bh.draft){bh_close();bh_open();if(bk_pending())bk_leave();return 1;}   /* (none yet: only a proposal) */
    if(bk.module==1 && bg.draft && bg_pending()){
        if(bg.was.rhythm!=BG_EMPTY)bg_close();else bk_leave();
        return 1;
    }
    if(!bk_pending())return 0;
    if(bk_tries(bk.module))bk_close();
    else if(bk.module==4)so_close();
    else if(bk.module==5)lv_close();
    else bk_leave();
    return 1;
}
static void bk_home(void)
{
    ui.msg_until=0;
    if(bk.pinned){
        bk.pinned=0;
        if(bk.module)bk_leave();
        ta.on=0;                                       /* (REC goes on) */
        if(bk.page!=BK_OVERVIEW)bk_page(BK_OVERVIEW);
        return;
    }
    if(bk_dismiss())return;
    bk.pinned=1;bk.since=plat_ms();
}
static void tu_start(void);
static void tu_reset(void);
static void bk_init(void)
{
    tu_reset();                                    /* (after a restore: the restored project, no tutorial over it) */
    memset(&bk,0,sizeof bk);memset(&bh,0,sizeof bh);
    bg_quiet();memset(&bg,0,sizeof bg);
    memset(&fx,0,sizeof fx);memset(&ar,0,sizeof ar);memset(&mo,0,sizeof mo);memset(&au,0,sizeof au);memset(&ta,0,sizeof ta);memset(&mel,0,sizeof mel);
    memset(&so,0,sizeof so);memset(&lv,0,sizeof lv);seq.lv_rest=1;so_begin();
    bk.hidden=0x3c;
    bk.focus=4;
    if(sel_trk()>=NTRK)proj.trk_sel=0;
    bk_page(home.start ? BK_START : BK_OVERVIEW);
    home.start=0;
    seq.rec_target=proj.trk_sel;
    if(tu_pending)tu_start();
    tu_pending=0;
    bk_predict();
}

static void bk_loaded(void)                                /* another project, opened from a list */
{
    so_begin();
    bk_exit();
    memset(bk.last,0,sizeof bk.last);
    if(sel_trk()>=NTRK)proj.trk_sel=0;
    bk_page(BK_OVERVIEW);
}
static void bk_load(void)
{
    if(recording()||playing()||ui.keys){say_no("STOP / RELEASE",0);return;}
    bk_exit();
    do_load_proj();
    so_begin();
    memset(bk.last,0,sizeof bk.last);
    if(sel_trk()>=NTRK)proj.trk_sel=0;
    bk_page(BK_OVERVIEW);
}
/* SAVE opens the chooser. Only SEL can commit. A slot check may touch the
 * card, so cache its hint for drawing but check again before writing. */
static void bk_choose_slot(int slot)
{
    bk.place=(uint8_t)slot;
    bk.empty_place=(uint8_t)project_slot_empty(slot);
}
static int bk_direct_save(void)
{
    return bk.place==proj_slot || (proj_slot>=NPROJ && bk.empty_place);
}
static void bk_save(void)
{
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(bk_pending()){say_no("PREVIEW","SEL TAKE / HOME BACK");return;}
    bk_page(BK_PROJECT);
    bk.loan=1;
    bk.saved_at=0;
    bk_choose_slot(proj_slot<NPROJ?proj_slot:0);
    if(proj_slot>=NPROJ)for(int j=1;j<NPROJ&&!bk.empty_place;j++)bk_choose_slot(j);
}
static void bk_write_slot(void)
{
    const uint8_t before=proj_slot;
    bk.saved_at=0;
    if(!save_project(ui.ask_arg)){
        bk.saved_at=plat_ms()|1u;
        bk.empty_place=0;
        say("SAVED",0);
    }else if(proj_slot!=before){
        /* project_save switched slots before the write failed. Neither
         * autosave nor another SEL may overwrite either occupied project. */
        proj_slot=PROJ_NOSLOT;
        bk.empty_place=0;
        ui.dirty=1;
    }
}
static void bk_write(int slot)
{
    if(project_away(slot)){say_card_needed();return;}
    ui.ask_arg=(uint8_t)slot;
    if(slot!=proj_slot && !project_slot_empty(slot)){
        char q[32];
        num_s((uint32_t)slot+1u,s_cat(q,"REPLACE PROJECT "));
        s_chr(q+s_len(q),'?');
        ask(q,bk_write_slot);
    }else bk_write_slot();
}
static int bk_rows(void)
{
    switch(bk.menu){
    case BK_SLOT:return 2;
    case BK_MODULES:return 2;
    case BK_DETAILS:return bk.module==2 ? proj.local[bh.scene].degrees ? 4 : 3 : 1;
    case BK_ADD:return 1;
    default:return 6;
    }
}
/* The bin: HOME's last white key. One key, on every page the same: what one is at goes away, and one step back (HOME, REC)
 * brings it again, so nothing is asked. */
enum { BIN_NO, BIN_NOTES, BIN_SOUND, BIN_CHORDS, BIN_FX, BIN_ARP, BIN_LFO, BIN_SONG };
static void bk_record(void);
static int bk_bin(void)                                    /* what goes in now: nothing there, the key stays dark */
{
    const int t=sel_trk(),m=bk.module;
    if(ui.ask||bk.page==BK_PROJECT||lst.open)return BIN_NO;
    if(m==2)return !seq_writing()&&cur_scene()==bh.scene&&proj.local[bh.scene].degrees?BIN_CHORDS:BIN_NO;
    if(m>3){
        if(seq_writing())return BIN_NO;
        return m==9&&fx_kind(fx.was)?BIN_FX:m==8&&ar_kind(ar.was)?BIN_ARP:m==7&&lf_kind(mo.was)?BIN_LFO:m==4&&so_had()?BIN_SONG:BIN_NO;
    }
    if(t<0||t>=NTRK||pat_none(t))return BIN_NO;
    const tpat_t *tp=sel_tpat();
    const int one=!m&&bk.page==BK_GRID&&is_drum(t);        /* (the grid shows one drum at a time) */
    for(int s=0;s<tp_len(tp);s++){
        const step_t *st=ui_step(tp,s);
        if(one?kit_has(st,sel_dsound()+1):!step_empty(st))return one?BIN_SOUND:BIN_NOTES;
    }
    return BIN_NO;
}
/* Trashing promises a complete undo. Check before replacing the previous
 * history, including pages that undo_run will release. The first 64 steps
 * have dedicated storage, later pages and each automation page need room. */
static int bk_bin_room(int t,int pt)
{
    const tpat_t *tp=&pats.pat[t][pt];
    int lanes=0,need=0;
    for(int k=0;k<NLANE;k++){
        const lane_t *l=&pats.lane[k];
        if(l->used&&l->trk==t&&l->pat==pt&&++lanes>UNDO_LANES)return 0;
    }
    for(int q=1;q<NQUART;q++)need+=!!tp->pg[q]-!!pat_held[q];
    return need<=0||pat_pages_free(&pats)>=need;
}
static void bk_bin_it(void)
{
    const int t=sel_trk(),pt=sel_pat(),what=bk_bin();
    if(!what){say("EMPTY",0);return;}
    if(what==BIN_CHORDS){bh_remove();return;}
    if(what>BIN_CHORDS){                                   /* their first knob all the way back, and kept so */
        if(what==BIN_FX){fx_change(0,0,1);fx_take();}
        else if(what==BIN_ARP){ar_change(0,0,1);ar_take();}
        else if(what==BIN_LFO){mo_change(0,0,1);mo_take();}
        else{so_change(0,0,1);so_take();}
        say("REMOVED",0);
        return;
    }
    if(pt<0||pt>=NPATT||!bk_bin_room(t,pt)){say_no("NO UNDO SPACE",0);return;}
    if(seq_writing())bk_record();                          /* (a take that is still going: it ends here) */
    if(sel_pat()!=pt||pat_none(t)){say_no("TARGET CHANGED",0);return;}
    undo_pat(t,pt,0);                                      /* always a separate step, even right after recording */
    if(!undo.valid||undo.nl>UNDO_LANES){                   /* a last recorded event may have filled the pool */
        undo.valid=0;
        say_no("NO UNDO SPACE",0);
        return;
    }
    if(bk.module)bk_exit();
    bk_drop_step();
    /* Keep using the snapshotted target even if the song advances. */
    if(what==BIN_SOUND)clear_sound_hits(t,pt,sel_dsound());
    else{pat_free(&pats.pat[t][pt]);lanes_set(t,pt,0,0);}
    mark_dirty();
    say("REMOVED",0);
}
static void bk_select(void)
{
    if(ui.ask){if(dp_deep())dp_ask_end(1);else ask_end(1);return;}
    if(lst.open){dp_list_sel();return;}
    if(ta_on())return;                             /* (nothing to choose on it) */
    if(dp_deep()||learn.track||(ui.held&&bk_mode()==BK_STEPS)){dp_list_open();return;}   /* (the page's tools; the held step's) */
    int m=bk.menu,i=bk.row;
    bk.menu=bk.row=0;
    if(m==BK_ADD){
        int n=bk.pending;
        bk.hidden&=~(1u<<(n>5?5:n-1));
        bk_enter(n);return;
    }
    if(m==BK_DETAILS){
        if(bk_locked()){bk_preview_hint();return;}
        if(bk.module==2 && i<2){                   /* (on, off: the box stays open, one hears which it is) */
            if(i)bh_spread();else bh_bass();
            if(!ui.ask||ta_asked()){bk.menu=BK_DETAILS;bk.row=(uint8_t)i;}
            return;
        }
        if(bk.module==2 && i==3){bh_remove();return;}
        bk.hidden|=1u<<(bk.module>5?5:bk.module-1);
        bk_exit();return;
    }
    if(m==BK_SLOT){
        if(recording()||playing()||ui.keys){say_no("STOP / RELEASE",0);return;}
        ui.ask_arg=bk.place;
        if(i)bk_write(bk.place);
        else if(project_away(bk.place))say_card_needed();
        else if(!project_exists(bk.place))say_no("EMPTY SLOT","SEL > SAVE HERE");
        else if(ui.dirty)ask("DISCARD EDITS?",bk_load);
        else bk_load();
        return;
    }
    if(m==BK_MODULES){
        bk.hidden^=1u<<i;                          /* (the two there are) */
        return;
    }
    if(m==BK_MENU){
        if(i==0)bk.menu=BK_MODULES;
        if(i==1)bk_page(BK_GRID);
        if(i==2)bk_page(BK_SOUND);
        if(i==3)bk_page(BK_MIX);
        if(i==5){                                  /* the tools: this page's, or the workshop */
            if(bk.page==BK_GRID||bk.page==BK_SOUND)dp_list_open();
            else dp_open(bk.page==BK_MIX?DF_MIX:DF_WORK);
        }
        if(i==4){
            bk_bin_it();
        }
        return;
    }
    if(bk.page==BK_START){
        if(bk.focus<4)bk_track(bk_entry[bk.focus],0);
        else bk_page(BK_OVERVIEW);
    }else if(bk_pending()){if(bk.module==2)bh_accept();else if(bk.module==9)fx_take();else if(bk.module==8)ar_take();else if(bk.module>5)mo_take();else if(bk.module==3)ml_take();else if(bk.module==4)so_take();else if(bk.module==5)lv_drop();else bg_take();}
    else if(bk.module>2)return;                    /* (all of it is there already) */
    else if(bk.module)bk.menu=BK_DETAILS;
    else if(bk.page==BK_PROJECT){
        if(bk_direct_save())bk_write(bk.place);
        else{bk.menu=BK_SLOT;bk.row=bk.empty_place;}
    }
    else bk.menu=BK_MENU;
}
static void bk_record(void)
{
    if(seq_writing()){
        int wait=seq.rec_wait;
        rec_off();
        if(tu_teaching())ta_fill(sel_trk());
        if(wait)engine_transport(0);
        say("REC OFF",0);return;
    }
    if(ui.rec_armed){ui.rec_armed=0;return;}
    dp_list_shut();
    const int throws=dp_deep()&&dp_now().page==P_THROWS;   /* (their own track takes them, whatever the instrument does) */
    if(!throws&&pat_none(sel_trk())){say_no("NO PATTERN",0);return;}
    if(bk.module && bk.loan){say_no("RETURN KEYS",0);return;}
    if(bk.module!=2 && bk_pending()){say_no("PREVIEW","SEL TAKE / HOME BACK");return;}
    if(bk.page==BK_START)bk_page(BK_OVERVIEW);
    bk.loan=0;bk_drop_step();
    if(!playing() && ui.keys){say_no("RELEASE KEYS",0);return;}
    seq.rec_target=(uint8_t)sel_trk();
    if(throws)undo_pat(AUX_PUNCH,cur_pat(AUX_PUNCH),0);
    else undo_pat(sel_trk(),sel_pat(),0);
    if(!undo.valid){say_no("NO UNDO SPACE",0);return;}
    int start=!playing();
    ta_begin(sel_trk());
    if(throws||(start&&tu_teaching())){seq_rec(&seq,start&&!throws?2:1);seq.count_in=0;}
    else dp_record(start);
    ui.rec_latched=1;
    if(start){seq.song_on=0;engine_transport(3);}
    ta.on=!tu_teaching()&&!throws;                       /* (the tape itself says it: how long, and where it starts) */
    if(ta.on)ui.msg_until=plat_ms();
    else say(start?"PLAY FIRST NOTE":"REC ON",0);
}
static void bk_history(int redo)
{
    if(recording()){say_no("STOP REC",0);return;}
    if(!undo.valid || !!undo.redo!=redo){say_no(redo?"NOTHING TO REDO":"NOTHING TO UNDO",0);return;}
    if(bk.module==2)bh_close();
    if(bk.module==1)bg_close();
    if(bk.module==4)so_close();
    if(bk.module==5)lv_close();
    bk_close();
    bk_drop_step();
    do_undo(redo);
    so_begin();
    if((bk.module==2&&!bh_open())||(bk.module==1&&!bg_open())||(bk_tries(bk.module)&&!bk_open()))bk_exit();
    if(bk.module==1)bg_heard_open();
}
static void bk_button(int b)
{
    if(b==B_HOME){bk_home();return;}
    ui.msg_until=0;
    if(ui.ask){
        if(b==B_SEL)bk_select();
        return;
    }
    if(b!=B_SEL && b!=B_PLAY && b!=B_OCTDN && b!=B_OCTUP &&
       !(b==B_REC&&seq_writing()) && bk_locked()){
        bk_preview_hint();return;
    }
    if(bk.pinned){
        bk.pinned=0;
        /* An empty undo or redo must never trigger transport or recording. */
        if(b==B_REC||b==B_PLAY){bk_history(b==B_PLAY);return;}
        if(b==B_SEQ){bk_page(BK_GRID);return;}
        if(b==B_GLO){bk_page(BK_MIX);return;}
        if(b==B_ENV||b==B_LFO||b==B_ARP||b==B_FX){
            const int n=b==B_ENV?6:b==B_LFO?7:b==B_ARP?8:9;
            if(bk.module!=n)bk_enter(n);
            return;
        }
        if(b==B_SEL){bk_exit();bk.menu=BK_MODULES;bk.row=0;return;}
    }
    if(b==B_SEL){bk_select();return;}
    if(b==B_SAVE&&!bk.module&&bk.page==BK_PROJECT)return;
    bk.menu=0;
    if(b!=B_PLAY&&b!=B_OCTUP&&b!=B_OCTDN)dp_list_shut();
    if(b==B_PLAY){
        if(bk.module==2)bh_off();
        if(playing()){engine_transport(0);rec_off();}
        else if(dp_deep()&&dp_now().page==P_SONG){dp_in();play_press();dp_out();}
        else{seq.song_on=0;engine_transport(3);}
    }else if(b==B_REC)bk_record();
    else if(b==B_SAVE)bk_save();
    else if(b==B_SEQ||b==B_GLO){
        int p=b==B_SEQ?BK_GRID:BK_MIX;
        if(!bk.module&&p==bk.page&&!ta_on()){bk_drop_step();bk.loan^=1;}
        else bk_page(p);
    }else if(b==B_EDIT)bk_page(BK_SOUND);
    else if(b==B_OCTUP||b==B_OCTDN){
        int d=b==B_OCTUP?1:-1;
        if(bk.module==2)bh_place(d);               /* (its keys, its picture: the chords) */
        else if(dp_deep()&&dp_now().page<NPAGES&&(dp_now().page==P_ARRANGE||dp_now().page==P_SONG)&&dp_now().keys==DK_PAGE)ui.scene_pg=(uint8_t)clampi(ui.scene_pg+d,0,NSCENE/16-1);
        else if(dp_deep()&&(dp_now().page==P_MOD||(dp_now().page==P_STEPS&&dp_now().trk!=DP_OWN))){
            dp_release();dp_in();ui.bar=(uint8_t)clampi(ui.bar+d,0,bar_last());dp_out();
        }
        else if(dp_chording())ui.oct=(int8_t)clampi(ui.oct+d,-3,3);
        else if(bk_mode()==BK_STEPS){
            bk_drop_step();
            ui.bar=(uint8_t)clampi(ui.bar+d,0,bar_last());
        }else ui.oct=(int8_t)clampi(ui.oct+d,-3,3);
    }else if(b==B_ENV||b==B_LFO||b==B_ARP||b==B_FX)
        bk_enter(b==B_ENV?6:b==B_LFO?7:b==B_ARP?8:9);
}
static void bk_shortcut(int b,int w)
{
    bk.pinned=0;
    if(ui.ask)return;
    bk.menu=0;
    if(b>=0 && b<NTRK){
        bk_track(b,0);
        if(tu_teaching() && b && !recording()){    /* another instrument: it says its name */
            int key,scale;
            bk_song_key(&key,&scale);
            const uint8_t name=(uint8_t)(key+(b==1 ? 36 : 60));
            bk_hear(BLACK_K[b],b,&name,1);
        }
    }
    else if(w>=0 && w<5)bk_enter(w+1);
    else if(w==15)bk_bin_it();
    else if(b>=8){
        if(bk.module || bk.page!=BK_GRID){say("USE GRID",0);return;}
        if(ui.keys & ~(1u<<BLACK_K[b]) && !ui.held){say_no("RELEASE KEYS",0);return;}
        uint32_t keys=ui.keys;
        ui.keys=0; /* the shortcut itself isn't a sounding key */
        quick_edit(b-8);
        ui.keys=keys;
    }
}
static void bk_key(int k,int down)
{
    int w=ordinal(WHITE_K,16,k),b=ordinal(BLACK_K,11,k);
    int t=sel_trk();
    if(!down){
        int kind=bk.hand[k];
        bk.hand[k]=0;
        if(bk.aud_key==k+1)bk_hush();
        if(kind==BK_DEEP){dp_key(k,w,b,0);return;}
        if(ui.kmode[k]==KM_PLAY){
            if(tk_mine>>k&1u)tk_mine&=~(1u<<k);
            else engine_key(ui.owner[k],ui.knote[k],0,0);
            ui.kmode[k]=KM_NONE;
            if(ui.owner[k]==t&&!is_drum(t))chord_del(ui.knote[k]);
            if(ui.srec_down)step_rec_key_up();
        }else if(kind==BK_DEGREES && bk.module==2)bh_key(w,0);
        else if(kind==BK_PARTS)so_key(w,b,0);
        else if(kind==BK_STEPS && w>=0 && (ui.held>>w&1u)){
            if(!ui.held_used && !ui.ask && !recording() && bk.writing==cur_pat(t)+1 && !pat_none(t))
                step_toggle(w);
            ui.held&=~(1u<<w);
            if(!ui.held)bk_drop_step();
            else{
                ui.held_first=__builtin_ctz(ui.held);
                if(ui.chordmode)ui.chord_held=ui.held;
            }
        }
        return;
    }
    int mode=bk_mode();
    bk.hand[k]=mode;
    if(mode==BK_HOME){bk_shortcut(b,w);return;}
    if(mode==BK_DEEP){dp_key(k,w,b,1);return;}
    if(mode==BK_DEGREES){bh_key(w,1);return;}
    if(mode==BK_PARTS){so_key(w,b,1);return;}
    if(mode==BK_STEPS&&dp_chording()){                     /* a step held, its chord's page: the other keys are its notes */
        bk.hand[k]=BK_HOME;
        step_chord_toggle(bk_note(t,k));
        return;
    }
    if(mode==BK_STEPS){
        if(!pat_none(t) && w>=0 && step_shown(w)>=tp_len(tpat(t))){say_no("PAST END","K2 LENGTH");return;}
        if(recording()||pat_none(t)){say_no("CHECK REC / PAT",0);return;}
        if(w>=0){
            if(!ui.held){ui.held_first=w;bk.writing=cur_pat(t)+1;}
            if(ui.held)ui.held_multi=1;
            ui.held|=1u<<w;
            const step_t *st=ui_step(tpat(t),step_shown(w));
            const uint8_t hit=(uint8_t)(ui.dsound+1);
            if(playing() && !tu_teaching())return;     /* (it comes round by itself, in time) */
            if(is_drum(t)){if(!kit_has(st,hit))bk_hear(k,t,&hit,1);}
            else if(step_empty(st))bk_hear(k,t,ui.rem,ui.nrem);
        }else if(is_drum(t)){
            const uint8_t hit=(uint8_t)(b+1);
            ui.dsound=b;
            bk_hear(k,t,&hit,1);
        }
        return;
    }
    if(mode==BK_MUTES){if(b>=0&&b<NTRK)set_mute(b,!(seq.mute>>b&1));return;}
    if(mode==BK_PLACES){
        if(w>=0&&w<NPROJ){bk_choose_slot(w);bk.menu=BK_SLOT;bk.row=bk.empty_place;}   /* (nothing to open: save) */
        return;
    }
    if(bk.page==BK_START)bk_page(BK_OVERVIEW);
    int note=bk_note(t,k);
    if(latch_track==t+1){latch_toggle(note);return;}       /* (it stays until it is pressed again) */
    ui.kmode[k]=KM_PLAY;
    ui.owner[k]=(uint8_t)t;ui.knote[k]=(uint8_t)note;
    if(!tk_take(k,t,note))engine_key(t,note,1,127);
    if(is_drum(t))ui.dsound=note-1;
    else chord_remember(note);
    if(ui.rec_armed&&!playing())step_rec_key(note);
}
static void bk_preset_step(int d)
{
    int t=sel_trk();
    if(recording()||ui.keys){say_no("RELEASE KEYS / REC",0);return;}
    if(bk.module==2 && (t==1||t==2))bh_off();
    if(ui.btn&(1u<<B_EDIT) && !is_drum(t)){preset_step(t,d);return;}
    bass.role=role_at(t);bass.engine=0;
    int n=bass_count(),at=-1;
    if(!n)return;
    for(int i=0;i<n;i++){
        bass.pos=i;
        if(name_is(proj.trk[t].name,candidate_name())){at=i;break;}
    }
    bass.pos=at<0?(d>0?0:n-1):(at+n+d)%n;
    if(is_drum(t))act_kit(bass.pos);
    else{
        int j=role_index(bass.pos);
        if(!preset_apply(t,j))return;
        if(bass.role==ROLE_BASS&&j<NPRESETS&&!proj.trk[t].par[TP_OCT])set_tp(t,TP_OCT,1);   /* (an octave up: project_defaults) */
        role_set(t,bass.role);
        ui.preset_i=ui.pick_preset=(uint16_t)j;
        say(candidate_name(),ui_label(role_title,bass.role));
    }
}
static void bk_preset(int d)
{
    const int t=sel_trk(),in=bk.module>5&&!dp_deep();
    uint8_t v[SL_N];
    const int keep=fx_keep(t,v);
    if(in)bk_close();
    bk_preset_step(d);
    if(keep)fx_back(t,v);
    if(in&&!bk_open())bk_exit();
    if(bk.module==9)fx_hear();
    if(bk.module==8)ar_hear();
    if(bk.module==6||bk.module==7)mo_hear();
}
static int bk_param(int k)
{
    int t=sel_trk();
    static const uint8_t mix[]={TP_PAN,TP_SEND2,TP_SEND1,TP_LEVEL};
    static const uint8_t synth[]={TP_CUT,TP_R,TP_E1,TP_SEND2};
    if(bk.page==BK_MIX)return mix[k];
    if(is_drum(t))return TP_DRUM(sel_dsound(),DP_K1+k);
    if(is_midi(t))return TP_E1+k;
    if(is_acid(t)&&k==1)return TP_KTRK;
    if(k==2 && (ui_engine(t)==EG_SAMPLE || ui_engine(t)==EG_MULTI || ui_engine(t)==EG_SLICE))
        return TP_RES;
    return synth[k];
}
/* K1..K4: turned slowly a click is one step, the faster the bigger, so a quick flick crosses the whole range. The speed is
 * taken over two clicks: one that comes a little early is no jump, nor is the first one the other way. */
static int bk_calm;                                        /* (very slowly: one after the other) */
static int bk_speed(int k,int e)
{
    static struct { uint32_t at; uint16_t gap; int8_t k,way; } was;
    const uint32_t now=plat_ms();
    const int n=e<0?-e:e,way=e<0?-1:1;
    int gap=200;
    if(was.k==k&&was.way==way&&now-was.at<200u)gap=(int)(now-was.at)/(n?n:1);
    const int mean=(gap+(gap<200?was.gap:200))/2;
    was.at=now;was.gap=(uint16_t)gap;was.k=(int8_t)k;was.way=(int8_t)way;
    bk_calm=mean>=110;
    if(ACCEL_OFF)return 1;
    /* how long a click takes, the steps it makes: calmly turned every value comes, then it grows without a jump */
    static const uint8_t way_ms[]={58,48,40,33,27,22,18,14,10},way_by[]={1,2,3,4,6,8,11,14,17};
    for(int i=0;i<9;i++)if(mean>=way_ms[i])return way_by[i];
    return 21;
}
/* what the knob turns now, how many values it has (a list to choose from: 1, never skipped) */
static int bk_span(int k)
{
    const int t=sel_trk();
    if(ta_on())return ta_span(k);
    if(dp_deep()||learn.track||(ui.held&&dp.hold)){
        knob_t kn[4];
        if(ui.held&&dp.hold)return 1;                      /* (a held step's: each has a feel of its own) */
        dp_knobs(kn);
        return kn[k].max>24?kn[k].max:1;
    }
    if(bk.module==9)return fx_span(k);
    if(bk.module==8)return ar_span(k);
    if(bk.module>5)return mo_span(k);
    if(bk.module==5)return lv_span(k);
    if(bk.module==1)return k==2?BG_SWING/2:1;
    if(bk.module||bk.page==BK_START||bk.page==BK_PROJECT)return 1;
    if(bk.page==BK_GRID&&ui.held)return k==3?1:k==1?60:127;
    if(bk.page==BK_OVERVIEW&&k<3)return k==1?60:k?99:200;
    if(bk.page==BK_GRID)return k==1?60:k==3?99:1;
    return tp_info_par(bk.page==BK_OVERVIEW?TP_LEVEL:bk_param(k),proj.trk[t].par)->hi;
}
/* The grid's K1: 1, 2, both by turns, 3, 4, both by turns ... -1: no pattern */
static int bk_pair(int t) {return t<NTRK && proj.trk[t].rsv[2]&BK_PAIR;}
static int bk_pat_at(int t)
{
    const int p=bk_pair(t)?pats.scene[cur_scene()].pat[t]:cued_pat(t);
    return pat_none(t)?-1:p/2*3+(bk_pair(t)?2:p&1);
}
static void bk_pattern(int t,int at)
{
    if(at<0){
        if(!pat_none(t)){proj.trk[t].rsv[2]&=(uint8_t)~BK_PAIR;pattern_pick(t,0);pattern_step(t,-1);}
        return;
    }
    if(pat_none(t)){pattern_step(t,1);return;}
    if(at>=NPATT/2*3)at=NPATT/2*3-1;
    const int two=at%3==2,p=at/3*2+(at%3==1);
    if(at==bk_pat_at(t))return;
    proj.trk[t].rsv[2]=(uint8_t)((proj.trk[t].rsv[2]&~BK_PAIR)|(two?BK_PAIR:0));
    if(!two||cued_pat(t)/2!=p/2)pattern_pick(t,p);
    pats.scene[cur_scene()].pat[t]=(uint8_t)p;
    mark_dirty();
}
/* Who takes turns now: not the one whose steps the keys write, nor the one recorded, so that it stays while one works on it */
static void bk_turns_send(void)
{
    unsigned m=0;
    for(int t=0;t<NTRK;t++)
        if(bk_pair(t)&&!(t==sel_trk()&&(recording()||bk.module==3||(bk.loan&&!bk.module&&bk.page==BK_GRID))))m|=1u<<t;
    seq.pair=(uint8_t)m;
}
#define BK_DULL 20                                         /* the filter shut as far as a melody is still heard: the tutorial's low end */
static void bk_turn(int k,int delta,int reset)
{
    int t=sel_trk();
    if(!reset){
        const int most=bk_span(k)/6,speed=bk_speed(k,delta);
        int by=clampi(speed,1,most>1?most:1);
        if(tu_teaching() && bk_span(k)>9)by=clampi(speed>1?2*speed:bk_calm?2:3,1,most);   /* (from end to end and back: twice as far, and still fine) */
        delta*=by;
        if(!ta_on()&&bk.page==BK_GRID&&ui.held&&k==2){   /* the chance: every hundredth, then a list of its own */
            int max;char name[32]={0};
            const int v=bk_step_value(2,&max,name);
            delta=v>=100?(delta>0?1:-1):v+delta>99&&by>1?99-v:delta;   /* (a flick ends at 99) */
        }
    }
    bk.turned=k+1;bk.turned_at=plat_ms();
    if(ta_on()){ta_turn(k,delta,reset);return;}
    if(dp_deep()||learn.track){dp_turn(k,delta,reset);return;}
    if(bk.module){
        if(bk.module==2)bh_change(k,delta,reset);
        if(bk.module==1)bg_change(k,delta,reset);
        if(bk.module==3)ml_change(k,delta,reset);
        if(bk.module==9)fx_change(k,delta,reset);
        if(bk.module==8)ar_change(k,delta,reset);
        if(bk.module==6||bk.module==7)mo_change(k,delta,reset);
        if(bk.module==4)so_change(k,delta,reset);
        if(bk.module==5)lv_change(k,delta,reset);
        return;
    }
    if(bk.page==BK_START){
        if(reset)return;
        bk.guard=k+1;bk.turn_at=plat_ms();
        bk_track(bk_entry[k],0);return;
    }
    if(bk.page==BK_PROJECT)return;
    if(bk.page==BK_GRID && ui.held){
        if(reset)return;
        if(!recording() && !pat_none(t) && bk.writing==cur_pat(t)+1){
            int s=step_shown(ui.held_first);
            if(step_empty(ui_step(tpat(t),s))) step_toggle(ui.held_first);
            if(dp.hold)dp_hold_turn(k,delta);
            else step_knob(k,delta);
        }
        return;
    }
    if(bk.page==BK_OVERVIEW && !k){set_tempo_x10(reset?1200:proj.tempo_x10+delta*10);return;}
    if(bk.page==BK_GRID || (bk.page==BK_OVERVIEW && k!=3)){
        if(recording())return;
        if(bk.page==BK_OVERVIEW&&k==2)k=3;
        if(reset){
            tpat_t *tp=tpat(t);
            if(!k){bk_pattern(t,0);return;}
            delta=k==1?16-tp_len(tp):k==2?TS_1-tp->scale:-tp->groove;
        }
        if(!k){bk_pattern(t,bk_pat_at(t)+(tu_two_now()?1:delta));return;}
        steps_knob(k,delta);return;
    }
    int p=bk.page==BK_OVERVIEW ? TP_LEVEL : bk_param(k);
    const uint8_t *par=proj.trk[t].par;
    const tp_info_t *info=tp_info_par(p,par);
    int value=reset ? info->def : par[p]+delta;
    if(reset&&is_drum(t)&&bk.page==BK_SOUND)
        value=DM_DEFAULT[par[TP_DRUM(sel_dsound(),DP_MODEL)]%NDM][k];
    if(tu_teaching()&&p==TP_CUT&&value<BK_DULL)value=BK_DULL;
    if(seq.rec&&playing()&&!tu_teaching())seq_rec_knob(&seq,t,p,value);   /* (a take writes the knob down, step by step) */
    cc_hand=1;
    set_tp(t,p,value);
    cc_hand=0;
}
static void bk_encoder(int i,int e)
{
    int d=e>0?1:-1;
    if(ui.ask)return;
    ui.msg_until=0;
    if((i==EN_ALGO || i==EN_PRESET) && bk_locked()){
        bk_preview_hint();return;
    }
    if(i>=EN_K1 && bk.pinned){
        bk.pinned=0;
        if(!bk.menu)bk_turn(i-EN_K1,0,1);
        return;
    }
    if(lst.open){dp_list_turn(i,e);return;}
    if(learn.track&&i<EN_K1){if(i==EN_SELECT){dp_in();learn_template(d);dp_out();}return;}
    if(bk.menu){
        int n=bk_rows();
        if(i==EN_SELECT)bk.row=(bk.row+n+d)%n;
        return;
    }
    if(ta_on()&&(i==EN_SELECT||i==EN_ALGO))return;
    if(i==EN_SELECT){
        if(bk.page==BK_START)bk.focus=(bk.focus+5+d)%5;
        else if(dp_deep())dp_step(d);
        else if(bk.module){
            if(bk.module==3||d<0)return;
            if(bk_pending()){say_no("PREVIEW","SEL TAKE / HOME BACK");return;}
            dp_step(d);
        }
        else if(ui.rec_armed){step_rec_move(d);}
        else if(bk.page==BK_GRID&&ui.held&&bk_mode()==BK_STEPS){if(!recording()&&!pat_none(sel_trk()))dp_hold(d);}
        else if(bk.page==BK_GRID){bk_drop_step();ui.bar=clampi(ui.bar+d,0,bar_last());}
        else if(bk.page==BK_PROJECT)bk_choose_slot((bk.place+NPROJ+d)%NPROJ);
        else if(bk.page==BK_SOUND||bk.page==BK_MIX)dp_step(d);
        else bk_track((sel_trk()+NTRK+d)%NTRK,1);
    }else if(i==EN_ALGO){
        bk_track((sel_trk()+NTRK+d)%NTRK,1);
    }else if(i==EN_PRESET){if(!dp_deep()||!dp_preset(d))bk_preset(d);}
    else{
        int k=i-EN_K1;
        if(bk.guard==k+1 && plat_ms()-bk.turn_at<380){bk.turn_at=plat_ms();return;}
        bk.guard=0;
        bk_turn(k,e,0);
    }
}
#include "baukasten_tutor.c"
static int tu_teaching(void) {return tu.on;}
static int tu_dancing(void) {return tu.on==TU_FINALE;}
static int tu_two_now(void) {return tu.on && tu.step==TU_PAIR;}   /* (there K1 goes on, whichever way) */
static int tu_key_route(int k) {return !tu.on || tu_key_ok(k);}
static void bk_input(void)
{
    uint32_t buttons=plat_buttons(),keys=tk_keys;
    tu_filter(&buttons,&keys);
    uint32_t change=buttons^ui.btn,kch=keys^ui.keys;
    if(change||kch){bk.guard=0;sp_in_t=ui.act_t=plat_ms();}
    ui.btn=buttons;
    if(change&buttons&HOME_BIT)bk_button(B_HOME);
    /* First consume releases with their original owner, then new buttons
     * and finally notes. */
    for(int k=0;k<NKEYS;k++)if((kch&~keys)>>k&1u)bk_key(k,0);
    ui.keys=keys;
    for(int b=0;b<NB;b++)if(b!=B_HOME && ((change&buttons)>>b&1u))bk_button(b);
    for(int k=0;k<NKEYS;k++)if((kch&keys)>>k&1u){bk_key(k,1);tk_settle(k);}
    for(int i=0;i<NE;i++){
        int e=plat_enc(i);
        if(e && !tu_enc_ok(i))tu.nope=plat_ms()|1u;
        else if(e){sp_in_t=ui.act_t=plat_ms();bk_encoder(i,e);tu_enc_done(i);}
    }
    tu_pressed(kch&keys);
    if(bk.module==2){
        if(bh.scene!=cur_scene()){if(ui.ask){ui.ask_no=0;ask_end(0);}bk_exit();say("SCENE CHANGED",0);}
        else bh_tick();
    }
    bg_tick();
    if(bk_tries(bk.module) && bk_open_on()!=sel_trk()){   /* (only FX has something on the drums) */
        bk_close();
        if((bk.module!=9&&is_drum(sel_trk()))||!bk_open())bk_exit();
    }   /* (another track: what is on that one) */
    au_tick();
    ta_tick();
    ml_tick();
    bk_turns_send();
    lv_tick();
    so_tick();
    dp_tick();
    if(seq.rec && !seq.rec_wait && !ui.dirty)mark_dirty();
    tu_tick();
    tu_show();
    bk_predict();
}
#include "baukasten_signs.c"
#include "baukasten_groove_view.c"
#include "baukasten_fx_view.c"
#include "baukasten_arp_view.c"
#include "baukasten_env_view.c"
#include "baukasten_melody_view.c"
#include "baukasten_song_view.c"
#include "baukasten_live_view.c"
#include "baukasten_view.c"
#include "baukasten_tutor_view.c"
