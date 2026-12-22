// SPDX-License-Identifier: MPL-2.0
'use strict'
const assert=require('node:assert/strict')
const K=require('./kern.js'),D=require('./doors.js')
// Part A also needs to keep working on devices with every module hidden.
const init=()=>K.initial(D,{visible:[]})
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
test('Ä2 W1..5 and four dark buttons. Cancel, add, hide and show all',()=>{
  for(const [i,d] of D.entries()){
    const combo=i<5?home(d.button):d.button
    let s=start('SEQ',combo)
    eq(s.overlay.kind,'ask');eq(run(s,'HOME').visible,[])
    s=run(s,'SEL');eq(s.door,i);eq(K.status(s,d.group),1)
    eq(run(s,combo).loan,true)
    eq(run(s,combo,combo).loan,false)
    const hide=d.take?[turn('SELECT'),'SEL']:['SEL','SEL']
    eq(run(s,hide).door,null)
    eq(run(s,hide).visible,[])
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
const projectChoice=choice=>['SEL',turn('SELECT',choice),'SEL']
const projectData=(slots,current)=>K.initial(D,{slots,current})
const song=tempo=>({...init().p,tempo})
test('H5 Example/New: detach, preselect first free slot, SEL saves once, SAVE stays direct',()=>{
  for(const choice of [1,2])for(const dirty of [false,true])for(const hold of [false,true]){
    const slots=[song(92),null,song(101)]
    const old=run(projectData(slots,2),pref('selHold',hold),'SEL',dirty?turn('K1'):[])
    let s=run(old,projectChoice(choice))
    if(dirty){
      eq(s.overlay.title,'Discard edits?')
      eq(run(s,'HOME').p,old.p)
      s=run(s,'SEL')
    }
    const first=K.step(s,down('SAVE'))
    eq(first.actions.filter(a=>a.type==='store').length,0)
    eq([s.current,s.dirty,first.state.page],[null,true,5])
    eq(first.state.slots,slots)
    const ready=run(first.state,up('SAVE'),'SAVE')
    eq(ready.slots,slots)
    if(!hold)eq(levels(ready)[K.keys.indexOf('W2')],3)
    const saved=hold?K.step(run(ready,down('SEL')),up('SEL')):K.step(ready,down('SEL'))
    const data=saved.actions.find(a=>a.type==='store').data
    eq(data.current,1);eq(data.slots,[slots[0],s.p,slots[2]])
    eq(K.initial(D,data).p,s.p)
    const edit=run(saved.state,up('SEL'),'HOME',turn('K1'))
    const direct=K.step(edit,down('SAVE'))
    eq(direct.state.overlay,null);eq(direct.state.dirty,false)
    eq(direct.actions.find(a=>a.type==='store').data.slots,[slots[0],edit.p,slots[2]])
  }
})
test('H5 full slots: explicit target, HOME cancels, repeated SAVE never confirms, SEL replaces only that slot',()=>{
  const slots=[song(90),song(100),song(110)]
  for(const choice of [1,2])for(const dirty of [false,true]){
    const s=run(projectData(slots,1),'SEL',dirty?turn('K1'):[],projectChoice(choice),dirty?'SEL':[])
    const ready=run(s,'SAVE')
    for(const path of [['SEL'],[turn('SELECT'),'SEL'],['W2',turn('SELECT'),'SEL']]){
      const q=run(ready,path)
      eq(q.overlay.title,'Replace slot?')
      const dest=path.length===1?0:1
      eq(q.overlay.slot,dest)
      for(const key of ['HOME','SAVE']){
        const cancel=run(q,key)
        eq(cancel.p,s.p);eq(cancel.slots,slots);eq(cancel.current,null);eq(cancel.dirty,true)
      }
      const ok=K.step(q,down('SEL'))
      const expected=slots.slice();expected[dest]=s.p
      eq(ok.actions.find(a=>a.type==='store').data.slots,expected)
      eq(ok.state.current,dest)
    }
  }
})
test('H5 New: Undo/Redo crosses the project boundary only, storage remembers the last saved slot',()=>{
  for(const tempo of [114,138])for(const dirty of [false,true]){
    const slots=[song(102),null,song(tempo)]
    const old=run(projectData(slots,2),'SEL',dirty?turn('K1'):[])
    const fresh=run(old,projectChoice(2),dirty?'SEL':[])
    const change=run(fresh,'SEL','SEL',turn('SELECT'))
    const data=K.step(change,down('SEL')).actions.find(a=>a.type==='store').data
    eq(data.current,2);eq(K.initial(D,data).p,slots[2])
    const undo=run(fresh,home('REC'))
    eq(undo.p,old.p);eq([undo.current,undo.dirty],[2,dirty])
    eq(run(undo,'SAVE').slots,[slots[0],null,old.p])
    const redo=run(undo,home('PLAY'))
    eq([redo.current,redo.dirty],[null,true]);eq(run(redo,'SAVE').slots,slots)
    const saved=run(fresh,turn('K1'),'SAVE','SEL','HOME')
    const editUndo=run(saved,home('REC'))
    eq(editUndo.current,1)
    const restored=run(editUndo,home('REC'))
    eq(restored.p,old.p);eq(restored.current,2)
    eq(run(restored,home('PLAY')).current,1)
  }
})
test('H5 undo cannot silently reclaim a slot deliberately replaced by a different song',()=>{
  const old=run(projectData([song(99),song(100),song(101)],0),'SEL')
  const confirm=run(old,projectChoice(2),'SAVE','SEL')
  eq(confirm.overlay.title,'Replace slot?')
  const saved=run(confirm,'SEL','HOME')
  const recovered=run(saved,home('REC'))
  eq(recovered.p,old.p);eq(recovered.current,null)
  eq(run(recovered,'SAVE').slots,saved.slots)
  eq(run(recovered,'SAVE','SEL').overlay.title,'Replace slot?')
  eq(run(recovered,home('PLAY')).current,0)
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
        let l=run(s,'SEL')
        verify(l)
        if(!l.overlay&&s.door!==null&&D[s.door].take){
          // A first SEL takes a proposal. A second one reaches the module menu.
          l=run(l,'SEL')
          assert(l.overlay)
          verify(l)
        }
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
// Part B. Exercise the same physical events as the panel, including key-up.
const fresh=(...events)=>run(K.initial(D),...events)
const filter=()=>fresh(turn('K4'),'EDIT',turn('K1',-13))
const enter=()=>run(filter(),home('W2'))
const borrowed=()=>run(enter(),home('W2'))
const hits=out=>out.actions.filter(a=>a.type==='hit').map(a=>[a.t,a.key])
const led=(s,k)=>levels(s)[K.keys.indexOf(k)]
const playBars=(s,n)=>{
  const chords=[]
  for(let i=0;i<n*16;i++){
    const o=K.step(s,i?clock:down('PLAY'))
    if(i%16===0)chords.push(hits(o))
    s=o.state
  }
  return chords
}
test('Harmony: T3 filter, HOME + W2, K4 adds T2, HOME once. Held T3, idle and playing',()=>{
  for(const playing of [false,true])for(const reverse of [false,true]){
    const f=run(filter(),playing?['PLAY']:[],down('B5'))
    const fg=K.knobs(f)
    const open=K.step(run(f,down('HOME')),down('W2'))
    eq(hits(open),[[2,7],[2,11],[2,14]]) // C4 E4 G4
    const a=run(open.state,reverse?[up('HOME'),up('W2')]:[up('W2'),up('HOME')])
    eq([K.pageName(a),K.owner(a),a.t],['Harmony','play',2])
    const b=K.step(a,turn('K4'))
    eq(hits(b),[[2,7],[2,11],[2,14],[1,-5]]) // and C2
    eq(hits(K.step(b.state,down('W1'))),[[2,0]])
    const back=run(b.state,'HOME')
    eq([back.t,K.pageName(back),K.owner(back),back.play],[2,'Sound','play',playing])
    eq(K.knobs(back),fg);eq(back.p.tracks,f.p.tracks)
    // K4 stays. The phrase and its bass are one undo step.
    eq(back.p.parts.harmony,{key:0,shape:0,color:0,bass:1,slots:[1,5,6,4]})
    eq(back.undo.length,f.undo.length+1);eq(run(back,home('REC')).p,f.p)
    eq(back.held,f.held);eq(K.step(back,up('B5')).actions,[{type:'off',id:'B5'}])
  }
})
test('Harmony: audition eight degrees, then hold any degree and place it in any of eight bars',()=>{
  const keys=borrowed()
  eq(K.owner(keys),'door')
  eq([led(keys,'W1'),led(keys,'W9'),led(keys,'W10'),led(keys,'W16'),led(keys,'B1')],[3,3,2,1,0])
  for(const id of K.keys.filter(k=>k[0]==='B'))eq(hits(K.step(keys,down(id))),[])
  for(let n=1;n<=8;n++){
    const k='W'+n
    const held=K.step(keys,down(k))
    eq(hits(held).map(a=>a[1]),[[7,11,14],[9,12,16],[11,14,18],[12,16,19],[14,18,21],
      [16,19,23],[18,21,24],[19,23,26]][n-1])
    eq(led(held.state,k),3)
    const release=K.step(held.state,up(k))
    assert(release.actions.some(a=>a.type==='release'))
    eq(release.state.part.draft,null);eq(release.state.p,keys.p)
    for(let i=0;i<8;i++){
      const slot='W'+(i+9)
      const draft=run(held.state,down(slot),i%2?[up(k),up(slot)]:[up(slot),up(k)])
      eq(draft.part.draft.slots[i],n);eq(draft.p,keys.p);eq(draft.undo,keys.undo)
      eq(draft.held,{})
      const applied=run(draft,'SEL')
      eq(applied.p.parts.harmony.slots[i],n);eq(applied.p.tracks,keys.p.tracks)
      eq(applied.undo.length,keys.undo.length+1)
      eq(run(applied,home('REC')).p,keys.p)
      eq(run(applied,home('REC'),home('PLAY')).p,applied.p)
    }
  }
  const own=run(keys,down('W2'),'W9','W16',up('W2'),'SEL')
  const loop=playBars(run(own,'HOME'),9)
  eq(loop[0],[[2,9],[2,12],[2,16]])
  eq(loop.slice(4,7),[[],[],[]]);eq(loop[7],loop[0]);eq(loop[8],loop[0])
})
test('Harmony: turn, ALGO variant, reset, preview cancellation, no draft in SAVE or REC',()=>{
  const s=enter(),alt=run(s,turn('ALGO'))
  eq(alt.t,2);eq(alt.part.draft.slots,[2,5,1,6])
  const h=run(alt,turn('K1',2),turn('K3'))
  eq(K.knobs(h).map(k=>k[6]),['D','Soul','7th','Off'])
  eq(hits(K.step(run(h,home('W2')),down('W1'))),[[2,9],[2,13],[2,16],[2,20]])
  for(let i=1;i<=4;i++)eq(K.knobs(run(h,down('HOME'),turn('K'+i),up('HOME')))[i-1][1],0)
  const saved=K.step(h,down('SAVE')).actions.find(a=>a.type==='store')
  eq(saved.data.slots[0],s.p)
  const cancel=run(h,'HOME')
  eq(cancel.p,s.p);eq(cancel.part.draft,null);eq(cancel.door,1)
  eq(K.pageName(run(cancel,'HOME')),'Sound')
  eq(run(borrowed(),'REC',down('W5'),'W11',up('W5')).p,s.p)
  const minor=run(s,turn('K1',21),turn('K3',1),home('W2'))
  eq(K.knobs(minor)[0][6],'Am')
  eq(hits(K.step(minor,down('W1'))),[[2,4],[2,7],[2,11],[2,14]])
  const open=run(minor,turn('K3',2))
  eq(hits(K.step(open,down('W1'))),[[2,4],[2,11],[2,19]])
  eq(run(enter(),turn('K3'),home('W1'),'HOME').p,s.p)
})
test('Harmony: accepted cycle keeps playing on return and when hidden, undo, redo, SAVE and reload',()=>{
  const before=filter(),proposal=run(before,home('W2'),turn('K4'))
  const s=proposal
  eq(run(before,home('W2'),'SEL',turn('K4')).p,s.p)
  eq(s.p.tracks,before.p.tracks)
  const playing=run(s,'PLAY')
  const exit=K.step(run(playing,down('HOME')),up('HOME'))
  eq(exit.actions,[]);eq(exit.state.play,true)
  const back=run(s,'HOME')
  const expected=playBars(back,5)
  eq(expected.map(row=>row.at(-1)),[[1,-5],[1,2],[1,4],[1,0],[1,-5]])
  eq(expected[0],expected[4])
  eq(run(back,home('REC')).p,before.p)
  eq(run(back,home('REC'),home('PLAY')).p,s.p)
  const hidden=run(s,'SEL','SEL')
  eq(K.status(hidden,1),2);eq(led(run(hidden,down('HOME'),{type:'hold'}),'W2'),2)
  eq(playBars(hidden,5),expected)
  const save=K.step(hidden,down('SAVE')).actions.find(a=>a.type==='store')
  const restored=K.initial(D,JSON.parse(JSON.stringify(save.data)))
  eq(restored.p,s.p);eq(K.status(restored,1),2)
  eq(playBars(run(restored,'SEL'),5),expected)
  const newSlot=run(hidden,'SAVE','SAVE','W2',turn('SELECT'),'SEL')
  eq(newSlot.current,1);eq(newSlot.p.parts,undefined)
  eq(playBars(newSlot,1),[[]])
  eq(playBars(run(newSlot,'SAVE','SAVE','W1','SEL'),5),expected)
})
test('Harmony: audition never moves to a hole. Playback resumes on release and on leaving a bass preview',()=>{
  const keys=borrowed()
  const empty=run(keys,'W16')
  eq(empty.part.slot,0);eq(hits(K.step(empty,turn('K4'))).length,4)
  const playing=run(keys,'SEL','PLAY',clock,clock)
  const held=run(playing,down('W5'))
  const released=K.step(held,up('W5'))
  eq(hits(released),[[2,7],[2,11],[2,14]])
  const monitored=run(released.state,turn('K2'),down('HOME'),up('HOME'),down('HOME'))
  const returned=K.step(monitored,up('HOME'))
  eq(hits(returned),[]);eq(returned.state.p,playing.p)
  eq(returned.state.tick,2);eq(K.pageName(returned.state),'Sound')
})
test('Harmony: temporary loans, direct exits, panic and three-HOME limit including draft and menus',()=>{
  let paths=0
  for(const hold of [true,false]){
    const s=run(enter(),pref('selHold',hold))
    const b=run(s,hold?down('SEL'):home('W2'))
    eq(K.owner(b),'door')
    const draft=run(b,down('W2'),'W9',up('W2'),hold?up('SEL'):home('W2'))
    eq(K.owner(draft),'play');eq(draft.overlay,null)
    eq(run(draft,'SEL').p.parts.harmony.slots[0],2)
    const panic=K.step(run(b,down('W1')),{type:'blur'})
    assert(panic.actions.some(a=>a.type==='stop'))
    eq(panic.state.part.held,null);eq(panic.state.held,{})
    for(const k of ['EDIT','SEQ','GLO','HOME','ENV']){
      const away=run(b,down('W1'),k,up('SEL'),up('W1'))
      eq(away.held,{});eq(away.part,null);eq(away.loan,false)
    }
    for(const page of [['SEL'],['EDIT'],['SEQ'],['GLO'],['SAVE','SAVE']]){
      const seed=fresh(pref('selHold',hold),page,home('W2'))
      for(const path of [[],[turn('K4')],[turn('K2')],[turn('K1'),'SEL']]){
        for(const extra of [[],[turn('SELECT')],home('W1'),home('GLO'),home('SEQ'),home('SAVE'),home('W2')]){
          let a=run(seed,path,extra)
          for(let n=0;n<3&&(a.page!==1||a.door!==null||a.overlay||K.desk(a));n++)a=run(a,'HOME')
          eq([a.page,a.door,a.overlay,K.desk(a),a.loan],[1,null,null,false,false])
          paths++
        }
      }
    }
  }
  console.log(paths,'additional module navigation checks')
})
test('Harmony: K4 keeps a draft, rests the T2 pattern, off brings it back. Remove and clashing ninths',()=>{
  const bassline=fresh(home('B2'),'SEQ','SEQ','W1','W5','SEQ',home('B3'),'EDIT')
  assert(bassline.p.tracks[1].patterns[0].length)
  const plain=playBars(bassline,1)[0]
  const on=run(bassline,home('W2'),turn('K2'),turn('K4'))
  eq(on.part.draft,null);eq(on.p.parts.harmony.shape,1);eq(on.p.parts.harmony.bass,1)
  eq(on.undo.length,bassline.undo.length+1);eq(run(on,home('REC')).p,bassline.p)
  const away=run(on,'HOME')
  eq([away.t,K.pageName(away)],[2,'Sound']);eq(away.p.tracks,bassline.p.tracks)
  eq(K.player(away,1).name,'Harmony');eq(K.player(away,2),undefined)
  eq(playBars(away,1)[0].filter(h=>h[0]===1),[[1,-3]])
  const off=run(away,home('W2'),turn('K4',-1),'HOME')
  eq(K.player(off,1),undefined);eq(off.p.tracks,bassline.p.tracks)
  eq(playBars(off,1)[0].filter(h=>h[0]===1),plain.filter(h=>h[0]===1))
  const gone=run(away,home('W2'),'SEL',turn('SELECT'),'SEL')
  eq([gone.door,gone.p.parts,K.pageName(gone)],[null,{},'Sound'])
  eq(playBars(gone,1)[0],plain);eq(run(gone,home('REC')).p,away.p)
  // Third degree in C: F would clash with the root of Em.
  const nine=run(enter(),turn('K3',2),home('W2'))
  eq(hits(K.step(nine,down('W3'))),[[2,11],[2,14],[2,18]])
  eq(hits(K.step(nine,down('W1'))).length,4)
})
console.log(count,'groups passed')
