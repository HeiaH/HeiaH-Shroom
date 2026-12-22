// SPDX-License-Identifier: MPL-2.0
'use strict'
const assert=require('node:assert/strict')
const K=require('./kern.js'),D=require('./doors.js')
const init=()=>K.initial(D)
const down=id=>({type:'down',id}),up=id=>({type:'up',id})
const turn=(id,delta=1)=>({type:'turn',id,delta})
const home=(id,reverse=false)=>[down('HOME'),down(id),...reverse?[up('HOME'),up(id)]:[up(id),up('HOME')]]
const pref=(id,value=true)=>({type:'prefs',id,value})
const clock={type:'clock',chance:0}
const run=(s,...events)=>events.flat(Infinity).reduce((s,e)=>typeof e==='string'?run(s,down(e),up(e)):K.step(s,e).state,s)
const start=(...events)=>run(init(),...events)
const eq=assert.deepStrictEqual
let count=0
function test(label,fn){fn();console.log('ok',++count,label)}
function levels(s){
  const m=K.lights(s)
  eq(m.mode,K.owner(s));eq(m.levels.length,27)
  assert(m.levels.every(v=>Number.isInteger(v)&&v>=0&&v<=3))
  return m.levels
}
test('pure reducer, 27 keys F3 to G5, all start encoders and resume',()=>{
  const s=init(),old=JSON.stringify(s)
  eq(run(s,turn('K3')),run(s,turn('K3')))
  eq(JSON.stringify(s),old)
  eq(new Set(K.keys).size,27)
  K.entry.forEach((v,i)=>eq(start(turn('K'+(i+1))).t,v))
  eq(start('SEL').page,1);eq(start(turn('SELECT',-1),'SEL').t,2)
})
test('Ä1 HOME dismisses one layer. Direct module changes retain the core page',()=>{
  let s=start('EDIT',home('W2'),'SEL',home('W1'),'SEL','SEL')
  eq(s.door,0);eq(s.overlay.title,'Module')
  s=run(s,'HOME');eq(s.door,0)
  s=run(s,'HOME');eq([s.door,s.page],[null,3])
  s=run(s,'HOME');eq([s.page,s.pinned],[1,false])
  eq(run(s,'HOME','B7').t,6)
  eq(run(s,down('HOME'),{type:'hold'},up('HOME')).pinned,false)
})
test('Ä2 W1..5 and four dark buttons open only doors. Cancel, add, hide and show all',()=>{
  for(const [i,d] of D.entries()){
    const combo=i<5?home(d.button):d.button
    let s=start('SEQ',combo)
    eq(s.overlay.kind,'ask');eq(run(s,'HOME').visible,[])
    s=run(s,'SEL');eq(s.door,i);eq(K.status(s,d.group),1)
    eq(run(s,combo).loan,true)
    eq(run(s,combo,combo).loan,false)
    eq(run(s,'SEL','SEL').door,null)
    eq(run(s,'SEL','SEL').visible,[])
    eq(run(s,'HOME').page,2)
  }
  eq(start('SEL','SEL','SEL',turn('SELECT',-1),'SEL').visible,[0,1,2,3,4,5])
  for(const k of ['SEL','GLO','SEQ','SAVE','EDIT','ARP','ENV','FX','LFO']){
    const s=start('EDIT',home(k))
    assert(s.overlay||s.page===3);eq(s.t,0)
  }
})
test('Ä3 + Ä4 SEQ changes ownership immediately, optional drum entry and SEL comparison',()=>{
  for(const t of [0,1,4])for(const old of [true,false])for(const hold of [true,false]){
    let s=start('SEL',turn('ALGO',t),pref('drumSteps',old),pref('selHold',hold),'SEQ')
    const entry=!t&&old
    eq(s.loan,entry)
    if(hold){
      eq(run(s,down('SEL')).loan,!entry)
      eq(run(s,down('SEL'),'W1',up('SEL')).loan,entry)
    }else{
      eq(run(s,'SEQ').loan,!entry)
      eq(run(s,'SEQ','SEQ').loan,entry)
    }
  }
  let s=start('SEQ','SEQ','B2','W3')
  eq(K.rows(s)[0].key,1)
  s=run(s,down('W3'),turn('K1',-10),turn('K2',2),turn('K3',-40),turn('K4'),up('W3'))
  eq(K.rows(s)[0],{at:2,key:2,vel:75,len:3,chance:60})
  eq(run(s,'EDIT').loan,false)
  eq(start('GLO','GLO','B4').p.tracks[3].mute,true)
  eq(start('GLO',turn('ALGO',3),turn('K4',-9)).p.tracks[3].volume,65)
})
test('SEL hold releases without a stray list or loan, including mixed drum entry and track recall',()=>{
  for(const old of [true,false]){
    const grid=start(pref('selHold'),pref('drumSteps',old),'SEQ')
    eq(run(grid,'SEQ').loan,old)
    eq(run(grid,home('B2'),home('B1')).loan,old)
    for(const button of ['SEQ','GLO']){
      const page=run(grid,button)
      for(const path of [[down('SEL'),button,up('SEL')],[down('SEL'),turn('K1'),up('SEL')]]){
        const s=run(page,path)
        eq(s.overlay,null);eq(K.owner(s),K.owner(page))
      }
      assert(run(page,'SEL').overlay)
    }
  }
  for(const first of [true,false]){
    const s=start(pref('selHold'),'EDIT',home('W1'),'SEL',down('SEL'),down('HOME'),
      first?[up('HOME'),up('SEL')]:[up('SEL'),up('HOME')])
    eq(s.overlay,null);eq(s.door,null);eq(s.page,3);eq(s.loan,false)
  }
  for(const key of ['W1','W2','W3'])for(const first of [true,false]){
    const s=start(pref('selHold'),'SAVE','SAVE',down('SEL'),key,
      first?['HOME',up('SEL')]:[up('SEL'),'HOME'])
    eq(s.overlay,null);eq(K.owner(s),'play');eq(s.page,5)
  }
  const slots=start(pref('selHold'),'SAVE','SAVE',down('SEL'),'W2',up('SEL'))
  eq(slots.overlay.title,'Slot 2')
  eq(K.owner(run(slots,'HOME')),'play')
})
test('Ä5 REC waits for the first note and overdubs during playback, Undo + Redo',()=>{
  let s=start('SEL','REC')
  eq([s.rec,s.play],[true,false])
  s=run(s,down('W3'),clock,clock,up('W3'),'REC')
  eq([s.play,s.rec,K.rows(s)[0].len],[true,false,2])
  s=run(s,'REC','B4','REC')
  eq(K.rows(s).length,2)
  eq(K.rows(run(s,home('REC'))).length,1)
  eq(K.rows(run(s,home('REC'),home('PLAY'))),K.rows(s))
  eq(run(s,'PLAY').play,false)
})
test('overdub and manual W6 at all 16 playback positions survive SAVE and reload',()=>{
  for(let at=0;at<16;at++){
    const s=start(turn('K3'),'REC','W2','REC',Array(at).fill(clock),'REC','B3','REC','PLAY',
      'EDIT',turn('PRESETS'),turn('K1'),'SEQ','W3','SEQ','W6',down('W6'),turn('K2'),up('W6'))
    const saved=K.step(s,down('SAVE')).actions.find(a=>a.type==='store')
    const notes=K.initial(D,saved.data).p.tracks[4].patterns[0]
    eq(notes.map(n=>[n.at,n.key,n.len]),[[0,2,1],[at,5,1],[5,4,2]])
  }
})
test('Ä6 SAVE restores full data, slot copy and overwrite cancel, independent visibility',()=>{
  const s=start('EDIT',turn('K1',-15),turn('PRESETS'),'REC','W3','REC',home('W4'),'SEL','HOME')
  const save=K.step(s,down('SAVE'))
  eq(save.state.dirty,false)
  const data=save.actions.find(a=>a.type==='store').data
  eq(K.initial(D,data).p,s.p)
  eq(K.initial(D,data).visible,[3])
  let a=run(save.state,up('SAVE'),'SAVE','W2','SEL')
  eq(a.current,1);eq(a.slots[1],s.p)
  a=run(a,'W1',turn('SELECT'),'SEL');eq(a.overlay.kind,'confirm')
  eq(run(a,'HOME').current,1)
  eq(run(a,'HOME','W1','SEL').current,0)
  eq(run(a,{type:'ram'}).ram,true)
  const mine=start('EDIT',turn('PRESETS'),turn('K2',8),'SEL','SEL',turn('PRESETS',2))
  eq([K.track(mine).preset,K.track(mine).voice,K.tone(mine)[1]],[3,1,48])
  eq(K.track(run(mine,turn('PRESETS'))).voice,undefined)
})
test('Ä7 example still sounds after hiding. No brightness pulse on free keys',()=>{
  let s=start('SEL','SEL',turn('SELECT'),'SEL')
  eq(K.status(s,1),2)
  const before=K.step(s,down('PLAY')).actions
  const p=s.p
  s=run(s,home('W2'),'SEL','HOME','SEL','SEL',turn('SELECT'),'SEL')
  eq(s.p,p);eq(K.status(s,1),2);eq(K.step(s,down('PLAY')).actions,before)
  eq(levels(s),Array(27).fill(1))
  const card=levels(run(s,'HOME'))
  eq(card[K.keys.indexOf('W2')],2)
  eq(card[K.keys.indexOf('W1')],0)
})
test('Ä8 HOME + knob resets its own value even on the pinned map',()=>{
  for(let i=1;i<=4;i++){
    const k='K'+i, s=start(turn('K2'),'EDIT'), turned=run(s,turn(k,5))
    assert.notDeepEqual(turned.p,s.p)
    eq(run(turned,down('HOME'),turn(k),up('HOME')).p,s.p)
    const pinned=start(turn('K2'),turn(k,1),'HOME',turn(k))
    eq(pinned.t,1);eq(pinned.pinned,false)
    eq(K.knobs(pinned)[i-1][1],K.knobs(pinned)[i-1][4])
  }
})
test('HOME track, copy, paste, double, list clear, per-track page, undo sound and knobs',()=>{
  for(let i=0;i<8;i++)eq(start(home('B'+(i+1),true)).t,i)
  let s=start('SEQ','SEQ','W1','W9',home('B9'),home('B2'),home('B10'),home('B11'))
  eq(K.rows(s).map(n=>n.at),[0,8,16,24]);eq(K.track(s).length,32)
  eq(run(s,home('B1')).page,2)
  s=run(s,'SEQ','SEL','SEL')
  eq(K.rows(s),[]);eq(K.rows(run(s,home('REC'))).length,4)
  const a=start('EDIT')
  for(const id of ['K1','K2','K3','K4','PRESETS']){
    const b=run(a,turn(id))
    eq(run(b,home('REC')).p,a.p)
    eq(run(b,home('REC'),home('PLAY')).p,b.p)
  }
})
test('27 playable keys on every core page and door, all tracks. Either release order and focus loss',()=>{
  const paths=[[],['SEL'],['SEQ'],['EDIT'],['GLO'],[pref('selHold'),'SAVE','SAVE'],['EDIT','SEL'],['EDIT',home('W2')],...D.map((d,i)=>[i<5?home(d.button):d.button,'SEL'])]
  for(let t=0;t<8;t++)for(const path of paths){
    let s=t?start(home('B'+(t+1))):init()
    s=run(s,path)
    eq(s.t,t)
    if(s.loan)s=run(s,'HOME')
    eq(K.owner(s),'play')
    for(const id of K.keys){
      const on=K.step(s,down(id))
      eq(on.actions.find(a=>a.type==='hit').t,t)
      eq(on.state.p,s.p)
      eq(levels(on.state)[K.keys.indexOf(id)],3)
      const off=K.step(on.state,up(id))
      assert(off.actions.some(a=>a.type==='off'&&a.id===id))
    }
  }
  for(const key of ['W1','B1'])for(const page of ['EDIT','GLO','SEQ','FX','SAVE','HOME'])for(const first of [true,false]){
    const s=start('SEL',down(key),down(page))
    const result=run(s,up(first?key:page),up(first?page:key))
    eq(result.held,{});eq(result.pressed,{})
    const lost=K.step(s,{type:'blur'})
    eq(lost.state.held,{});assert(lost.actions.some(a=>a.type==='stop'))
  }
})
test('held note still belongs to original track during a HOME shortcut, release and clock',()=>{
  for(const first of [true,false]){
    let s=start(turn('K3'),'REC',down('W5'),down('HOME'),down('B6'))
    eq(s.t,5)
    eq(s.held.W5.t,4)
    eq(levels(s)[K.keys.indexOf('B6')],3)
    const snapshot=JSON.stringify(s)
    const next=run(s,clock,clock)
    eq(JSON.stringify(s),snapshot)
    const after=run(next,up(first?'B6':'HOME'),up(first?'HOME':'B6'))
    const out=K.step(after,up('W5'))
    eq(out.actions,[{type:'off',id:'W5'}])
    eq(out.state.p.tracks[4].patterns[0][0].len,2)
    eq(K.rows(out.state),[])
    eq(out.state.held,{})
  }
})
test('HOME bound for reachable navigation classes including questions and loans',()=>{
  // Collapse numeric sound, transport and track values which do not add a HOME layer.
  // Exercise every core/door pair, every list position and all compare settings.
  let checked=0
  function verify(s){
    levels(s)
    let n=0
    while((s.page!==1||s.overlay||s.door!==null||s.loan||K.desk(s))&&n++<3)s=run(s,'HOME')
    assert(n<=3&&!s.overlay&&s.door===null&&!s.loan&&!K.desk(s)&&s.page===1)
    checked++
  }
  for(const hold of [false,true])for(const drum of [false,true]){
    const initEvents=[pref('selHold',hold),pref('drumSteps',drum)]
    for(const p of [[],['SEL'],['EDIT'],['SEQ'],['SEQ','SEQ'],['GLO'],['GLO','GLO'],['SAVE','SAVE']]){
      const base=start(initEvents,p)
      verify(base)
      for(const path of [[],...D.map((d,i)=>i<5?home(d.button):[d.button])]){
        const ask=run(base,path)
        verify(ask)
        const s=path.length?run(ask,'SEL'):base
        verify(s);verify(run(s,path))
        const l=run(s,'SEL')
        verify(l)
        if(l.overlay)for(let i=0;i<l.overlay.items.length;i++)verify(run(l,turn('SELECT',i),'SEL'))
      }
    }
  }
  console.log(checked,'navigation checks')
})
test('recording rounds to the nearest step, plays an early stroke once and clicks only while REC is on',()=>{
  const base=start('SEL',turn('ALGO'),'PLAY','REC',clock,clock,clock)
  const hit=(s,phase)=>K.step(s,{...down('W1'),phase})
  for(const [phase,at] of [[0,3],[.4,3],[.6,4],[.95,4]]){
    const s=hit(base,phase).state
    eq(K.rows(s).map(n=>n.at),[at])
    const next=K.step(s,clock)
    eq(next.actions.filter(a=>a.type==='hit').length,0)
    let later=next.state, heard=0
    for(let i=0;i<16;i++){const o=K.step(later,clock);later=o.state;heard+=o.actions.filter(a=>a.type==='hit').length}
    eq(heard,1)
  }
  // The last half step wraps to the first step of the loop.
  let end=base
  for(let i=0;i<12;i++)end=run(end,clock)
  eq(K.rows(hit(end,.8).state)[0].at,0)
  eq(K.step(base,clock).actions.some(a=>a.type==='click'),true)
  eq(K.step(run(base,'REC'),clock).actions.some(a=>a.type==='click'),false)
})
test('a knob browses tracks without leaving overview, grid or sound. Shared pages are not remembered',()=>{
  let s=start('SEL',turn('ALGO'),'EDIT')
  s=run(s,turn('ALGO'));eq([s.t,s.page],[2,3])
  s=run(s,'HOME',turn('ALGO',-1));eq([s.t,s.page],[1,1])
  eq(run(s,home('B3')).page,3)
  s=run(s,home('B3'),'SAVE','SAVE',home('B2'),home('B3'));eq([s.t,s.page],[2,3])
  eq(start('SEQ',turn('ALGO')).page,2)
})
console.log(count,'groups passed')
