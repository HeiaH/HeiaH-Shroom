// SPDX-License-Identifier: MPL-2.0
/* Song: the loop becomes a whole song. MYCEL makes the parts out of it (so_ways: who plays, how it gets tight, how it
 * lands), and a row of up to eight of them is the song. The page opens with a whole one; K1 another one, K2 another way to
 * do this part, K3 its bars (down to none: it is gone), K4 what leads on. The first eight white keys are the parts there
 * are: down, one hears it, and a press on one of the other eight puts it there. Those alone go to that place. The black
 * keys take an instrument out of the part, or in. The loop stays the one loop there is: whatever is changed in it is changed
 * in every part. Tried like FX and ARP: the sequencer plays it (app/seq/bk_song.c), the project stays as it is until SEL. */
enum { SK_INTRO, SK_LOOP, SK_BUILD, SK_DROP, SK_BREAK, SK_INTER, SK_CLIMAX, SK_OUTRO, SK_KINDS };   /* as the white keys lie */
enum { SO_LENGTHS = 5, SO_LEADS = 5, SO_WAYS = 5, SO_SONGS = 5 };   /* 1, 2, 4, 8, 16 bars; nothing, a roll, a riser, both, silence */
enum { SN_OFF, SN_MINE, SN_FIRST, SN_DICE = SN_FIRST + SO_SONGS, SN_N };   /* K1: no song, one's own, MYCEL's, any */
/* A part, as the project has it: 0x80, which (3 bits), which way (3); its bars (3), what leads on (3); the instruments
 * that are the other way round than that way has them, a bit each. First byte 0: none, the song ends before it. */
typedef struct { uint8_t what, how, own; } so_part_t;
typedef struct { so_part_t p[SG_PARTS]; } so_song_t;
static struct {
    so_song_t v, was, mine;                                /* as it is tried, as the project has it, as one made it oneself */
    uint8_t song, learnt, held, way, last, pick, edit, run, put, gone;   /* held: the part under a finger, + 1; run: its end is to be heard */
    uint8_t mute, kit, playing;                            /* silent somewhere in the song */
    uint16_t dice;
    uint32_t seen, touch, none;
} so;
static so_song_t so_old;                                   /* undo's */

enum { RK = 1, RB = 2, RC = 4, RT = 8, RALL = 15 };        /* the drums, the bass, chords, tunes */
/* who plays in the first half and in the second, the kits' sounds that don't, and SX_*. The first five of Break are the
 * quiet parts MYCEL 0.10.0 had */
#define SO_NOKICK 1u
#define SO_HATS 3u                                         /* (no kick, no snare) */
static const struct { uint8_t a, b, kit_a, kit_b, x; } so_ways[SK_KINDS][SO_WAYS] = {
    [SK_INTRO] = {{RC, RC|RK, 0, SO_NOKICK, 0}, {RK, RK|RB, SO_HATS, 0, 0}, {RC|RT, RC|RT|RK, 0, SO_NOKICK, 0}, {RT, RT|RC, 0, 0, 0}, {RK, RK, SO_NOKICK, 0, 0}},
    [SK_LOOP] = {{RALL, RALL, 0, 0, 0}, {RALL&~RT, RALL, 0, 0, 0}, {RALL&~RC, RALL&~RC, 0, 0, 0}, {RK|RB, RALL, 0, 0, 0}, {RALL&~RB, RALL, 0, 0, 0}},
    [SK_BUILD] = {{RALL, RALL, 0, 0, 1}, {RALL&~RB, RALL&~RB, SO_NOKICK, SO_NOKICK, 3}, {RALL, RALL, 0, 0, 2}, {RALL, RALL, 0, 0, 4}, {RC, RC|RT, 0, 0, 1}},
    [SK_DROP] = {{RALL, RALL, 0, 0, SX_LAND}, {RALL&~RT, RALL, 0, 0, SX_LAND}, {RK|RB, RK|RB|RC, 0, 0, SX_LAND}, {RK|RB, RK|RB, 0, 0, SX_LAND}, {RALL&~RC, RALL, 0, 0, SX_LAND}},
    [SK_BREAK] = {{RALL&~RK, RALL&~RK, 0, 0, 0}, {RC, RC, 0, 0, 0}, {RALL, RALL, SO_NOKICK, SO_NOKICK, 0}, {RT, RT, 0, 0, 0}, {RK, RK, 0, 0, 0}},
    [SK_INTER] = {{RT, RT|RB, 0, 0, 0}, {RB|RC, RB|RC, 0, 0, 0}, {RK|RT, RK|RT, SO_NOKICK, SO_NOKICK, 0}, {RK|RB, RK|RB, 0, SO_HATS, 0}, {RC|RT, RC|RT, 0, 0, 0}},
    [SK_CLIMAX] = {{RALL, RALL, 0, 0, SX_LAND|SX_HATS}, {RALL, RALL, 0, 0, SX_LAND|SX_FLOOR}, {RALL&~RT, RALL, 0, 0, SX_LAND|SX_HATS}, {RALL&~RC, RALL, 0, 0, SX_LAND|SX_FLOOR}, {RALL, RALL, 0, 0, SX_LAND}},
    [SK_OUTRO] = {{RK|RB|RC, RC, 0, 0, SX_END}, {RC|RT, RC, 0, 0, SX_END}, {RK|RB, RK, 0, SO_HATS, SX_END}, {RT, RT, 0, 0, SX_END}, {RALL&~RT, RK, 0, SO_NOKICK, SX_END}}};
#define SO_P(kind, way, half) (uint8_t)((kind)|(way)<<3|(half)<<6)   /* half: half as long as the big ones */
static const uint8_t so_songs[SO_SONGS][SG_PARTS] = {     /* 0xFF: over */
    {SO_P(SK_INTRO,0,1), SO_P(SK_BUILD,0,1), SO_P(SK_DROP,0,0), SO_P(SK_BREAK,0,1), SO_P(SK_BUILD,1,1), SO_P(SK_CLIMAX,0,0), SO_P(SK_OUTRO,0,1), 0xFF},
    {SO_P(SK_INTRO,1,1), SO_P(SK_BUILD,1,1), SO_P(SK_DROP,0,0), SO_P(SK_OUTRO,1,1), 0xFF, 0xFF, 0xFF, 0xFF},
    {SO_P(SK_INTRO,4,1), SO_P(SK_LOOP,1,0), SO_P(SK_BREAK,1,1), SO_P(SK_BUILD,4,1), SO_P(SK_DROP,2,0), SO_P(SK_INTER,1,1), SO_P(SK_CLIMAX,1,0), SO_P(SK_OUTRO,2,1)},
    {SO_P(SK_INTRO,2,1), SO_P(SK_LOOP,0,0), SO_P(SK_INTER,0,1), SO_P(SK_LOOP,2,0), SO_P(SK_BREAK,2,1), SO_P(SK_CLIMAX,4,0), SO_P(SK_OUTRO,1,1), 0xFF},
    {SO_P(SK_DROP,0,0), SO_P(SK_BREAK,3,1), SO_P(SK_BUILD,3,1), SO_P(SK_DROP,1,0), SO_P(SK_INTER,4,1), SO_P(SK_BUILD,2,1), SO_P(SK_CLIMAX,1,0), SO_P(SK_OUTRO,0,1)}};

static int tu_teaching(void);
static int tu_dancing(void);
static int ta_round(hm_block_t b);
static hm_block_t ta_chords(void);
static int so_on(so_part_t p) {return p.what>>7;}
static int so_kind(so_part_t p) {return p.what&7;}
static int so_way(so_part_t p) {const int w=p.what>>3&7;return w<SO_WAYS?w:0;}
static int so_len(so_part_t p) {const int l=p.how&7;return l<SO_LENGTHS?l:SO_LENGTHS-1;}
static int so_bars(so_part_t p) {return 1<<so_len(p);}
static int so_lead(so_part_t p) {const int l=p.how>>3&7;return l<SO_LEADS?l:0;}
static so_part_t so_make(int kind,int way,int len,int lead) {return (so_part_t){(uint8_t)(0x80|kind|way<<3),(uint8_t)(len|lead<<3),0};}
static int so_count(const so_song_t *s) {int n=0;while(n<SG_PARTS&&so_on(s->p[n]))n++;return n;}
static int so_n(void) {return so_count(&so.v);}
static int so_had(void) {return so_on(so.was.p[0]);}
/* in the project: the bytes of its eight weave patterns MYCEL has no other use for (all 0: no song). MYCEL 0.10.0 had two
 * in the first of them, never with 0x80: its quiet part and the whole loop, which still sound as they did */
static void so_read(so_song_t *s)
{
    static const uint8_t quiet[8]={0,2,0,1,3,4,0,0};
    for(int i=0;i<SG_PARTS;i++)memcpy(&s->p[i],pats.weave[i].rsv,sizeof s->p[i]);
    const uint8_t a=s->p[0].what,b=s->p[0].how;
    if(!(a&0x80)){
        memset(s,0,sizeof *s);
        if(!(a&7))return;
        s->p[0]=so_make(SK_BREAK,quiet[a&7],b&7,a>>4&3);
        s->p[1]=so_make(SK_LOOP,0,b>>4&7,0);
        return;
    }
    memset(&s->p[so_count(s)%SG_PARTS],0,so_count(s)<SG_PARTS?(size_t)(SG_PARTS-so_count(s))*sizeof *s->p:0);
}
static int so_role(int t)                                  /* which of the four it is */
{
    int role=role_at(t);
    if(proj.local[cur_scene()].degrees){
        if(proj.hm_out==t+1)role=ROLE_CHORD;
        if(proj.band.bass==t+1)role=ROLE_BASS;
    }
    return is_drum(t)?RK:role==ROLE_BASS?RB:role==ROLE_LEAD||role==ROLE_PLUCK||role==ROLE_FX?RT:RC;
}
static uint8_t so_notes[3];                                /* the tracks one hears in the loop; without the kick; without kick and snare */
static int so_loop(void) {return so_notes[0];}
static void so_look(void)
{
    const unsigned n=sb_sources();
    for(int i=0;i<3;i++)so_notes[i]=(uint8_t)(n>>8*i&~seq.mute);
}
static unsigned so_hears(const sg_part_t *o,int h) {return so_notes[o->kit[h]==SO_HATS?2:o->kit[h]?1:0]&~o->mute[h]&255u;}   /* the tracks */
/* the part for the sequencer. 0: this loop can't do it that way (nothing would be left; or nothing would be gone from it) */
static int so_real(so_part_t p,sg_part_t *o)
{
    const int kind=so_kind(p),w=so_way(p);
    int ok=1,less=0;
    *o=(sg_part_t){.bars=(uint8_t)so_bars(p),.lead=(uint8_t)so_lead(p),.x=so_ways[kind][w].x};
    if(o->lead>3)o->lead=SG_REST;
    for(int h=0;h<2;h++){
        const int who=h?so_ways[kind][w].b:so_ways[kind][w].a;
        o->kit[h]=h?so_ways[kind][w].kit_b:so_ways[kind][w].kit_a;
        for(int t=0;t<NTRK;t++)if(!(so_role(t)&who))o->mute[h]|=(uint8_t)(1u<<t);
        ok&=so_hears(o,h)!=0;
        less|=so_hears(o,h)!=so_notes[0]||(o->kit[h]&&so_notes[o->kit[h]==SO_HATS?2:1]!=so_notes[0]);
    }
    for(int h=0;h<2&&!ok;h++)if(so_hears(o,h)){            /* one half alone will do */
        o->mute[!h]=o->mute[h];o->kit[!h]=o->kit[h];
        break;
    }
    if(!so_hears(o,0))o->mute[0]=o->mute[1]=o->kit[0]=o->kit[1]=0;   /* else it is the whole loop */
    if(kind==SK_BREAK||kind==SK_INTER||kind==SK_INTRO||kind==SK_OUTRO)ok&=less;
    for(int t=0;t<NTRK;t++)if(p.own>>t&1u){                /* one's own: silent if it plays anywhere in it, else playing all along */
        const unsigned b=1u<<t;
        if(o->mute[0]&o->mute[1]&b){o->mute[0]&=(uint8_t)~b;o->mute[1]&=(uint8_t)~b;}
        else{o->mute[0]|=(uint8_t)b;o->mute[1]|=(uint8_t)b;}
    }
    return ok;
}
/* the next way this loop has for it, up or down; the same: there is none */
static int so_next_way(so_part_t p,int d,int round)
{
    int w=so_way(p);
    sg_part_t o;
    for(int i=0;i<SO_WAYS;i++){
        w+=d;
        if(round)w=(w+SO_WAYS)%SO_WAYS;
        if(w<0||w>=SO_WAYS)break;
        p.what=(uint8_t)((p.what&~0x38)|w<<3);p.own=0;
        if(so_real(p,&o))return w;
    }
    return -1;
}
static so_part_t so_fit(so_part_t p)                       /* a way this loop has, that one if it can */
{
    sg_part_t o;
    const int w=so_real(p,&o)?-1:so_next_way(p,1,1);
    if(w>=0)p.what=(uint8_t)((p.what&~0x38)|w<<3);
    return p;
}
/* as long as the chords, at least four bars; the big parts twice that. In the tutorial it is all shorter */
static int so_unit(void)
{
    const int round=ta_round(ta_chords());
    return tu_teaching()?1:round>4?3:2;
}
static int so_first_len(int kind) {return so_unit()+(kind==SK_DROP||kind==SK_CLIMAX||kind==SK_LOOP);}
static int so_first_lead(int kind) {return kind==SK_BUILD?4:kind==SK_BREAK||kind==SK_INTER||kind==SK_INTRO?2:0;}
static unsigned so_roll(void) {so.dice=(uint16_t)(so.dice*25173u+13849u);return so.dice>>4;}
static void so_suggest(int song)                           /* a whole one: one of MYCEL's, or any */
{
    if(song==SN_DICE)so.dice^=(uint16_t)plat_ms();
    const uint8_t *row=so_songs[song==SN_DICE?so_roll()%SO_SONGS:(unsigned)(song-SN_FIRST)%SO_SONGS];
    memset(&so.v,0,sizeof so.v);
    if(tu_teaching()&&song==SN_FIRST)row=so_songs[1];      /* (the short one) */
    for(int i=0;i<SG_PARTS&&row[i]!=0xFF;i++){
        int kind=row[i]&7,way=row[i]>>3&7;
        if(song==SN_DICE){
            if(kind==SK_BREAK||kind==SK_INTER)kind=so_roll()&1u?SK_BREAK:SK_INTER;
            way=(int)(so_roll()%SO_WAYS);
        }
        const int next=i<SG_PARTS-1&&row[i+1]!=0xFF?row[i+1]&7:SK_KINDS;
        const int lead=(kind==SK_INTRO||kind==SK_BREAK||kind==SK_INTER)&&next==SK_BUILD?0:so_first_lead(kind);   /* (that rises by itself) */
        so.v.p[i]=so_fit(so_make(kind,way,so_unit()+!(row[i]>>6&1),lead));
    }
}
static void so_send(int jump)                              /* to the sequencer, and where it goes from now */
{
    sg_part_t o[SG_PARTS];
    const int n=so_loop()?so_n():0,teach=tu_teaching();
    unsigned mute=0,kit=0;
    memset(o,0,sizeof o);
    for(int i=0;i<n;i++){
        so_real(so.v.p[i],&o[i]);
        if(teach)o[i].x&=(uint8_t)~SX_END;                 /* (there it goes round) */
        mute|=o[i].mute[0]|o[i].mute[1];kit|=o[i].kit[0]|o[i].kit[1];
    }
    const uint32_t f=plat_lock();
    memcpy(seq.sg,o,sizeof o);
    seq.sg_n=(uint8_t)n;
    seq.sg_round=(uint8_t)clampi(ta_round(ta_chords()),0,16);
    if(playing()&&jump)seq.sg_jump=(uint8_t)jump;
    plat_unlock(f);
    so.mute=(uint8_t)mute;so.kit=(uint8_t)kit;
    so.seen=plat_ms();
}
static int so_pending(void) {return bk.module==4&&memcmp(&so.v,&so.was,sizeof so.v)!=0;}
static void so_begin(void)                                 /* what the project has */
{
    so_read(&so.was);so.v=so.mine=so.was;
    so.song=so_had()?SN_MINE:SN_OFF;
    so.touch=0;so.held=0;seq.sg_try=0;
    so_look();so_send(0);
}
static int so_open(void)
{
    if(seq_writing()){say_no("STOP REC",0);return 0;}
    so.pick=so.gone=0;
    so_begin();
    if(!so_had()&&so_loop()){so.song=SN_FIRST;so_suggest(SN_FIRST);so_send(1);}   /* (it answers at once) */
    return 1;
}
static void so_close(void)                                 /* what isn't taken is gone */
{
    seq.sg_try=so.held=0;so.pick=0;so.touch=0;
    if(so_pending())so_begin();
}
static int so_fresh(void) {return so.touch&&plat_ms()-so.touch<4000u;}   /* worked on a moment ago: it stays the one */
static int so_cur(void)                                    /* the part the knobs and the black keys are about */
{
    const int n=so_n();
    const int i=so_fresh()?so.edit:playing()&&!seq.sg_hold?seq.sg_at:so.pick;
    return clampi(i,0,n?n-1:0);
}
/* The whole loop stays while one works on something a part leaves out, while recording, and in Live */
static void so_tick(void)
{
    const int t=bk.module==2?proj.hm_out-1:sel_trk(),mine=bk.module==4;
    const int work=bk.module&&!mine ? bk.module!=5 : !mine&&(bk.page==BK_GRID||bk.page==BK_SOUND);
    seq.sg_hold=(uint8_t)(recording()||bk.module==5||tu_dancing()||(work&&(so.kit||(t>=0&&so.mute>>t&1u))));
    seq.sg_stay=(uint8_t)(mine&&(so.held||(so_fresh()&&!so.run)));   /* (it goes round as long as one works on it) */
    if(so.playing&&!playing())so.pick=0;                   /* (over, or stopped: from the start) */
    so.playing=(uint8_t)playing();
    seq.sg_from=mine?so.pick:0;
    if(plat_ms()-so.seen>400u){                            /* (a track more, a track silent: other parts of it) */
        if(mine){so_look();so_send(0);}else so_begin();
    }
}
static void so_mine(void) {so.mine=so.v;so.song=SN_MINE;}
static void so_work(int i,int run) {so.edit=(uint8_t)i;so.run=(uint8_t)run;so.touch=plat_ms()|1u;if(!playing())so.pick=(uint8_t)i;}
/* K1..K4 as numbers, and how far they go */
static int so_top(int k) {return k==0?SN_N-1:k==1?SO_WAYS-1:k==2?SO_LENGTHS-tu_teaching():SO_LEADS-1;}
static int so_at(int k)
{
    const so_part_t p=so.v.p[so_cur()];
    return k==0?so.song:!so_n()?0:k==1?so_way(p):k==2?so_len(p)+1:so_lead(p);
}
static void so_change(int k,int delta,int reset)
{
    const int d=delta>0?1:-1;
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(!so_loop()){say_no("PLAY FIRST","so there is a loop");return;}
    if(!k){
        int at=reset?SN_OFF:so.song+d;
        if(at==SN_MINE&&!so_on(so.mine.p[0]))at+=reset?0:d;
        so.learnt=1;
        if(at<0||(at>=SN_N&&so.song!=SN_DICE))return;
        if(at>SN_DICE)at=SN_DICE;                          /* (the dice: every click another one) */
        so.song=(uint8_t)at;so.touch=0;so.pick=0;
        if(at==SN_OFF)memset(&so.v,0,sizeof so.v);
        else if(at==SN_MINE)so.v=so.mine;
        else so_suggest(at);
        so_send(1);
        return;
    }
    if(!so_n()){say_no("TURN SONG",0);return;}
    const int i=so_cur();
    so_part_t *p=&so.v.p[i];
    const int kind=so_kind(*p);
    if(k!=2)so.gone=0;
    if(k==1){
        const int w=reset?0:so_next_way(*p,d,0);
        if(w>=0){p->what=(uint8_t)((p->what&~0x38)|w<<3);p->own=0;}
        if(reset)*p=so_fit(*p);
    }else if(k==2){
        if(so.gone&&plat_ms()-so.none<700u&&d<0){so.none=plat_ms();return;}   /* (one goes, not the next one with it) */
        so.gone=0;
        const int l=reset?so_first_len(kind):so_len(*p)+d;
        if(l<0&&!tu_teaching()){
            if(so_n()<2)return;
            for(int j=i;j<SG_PARTS-1;j++){const so_part_t n=so.v.p[j+1];so.v.p[j]=n;}
            memset(&so.v.p[SG_PARTS-1],0,sizeof *p);
            so.gone=1;so.none=plat_ms();
        }else p->how=(uint8_t)((p->how&~7)|clampi(l,0,SO_LENGTHS-1));
    }else p->how=(uint8_t)((p->how&7)|clampi(reset?so_first_lead(kind):so_lead(*p)+d,0,SO_LEADS-1)<<3);
    const int at=clampi(i,0,so_n()-1),there=playing()&&seq.sg_at==at;
    so_mine();
    so_work(at,k==3);
    so_send(k==3?SG_LAST|(at+1):!there||so.gone?at+1:0);   /* (there at once, where it is heard) */
}
/* ---- the keys */
static void so_let(void) {so.held=0;seq.sg_try=0;}
static void so_try(int kind)                               /* down: it is heard; the same one again: another way */
{
    so_part_t p=so_make(kind,0,1,0);
    if(so.last==kind+1){
        p.what=(uint8_t)(p.what|so.way<<3);
        const int w=so_next_way(p,1,1);
        if(w>=0)so.way=(uint8_t)w;
    }else so.way=(uint8_t)so_way(so_fit(p));
    so.last=so.held=(uint8_t)(kind+1);
    p=so_make(kind,so.way,1,0);
    sg_part_t o;
    so_real(p,&o);
    const uint32_t f=plat_lock();
    seq.sg[SG_PARTS]=o;
    seq.sg_try=1;
    plat_unlock(f);
}
static void so_put(int at)
{
    const int n=so_n(),kind=so.held-1;
    if(at>n)at=n;                                          /* (no gaps) */
    const int len=at<n?so_len(so.v.p[at]):so_first_len(kind);
    so.v.p[at]=so_make(kind,so.way,len,so_first_lead(kind));
    so_mine();
    so.put=1;
    so_work(at,0);
    so_let();
    so_send(at+1);
}
static void so_key(int w,int b,int on)
{
    if(!on){if(w>=0&&so.held==w+1)so_let();return;}
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(!so_loop()){say_no("PLAY FIRST","so there is a loop");return;}
    const int n=so_n();
    if(w>=0&&w<8){so_try(w);return;}
    if(w>=8){
        if(so.held){so_put(w-8);return;}
        if(w-8>=n){say("HOLD W1-8",0);return;}
        so.put=1;
        if(playing()){so.touch=0;so_send(w-7);}            /* from there on */
        else{so.touch=0;so.pick=(uint8_t)(w-8);}
        return;
    }
    if(b<0||b>=NTRK||!n)return;
    const int i=so_cur();
    so_part_t p=so.v.p[i];
    sg_part_t o;
    p.own^=(uint8_t)(1u<<b);
    so_real(p,&o);
    if(!(so_notes[0]>>b&1u)||!(so_notes[0]&~o.mute[0])||!(so_notes[0]&~o.mute[1])){say_no("LAST ONE",0);return;}   /* (someone has to play) */
    so.v.p[i]=p;
    so_mine();
    so_work(i,0);
    so_send(playing()&&seq.sg_at!=i?i+1:0);
}
static int so_plays(int i,int t)                           /* in that part: 0 not at all, 1 somewhere, 2 all of it */
{
    sg_part_t o;
    so_real(so.v.p[i],&o);
    return !(o.mute[0]>>t&1u)+!(o.mute[1]>>t&1u);
}
static int so_light(int w,int b)                           /* a key's lamp */
{
    const int n=so_n(),i=so_cur();
    if(w>=0&&w<8)return so.held?so.held==w+1?3:1:n&&so_kind(so.v.p[i])==w?3:1;
    if(w>=8)return w-8<n?w-8==i?3:2:w-8==n?1:0;
    return b<0||b>=NTRK||!n||!(so_notes[0]>>b&1u)?0:so_plays(i,b)?3:1;
}
static void so_swap(void)
{
    for(int i=0;i<SG_PARTS;i++)swap_bytes(pats.weave[i].rsv,&so_old.p[i],sizeof so_old.p[i]);
}
static void so_take(void)
{
    if(seq_writing()){say_no("STOP REC",0);return;}
    undo_run(U_PARTS,0,0,0,0);
    for(int i=0;i<SG_PARTS;i++){
        memcpy(&so_old.p[i],pats.weave[i].rsv,sizeof so_old.p[i]);
        memcpy(pats.weave[i].rsv,&so.v.p[i],sizeof so.v.p[i]);
    }
    so.was=so.mine=so.v;
    so.song=so_had()?SN_MINE:SN_OFF;
    mark_dirty();
    say("TAKEN","HOME+REC UNDO");
}
