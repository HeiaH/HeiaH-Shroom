// SPDX-License-Identifier: MPL-2.0
/* Live: K1 pulls the whole loop tighter and tighter, SEL lets go: on the next one everything is back at once. K2 how it gets
 * tight, K3 how many bars it still takes, K4 how many beats of silence come before it. HOME lets it go without a drop.
 * All of it is in the sequencer (app/seq/bk_song.c), which lands it on that very sixteenth; nothing of it is in the project. */
_Static_assert((int)BK_MFILT==(int)MS_MFILT,"the mix's filter in the sequencer");
static struct { uint8_t ahead,drops,fell,learnt; uint32_t t; } lv;   /* ahead: 1, 2, 4 bars (0..2); t: when it landed */
static int lv_pending(void) {return bk.module==5&&seq.lv_tense;}
static int lv_open(void)
{
    if(seq_writing()){say_no("STOP REC",0);return 0;}
    seq.lv_tense=seq.lv_arm=0;
    lv.drops=seq.lv_drops;lv.fell=0;lv.t=0;
    return 1;
}
static void lv_close(void) {seq.lv_arm=0;seq.lv_tense=0;}
static int lv_top(int k) {return k==0?100:k==1?LV_KINDS-1:2;}
static int lv_at(int k) {return !k?seq.lv_tense:k==1?seq.lv_kind:k==2?lv.ahead:seq.lv_rest;}
static int lv_span(int k) {return k?1:100;}
static void lv_change(int k,int delta,int reset)
{
    const int d=delta>0?1:-1;
    if(seq_writing()){say_no("STOP REC",0);return;}
    if(!k){
        if(!playing()){if(!tu_teaching())say_no("PRESS PLAY",0);return;}   /* (in a lesson PLAY blinks already) */
        if(seq.lv_arm)return;                              /* (it is on its way) */
        lv.learnt=1;lv.fell=0;
        seq.lv_tense=(uint8_t)(reset?0:clampi(seq.lv_tense+2*delta,0,100));
        return;
    }
    const int at=reset?k==3:clampi(lv_at(k)+d,0,lv_top(k));
    if(k==1)seq.lv_kind=(uint8_t)at;
    if(k==2)lv.ahead=(uint8_t)at;
    if(k==3)seq.lv_rest=(uint8_t)at;
}
static void lv_drop(void) {if(seq.lv_tense&&!seq.lv_arm&&playing())seq.lv_arm=(uint8_t)(1u<<lv.ahead);}
static void lv_tick(void)
{
    if(bk.module!=5||lv.drops==seq.lv_drops)return;
    lv.drops=seq.lv_drops;lv.fell=1;lv.t=plat_ms()|1u;
}
static int lv_boom(void) {return lv.t&&plat_ms()-lv.t<900u;}   /* it has just landed */
/* sixteenths until it lands, 0 none on its way */
static int lv_left(void)
{
    const int bar=(int)seq_bar_six(&pats);
    return seq.lv_arm?(seq.lv_arm-1)*bar+bar-seq.bar16:0;
}
