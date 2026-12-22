// SPDX-License-Identifier: MPL-2.0
(() => {
  const $=id=>document.getElementById(id)
  const K=Kern, lcd=LCD($('lcd'),K), sound=instrument(), storageKey='shroom.011.core.v1'
  const controls={},pins=new Set(),pointers=new Map(),keyboard=new Set(),log=[]
  let s,hold,clock,toast,next=0,stepMs=0,lastPaint=0,beatStart=0
  try{
    const saved=localStorage.getItem(storageKey)
    s=K.initial(Doors,saved?JSON.parse(saved):{})
    localStorage.setItem(storageKey+'.check','1')
    localStorage.removeItem(storageKey+'.check')
  }catch{ s=K.initial(Doors);s.ram=true }
  function wake(){
    if(!sound.start())$('notice').textContent='Audio ist hier nicht verfügbar.'
  }
  function draw(){
    const model=K.lights(s)
    lcd.draw(s,model)
    $('memory').textContent=s.ram?'Nur im RAM':s.dirty?'Ungesichert':''
    $('transport').textContent=(s.rec?'● REC  ':s.play?'▶  ':'■  ')+s.p.tempo+' BPM'
    const levels={HOME:1,SEQ:1,EDIT:1,GLO:1,SEL:1,SAVE:s.dirty?3:0,PLAY:3,REC:s.rec?3:1,'OCT-':1,'OCT+':1}
    for(const d of Doors.slice(5))levels[d.button]=[0,1,2][K.status(s,d.group)]
    if(K.desk(s))levels.HOME=3
    else if(s.overlay||Doors[s.door]?.proposed?.(s))levels.SEL=3
    else if(s.door!==null)levels[Doors[s.door].button]=3
    else if(s.page>1)levels[['','','SEQ','EDIT','GLO','SAVE'][s.page]]=3
    if(s.page===5&&s.current===null&&!s.overlay&&!K.desk(s)&&s.door===null)levels.SEL=3
    K.keys.forEach((k,i)=>levels[k]=model.levels[i])
    for(const [id,b] of Object.entries(controls)){
      b.classList.toggle('pin',pins.has(id))
      b.classList.toggle('down',!!s.pressed[id])
      if(b.classList.contains('dial'))continue
      const v=K.keys.includes(id)?levels[id]:s.pressed[id]||s.flash===id?3:levels[id]||0
      b.dataset.level=String(v)
      b.setAttribute('aria-pressed',String(!!s.pressed[id]))
    }
    const params=K.knobs(s)
    for(const [id,value] of Object.entries({MASTER:s.master,ALGO:s.t*100/7,PRESETS:K.track(s).preset*33,SELECT:(s.overlay?.i??s.cursor)*20,
      ...Object.fromEntries(params.map(([,v,l,h],i)=>['K'+(i+1),100*(v-l)/(h-l||1)]))})){
      controls[id].style.setProperty('--a',(-140+value*2.8)+'deg')
      controls[id].setAttribute('aria-valuenow',String(Math.round(value)))
    }
    for(const b of document.querySelectorAll('[data-pref]'))b.setAttribute('aria-pressed',String(s.pref[b.dataset.pref]===!!Number(b.value)))
  }
  function pulse(now){
    if(now-lastPaint>33){
      const beat=(now-beatStart)*s.p.tempo/60000
      controls.PLAY.style.setProperty('--pulse',.32+.68*(1-beat%1))
      controls.SEQ.style.setProperty('--pulse',K.owner(s)==='steps'?1:1-.2*Math.floor(beat%4))
      lastPaint=now
    }
    requestAnimationFrame(pulse)
  }
  function input(e){
    // A distinct button press ends a start-knob gesture, even in a very quick shortcut.
    if(e.type==='down')picked.id=null
    const before=K.pageName(s)
    const out=K.step(s,e)
    s=out.state
    record(e,before)
    if(e.type==='down'&&e.id==='HOME')hold=setTimeout(()=>{if(s.home===1)input({type:'hold'})},260)
    if(e.type==='up'&&e.id==='HOME'||e.type==='blur')clearTimeout(hold)
    for(const a of out.actions){
      if(a.type==='store'){
        try{localStorage.setItem(storageKey,JSON.stringify(a.data))}
        catch{s=K.step(s,{type:'ram'}).state}
      }else if(a.type==='clock'){
        clearTimeout(clock)
        const now=performance.now()
        if(s.tick===0)beatStart=now
        if(s.tick===0||next<now-150)next=now
        next+=a.delay
        stepMs=a.delay
        clock=setTimeout(()=>input({type:'clock',chance:Math.random()*100}),Math.max(1,next-now))
      }else{
        if(['stop','halt'].includes(a.type))clearTimeout(clock)
        sound.run(s,a)
      }
    }
    if(s.msg&&e.type!=='clock'){
      clearTimeout(toast)
      toast=setTimeout(()=>input({type:'expire'}),840)
    }
    draw()
  }
  // Time inside the current step, so a recording rounds to the nearest one.
  const phase=()=>s.play&&stepMs?Math.min(1,Math.max(0,1-(next-performance.now())/stepMs)):0
  const down=id=>input({type:'down',id,phase:phase()}),up=id=>input({type:'up',id})
  // One long turn on the start screen picks a track once. It must not run on into its tempo.
  let picked={id:null,at:0}
  function turn(id,delta){
    const now=performance.now()
    if(picked.id===id&&now-picked.at<400){picked.at=now;return}
    const first=!s.page&&/^K[1-4]$/.test(id)
    input({type:'turn',id,delta})
    if(first&&s.page)picked={id,at:now}
  }
  // A list knob needs room between two entries, a value knob the full range in one stroke.
  function travel(id){
    if(['ALGO','SELECT','PRESETS'].includes(id)||!s.page)return 16
    const k=/^K/.test(id)&&K.knobs(s)[+id[1]-1]
    return k&&(k[5]==='pick'||k[3]-k[2]<=16)?16:2.5
  }
  function release(id){
    if(!pins.has(id)&&!keyboard.has(id)&&![...pointers.values()].some(t=>t.id===id))up(id)
  }
  function togglePin(id){
    if(pins.delete(id))release(id)
    else{pins.add(id);down(id)}
  }
  function control(parent,id,cls,label){
    const b=document.createElement('button')
    b.className=cls;b.dataset.id=id;b.setAttribute('aria-label',id)
    const dial=cls==='dial'
    if(dial){
      b.setAttribute('role','slider');b.setAttribute('aria-valuemin','0');b.setAttribute('aria-valuemax','100')
      b.innerHTML='<i></i>'+label
      b.addEventListener('wheel',e=>{e.preventDefault();wake();turn(id,e.deltaY>0?-1:1)},{passive:false})
    }else if(cls.includes('key'))b.innerHTML='<span>'+id+'</span>'
    else b.innerHTML=label
    b.oncontextmenu=e=>e.preventDefault()
    b.addEventListener('pointerdown',e=>{
      if(e.button!==0&&e.button!==2)return
      e.preventDefault();wake()
      if(!dial&&(e.button===2||e.shiftKey||pins.has(id))){togglePin(id);return}
      if(e.button!==0)return
      b.setPointerCapture(e.pointerId)
      pointers.set(e.pointerId,{id,y:e.clientY,x:e.clientX,turned:false,dial})
      if(!dial)down(id)
    })
    b.addEventListener('pointermove',e=>{
      const p=pointers.get(e.pointerId)
      if(!p||!dial)return
      const delta=Math.trunc((p.y-e.clientY+e.clientX-p.x)/travel(id))
      if(delta){p.turned=true;p.y=e.clientY;p.x=e.clientX;turn(id,delta)}
    })
    function end(e){
      const p=pointers.get(e.pointerId)
      if(!p)return
      pointers.delete(e.pointerId)
      if(p.dial){
        if(!p.turned&&e.type==='pointerup')turn(id,e.shiftKey?-1:1)
      }else release(id)
    }
    for(const type of ['pointerup','pointercancel','lostpointercapture'])b.addEventListener(type,end)
    b.addEventListener('click',e=>{if(e.detail===0){wake();if(dial)turn(id,1);else{down(id);up(id)}}})
    controls[id]=b;$(parent).appendChild(b)
    return b
  }
  for(const id of ['MASTER','SELECT','PRESETS','ALGO'])control('side',id,'dial',id==='ALGO'?'ALGORITHM':id)
  for(const id of ['OCT-','OCT+'])control('side',id,'pad',id)
  lcd.caps.forEach((color,i)=>control('knobs','K'+(i+1),'dial','K'+(i+1)).style.setProperty('--cap',color))
  for(const id of 'FX SEL ENV LFO EDIT GLO HOME SAVE ARP SEQ PLAY REC'.split(' '))control('buttons',id,'pad',id==='PLAY'?'PLAY<br>STOP':id)
  for(const id of K.keys){
    const b=control('keyboard',id,'key'+(id[0]==='B'?' black':''),id)
    const at=id[0]==='B'?K.gaps[+id.slice(1)-1]:+id.slice(1)
    b.style.setProperty('--at',at)
    if(at>8)b.classList.add('high')
  }
  const bind={Space:'HOME',Enter:'SEL',ArrowUp:'PLAY',ArrowDown:'REC',KeyQ:'SEQ',KeyT:'EDIT',KeyM:'GLO',KeyN:'SAVE',
    KeyX:'W12',KeyF:'W4',Backspace:'OCT-',Slash:'OCT+',Digit5:'FX',Digit6:'ENV',Digit7:'LFO',Digit8:'ARP'}
  for(const [prefix,codes] of [['W','A S D F G H J K L Semicolon Quote Z X C V B'],['B','W E R Y U I O P BracketLeft BracketRight Backslash']])
    codes.split(' ').forEach((code,i)=>bind[code.length===1?'Key'+code:code]=prefix+(i+1))
  const enc={ArrowLeft:['ALGO',-1],ArrowRight:['ALGO',1],Comma:['SELECT',-1],Period:['SELECT',1],Minus:['PRESETS',-1],Equal:['PRESETS',1]}
  function panic(){
    pointers.clear();pins.clear();keyboard.clear()
    input({type:'blur'})
  }
  window.addEventListener('keydown',e=>{
    if(e.metaKey||e.ctrlKey||e.altKey)return
    if(e.code==='Escape'){panic();return}
    if(e.target.closest('.pop,header,footer')&&['Space','Enter'].includes(e.code))return
    const b=e.target.closest('.dial')
    const dial=(b&&['ArrowUp','ArrowDown'].includes(e.code))?[b.dataset.id,e.code==='ArrowUp'?1:-1]:
      enc[e.code]||(/^Digit[1-4]$/.test(e.code)?['K'+e.code.at(-1),e.shiftKey?-1:1]:null)
    const id=bind[e.code]
    if(!dial&&!id)return
    e.preventDefault();wake()
    if(dial)return turn(...dial)
    if(!e.repeat&&!keyboard.has(id)){keyboard.add(id);down(id)}
  })
  window.addEventListener('keyup',e=>{
    const id=bind[e.code]
    if(id&&keyboard.delete(id))release(id)
  })
  // Safari on iPhone unlocks sound at the end of a touch, not at its start.
  for(const type of ['touchend','pointerup'])window.addEventListener(type,()=>sound.start(),true)
  window.addEventListener('blur',panic)
  window.addEventListener('pagehide',panic)
  document.addEventListener('visibilitychange',()=>{if(document.hidden)panic()})
  function panel(id){
    document.querySelectorAll('.pop').forEach(p=>p.hidden=p.id!==id||!p.hidden)
    document.querySelectorAll('[data-panel]').forEach(b=>b.setAttribute('aria-expanded',String(!$(b.dataset.panel).hidden)))
  }
  document.querySelectorAll('[data-panel],.x').forEach(b=>b.onclick=()=>{panel(b.dataset.panel);b.blur()})
  document.querySelectorAll('[data-pref]').forEach(b=>b.onclick=()=>{input({type:'prefs',id:b.dataset.pref,value:Number(b.value)});b.blur()})
  // Only an opted-in run spans a reload. Project SAVE never contains a log.
  const logKey=storageKey+'.trial', logging=$('logging')
  let volatile=false,flushTimer
  function saveTrace(){
    clearTimeout(flushTimer)
    if(volatile)return
    try{
      if(log.length || logging.checked)
        sessionStorage.setItem(logKey,JSON.stringify({rows:log,active:logging.checked,pref:s.pref}))
      else sessionStorage.removeItem(logKey)
    }catch{
      volatile=true
      try{sessionStorage.removeItem(logKey)}catch{}
      traceStatus()
    }
  }
  function traceStatus(){
    const active=logging.checked
    $('logButton').classList.toggle('recording',active)
    $('logButton').setAttribute('aria-label',active?'Protokoll läuft':'Protokoll')
    $('logStatus').textContent=volatile?'Nur im RAM · vor dem Neuladen exportieren':
      'Nur in diesem Tab · bleibt beim Neuladen erhalten'
    $('logWarning').hidden=!(volatile && (active||log.length))
    $('clearLog').disabled=$('export').disabled=$('copyLog').disabled=!log.length
  }
  function showRow(row){
    const line=document.createElement('li')
    line.textContent=row.time.slice(11,23)+'  '+row.type+' '+(row.id||'')+' '+(row.delta??row.value??'')+'  '+row.from+' → '+row.to
    $('events').prepend(line)
    if($('events').children.length>6)$('events').lastChild.remove()
  }
  function record(e,from){
    if(!logging.checked || e.type==='clock'||e.type==='expire')return
    const row={time:new Date().toISOString(),from,...e,to:K.pageName(s),track:s.t+1,keys:K.owner(s)}
    log.push(row)
    if(log.length===1)traceStatus()
    showRow(row)
    // Keep storage and serialization off the input/audio path during turns.
    clearTimeout(flushTimer)
    if(!volatile)flushTimer=setTimeout(saveTrace,450)
  }
  logging.checked=false
  try{
    const saved=JSON.parse(sessionStorage.getItem(logKey))
    if(saved && Array.isArray(saved.rows)){
      for(const row of saved.rows)if(typeof row?.time==='string')log.push(row)
      log.slice(-6).forEach(showRow)
      logging.checked=saved.active===true
      if(logging.checked){
        for(const id of Object.keys(s.pref))s=K.step(s,{type:'prefs',id,value:!!saved.pref?.[id]}).state
        record({type:'reload'},log.at(-1)?.to||K.pageName(s))
      }
    }
  }catch{volatile=true}
  traceStatus()
  window.addEventListener('pagehide',()=>{if(logging.checked)saveTrace()})
  logging.onchange=()=>{
    logging.blur()
    if(logging.checked)record({type:'start',...s.pref},K.pageName(s))
    saveTrace();traceStatus();panel(null)
  }
  $('clearLog').onclick=()=>{
    logging.checked=false
    log.length=0
    $('events').replaceChildren()
    saveTrace();traceStatus()
  }
  $('copyLog').onclick=async()=>{
    try{await navigator.clipboard.writeText(JSON.stringify(log));$('logStatus').textContent=log.length+' Einträge kopiert'}
    catch{$('logStatus').textContent='Kopieren ist hier gesperrt'}
  }
  $('export').onclick=()=>{
    const a=document.createElement('a')
    a.href=URL.createObjectURL(new Blob([JSON.stringify(log,null,2)],{type:'application/json'}))
    a.download='SHROOM-Griffe.json';a.click();setTimeout(()=>URL.revokeObjectURL(a.href),2000)
  }
  $('aud').onclick=()=>{wake();const off=sound.mute(s);$('aud').classList.toggle('off',off);$('aud').setAttribute('aria-pressed',String(!off));$('aud').blur()}
  draw();requestAnimationFrame(pulse)
})()
