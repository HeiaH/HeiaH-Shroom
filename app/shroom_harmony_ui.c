// SPDX-License-Identifier: MPL-2.0
static void harmony_turn(int k,int d)
{
    harmony_init();
    hm_block_t *b = &harmony.edit;
    int group=hm_moves[b->move].group;
    switch (k) {
    case 0: b->move=(uint8_t)harmony_first(clampi(group+d,0,9)); break;
    case 1: b->move=(uint8_t)clampi(b->move+d,harmony_first(group),harmony_first(group+1)-1); break;
    case 2: b->color=(uint8_t)clampi(b->color+d,0,HM_COLORS-1); break;
    case 3: b->time=(uint8_t)clampi(b->time+d,0,HM_TIMES-1); break;
    default: b->root=(uint8_t)((b->root+12+d)%12); break;
    }
    harmony.audition=harmony.erase=0;
}
static void harmony_launch(int chain)
{
    if (chain && !proj.harmony.count) {say_no("EMPTY","W9 adds a move");return;}
    uint32_t flags=plat_lock();
    if (chain) seq.hm.queued=proj.harmony;
    else {
        seq.hm.queued.count=1;
        seq.hm.queued.block[0]=harmony.edit;
    }
    seq.hm.request=chain?HM_CHAIN:HM_MOVE;
    plat_unlock(flags);
    if (!playing()) {
        seq.song_on=0;
        engine_transport(3);
    }
}
static void harmony_key(int w,int black)
{
    harmony_init();
    hm_chain_t *c=&proj.harmony;
    hm_block_t *b=&harmony.edit;
    int i=harmony.selected;
    if (w!=10) harmony.erase=0;
    if (w!=15) harmony.audition=0;
    if (black>=0) {
        if (black<NTRK) {
            if (is_drum(black) || is_midi(black) || proj.trk[black].par[TP_ENGINE]==EG_SLICE) {
                say_no("OUTPUT","choose synth");return;
            }
            seq.hm.out=(uint8_t)(seq.hm.out==black+1?0:black+1);
            proj.hm_out=seq.hm.out;
            if (c->count) mark_dirty();
            say("CHORD OUT",LINK_NAME[seq.hm.out]);
        } else {
            /* B9/B10/B11 select V, ii V or substitute. Repeat for major/minor. */
            int first=HM_BRIDGE+2*(black-7);
            b->move=(uint8_t)(first+(b->move==first));
            b->color=0;
        }
        return;
    }
    if (w<0) return;
    if (w<HM_SLOTS) {
        if (w>=c->count) {say_no("EMPTY","W9 adds a move");return;}
        harmony.selected=(uint8_t)w;
        *b=c->block[w];
        if (playing()) harmony_launch(0);
        return;
    }
    if ((w==9 || w==10) && i>=c->count) {say_no("EMPTY","W9 adds a move");return;}
    switch (w) {
    case 8:
        if (c->count>=HM_SLOTS) {say_no("CHAIN FULL","W10 replaces");return;}
        harmony.selected=c->count;
        c->block[c->count++]=*b;
        mark_dirty();say("ADDED",hm_moves[b->move].name);break;
    case 9:
        c->block[i]=*b;mark_dirty();say("REPLACED",hm_moves[b->move].name);break;
    case 10:
        if (!harmony.erase || plat_ms()-harmony.erase_at>1800) {
            harmony.erase=1;harmony.erase_at=plat_ms();say_no("REMOVE?","tap W11 again");return;
        }
        harmony.erase=0;
        for (int j=i;j+1<c->count;j++) c->block[j]=c->block[j+1];
        c->count--;
        if (c->count) {
            if (i>=c->count) harmony.selected--;
            *b=c->block[harmony.selected];
        } else harmony.selected=0;
        mark_dirty();say("REMOVED","W14 reloads");break;
    case 11:
        set_tp(AUX_BRAIN,TP_E2,b->root);
        set_tp(AUX_BRAIN,TP_E3,hm_moves[b->move].minor?BS_MINOR:BS_MAJOR);
        say("NEW KEY",NOTE_NAME[b->root]);break;
    case 12: case 13: harmony_launch(w==13);break;
    case 14: seq.hm.request=HM_OFF;break;
    case 15:
        if (playing()) {say_no("HEAR","stop first");return;}
        if (!seq.hm.out) {say_no("OUT OFF","black key: track");return;}
        seq.hm.audition=hm_chord(*b,harmony.audition);
        harmony.audition=(uint8_t)((harmony.audition+1)%hm_moves[b->move].count);
        seq.hm.request=HM_PREVIEW;
        break;
    }
}
