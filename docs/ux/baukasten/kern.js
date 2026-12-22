// SPDX-License-Identifier: MPL-2.0
// SHROOM 011. No DOM, timer, sound, randomness or persistent I/O.
// step(state,event) returns a new state plus commands for the shell.
const Kern = (() => {
  const copy = x => JSON.parse(JSON.stringify(x))
  const clamp = (x,l,h) => Math.min(h,Math.max(l,x))
  const wrap = (x,n) => (x%n+n)%n
  const roles = ['Drums','Bass','Chords','Pad','Lead','Keys','Pluck','FX']
  const icons = ['beat','bass','chord','pad','lead','keys','pluck','fx']
  const keys = [], gaps = [1,2,3,5,6,8,9,10,12,13,15]
  for(let i=1;i<=16;i++){
    keys.push('W'+i)
    if(gaps.includes(i)) keys.push('B'+(gaps.indexOf(i)+1))
  }
  const sounds = [
    ['Studio kit','Lo-fi kit','Warehouse'],['Round sub','Acid line','Rubber'],
    ['Velvet','Tape keys','Brass'],['Cloud','Glass','Stringer'],
    ['Reed','Pulse','Silver'],['Tines','Organ','Soft piano'],
    ['Marimba','Harp','Bells'],['Orbit','Laser','Dust']
  ]
  const defaults = [[50,40,69,55],[30,25,48,8],[54,46,22,32],[44,85,42,70],
    [73,28,44,33],[64,52,15,28],[78,32,28,23],[66,51,72,49]]
  const pages = ['Start','Overview','Grid','Sound','Mixer','Project']
  const entry=[0,1,4,2]
  const blank = () => ({tempo:114,swing:0,uses:[],tracks:roles.map((_,t)=>({
    preset:0, tone:copy(defaults[t]),drums:{},volume:74,pan:0, mute:false,
    pattern:0, patterns:[[]], length:16,div:1
  }))})
  const note=(at,key,len=1)=>({at,key,len,vel:85,chance:100})
  function example(group){
    const p=blank()
    p.uses=[group]
    const rows=p.tracks
    for(let i=0;i<16;i+=4){
      rows[0].patterns[0].push(note(i,0),note(i+2,2))
      if(i%8) rows[0].patterns[0].push(note(i,1))
      const root=[7,4,0,2][i/4]
      rows[1].patterns[0].push(note(i,root,3))
      for(const d of [0,i===4||i===12?3:4,7]) rows[2].patterns[0].push(note(i,root+d,3))
    }
    return p
  }
  function initial(doors,data={}){
    const slots=copy(data.slots||[null,null,null]), current=data.current||0
    // A detached song has no current slot. The target only highlights a
    // possible destination, and preference writes still resume the last song.
    return {doors,slots,current,resume:current,target:current,visible:copy(data.visible??doors.filter(d=>d.initial).map(d=>d.group)),user:copy(data.user||{}),
      p:copy(slots[current]||blank()),t:0,mem:roles.map(()=>0),page:0,door:null,
      cursor:4,overlay:null,part:null,loan:false,home:0,pinned:false,sel:0,held:{},pressed:{},
      play:false,rec:false,tick:-1,oct:0,bar:0,key:7,drum:0,master:70,
      undo:[],redo:[],take:false,clip:null,lastSave:false,msg:'',flash:'',dirty:false,
      pref:{drumSteps:false,selHold:false},ram:false}
  }
  const track=s=>s.p.tracks[s.t]
  const rows=s=>track(s).patterns[track(s).pattern]
  const tone=s=>s.t===0 ? track(s).drums[s.drum]||track(s).tone : track(s).tone
  const name=s=>sounds[s.t][track(s).preset]||'My sound'
  const pageName=s=>s.home===2||s.pinned?'Home':s.overlay?s.overlay.title:
    s.door!==null?s.doors[s.door].name:pages[s.page]
  const status=(s,id)=>s.visible.includes(id)?1:
    s.p.uses.includes(id)||s.doors.some(d=>d.group===id&&d.in_use?.(s.p))?2:0
  const active=s=>s.doors[s.door]
  // The module that currently plays track t in place of its own pattern.
  const player=(s,t)=>s.doors.find(d=>d.plays?.(s).includes(t))
  const desk=s=>s.home===2||s.pinned
  const canLoan=s=>s.door!==null||[2,4,5].includes(s.page)
  function owner(s){
    if(desk(s)) return 'home'
    if(!s.loan||s.overlay) return 'play'
    return s.door!==null?'door':({2:'steps',4:'mute',5:'slots'}[s.page]||'play')
  }
  // One model for the hardware LEDs and LCD strip. A held key keeps its
  // original ownership, even when HOME, SEL, the page or the track changes.
  function lights(s){
    const mode=owner(s), t=track(s)
    const levels=keys.map(id=>{
      const w=id[0]==='W', i=+id.slice(1)-1
      if(s.held[id]||s.pressed[id]) return 3
      if(mode==='home'){
        if(w) return i<5?[0,1,2][status(s,i)]:0
        if(i<8){
          const tr=s.p.tracks[i]
          return i===s.t?3:!tr.mute&&tr.patterns[tr.pattern].length?2:1
        }
        return i===9&&!s.clip?0:1
      }
      if(mode==='steps'){
        if(!w) return s.t===0?(s.drum===i?3:1):0
        const at=i+s.bar*16
        return at>=t.length?0:rows(s).some(n=>n.at===at&&(s.t||n.key===s.drum))?2:1
      }
      if(mode==='mute') return !w&&i<8?(s.p.tracks[i].mute?1:3):0
      if(mode==='slots') return w&&i<3?(i===s.target?3:s.slots[i]?2:1):0
      if(mode==='door') return active(s).lights?.(s,id)??0
      const k=keys.indexOf(id)+(s.t?s.oct*12:0)
      return s.play&&!t.mute&&rows(s).some(n=>n.at===position(s,t)&&n.key===k)?3:1
    })
    return {mode,levels}
  }
  const position=(s,t=track(s))=>Math.floor(s.tick*[0.5,1,2][t.div])%t.length
  const speed=s=>60000/s.p.tempo/4*(1+(s.tick%2===0?1:-1)*s.p.swing/100)
  function knobs(s){
    const t=track(s), fixed=(label,v)=>[label,v,0,100,0]
    if(active(s)?.knobs)return active(s).knobs(s)
    if(s.door!==null||s.page===5) return Array.from({length:4},()=>['-',0,0,0,0])
    if(s.page===0) return entry.map((n,i)=>[['Beat','Bass','Melody',s.doors[1].name][i],i,0,3,i,'pick'])
    const k=Object.values(s.held).find(h=>h.kind==='steps'&&h.t===s.t&&h.at!=null)
    if(s.page===2&&k){
      const n=rows(s).find(n=>n.at===k.at&&n.key===k.key)
      if(n) return [['Velocity',n.vel,1,100,85],['Gate',n.len,1,16,1],['Chance',n.chance,0,100,100],s.t?['Pitch',n.key,-24,50,7]:['Pad',n.key,0,26,0]]
    }
    if(s.page===2) return [['Pattern',t.pattern+1,1,4,1,'pick'],['Length',t.length,1,64,16],['Divide',t.div,0,2,1,'pick'],['Swing',s.p.swing,0,60,0]]
    if(s.page===3) return (s.t?['Bright','Release','Shape','Space']:['Pitch','Length','Punch','Tone']).map((v,i)=>[v,tone(s)[i],0,100,defaults[s.t][i]])
    if(s.page===4) return [['Pan',t.pan,-50,50,0],['Space',t.tone[3],0,100,defaults[s.t][3]],fixed('-',0),['Level',t.volume,0,100,74]]
    return [['Tempo',s.p.tempo,50,220,114],['Length',t.length,1,64,16],['Swing',s.p.swing,0,60,0],['Level',t.volume,0,100,74]]
  }
  function step(input,e){
    // A clock advances only the scalar tick. Avoid copying all slots and undo frames every sixteenth.
    // Keep callbacks outside the JSON copy. Only project data goes into SAVE.
    const s=e.type==='clock'?{...input}:{...copy({...input,doors:undefined}),doors:input.doors}, actions=[], id=e.id
    const emit=(type,props={})=>actions.push({type,...props})
    const saveState=()=>emit('store',{data:copy({current:s.resume,slots:s.slots,user:s.user,visible:s.visible})})
    const say=(msg,key='')=>{s.msg=msg;s.flash=key}
    function edit(fn,record=false){
      const before={p:copy(s.p)}
      fn()
      if(JSON.stringify(before.p)===JSON.stringify(s.p)) return
      if(!record||!s.take) {
        s.undo=[...s.undo.slice(-30),before]
        s.take=record
      }
      s.redo=[]
      s.dirty=true
    }
    // Modules use the same event, history, clock, mixer and project paths as
    // the core. A scoped stop cannot cut a held key or a pattern note.
    function bus(d=active(s)){
      const group='part-'+d.id+'-'
      return {
        // Pairs of sixteenths cancel swing. An odd tick starts on the shorter step.
        barLeft:(16-s.tick%16-(s.tick%2===1?s.p.swing/100:0))*15000/s.p.tempo,say,
        hit:(voice,t,key,vel,duration)=>emit('hit',{id:group+voice,t,key,vel,duration}),
        silence:()=>emit('silence',{group}),
        release:()=>emit('release',{group}),
        write:value=>edit(()=>{s.p.parts??={};s.p.parts[d.id]=copy(value)})
      }
    }
    function leave(){
      const d=active(s)
      if(d?.leave)d.leave(s,bus(d))
      s.part=null
      s.door=null
    }
    function history(redo){
      const from=redo?s.redo:s.undo,to=redo?s.undo:s.redo
      if(!from.length) return say('Empty')
      const frame=from.pop(),inverse={p:s.p}
      // Only crossing New project changes ownership. Undoing a normal edit
      // after Save here must keep the new destination.
      if('current' in frame){
        inverse.current=s.current
        s.current=frame.current
        s.overlay=null
        selectTarget()
      }
      to.push(inverse)
      s.p=frame.p
      s.take=false
      s.bar=0
      s.dirty=s.current===null||JSON.stringify(s.p)!==JSON.stringify(s.slots[s.current]||blank())
      for(const d of s.doors)if(d.id){
        if(d===active(s))d.open(s,bus(d))
        else bus(d).silence()
      }
      emit('sync')
      say(redo?'Redo':'Undo',redo?'PLAY':'REC')
    }
    function close(){
      s.sel=0
      s.loan=false
      s.overlay=null
      s.pinned=false
      s.msg=s.flash=''
    }
    function page(n,borrow=n===2&&!s.t&&s.pref.drumSteps){
      close()
      leave()
      s.page=n
      // Only grid and sound belong to a track. Mixer and project are shared.
      if(n===2||n===3) s.mem[s.t]=n
      s.loan=borrow
      s.bar=0
    }
    // Browsing with a knob never leaves the overview. A track not yet visited
    // opens the page in use, so sounds compare without a detour.
    function pick(n,browse=false){
      const at=s.page, wasMixer=at===4&&s.door===null
      s.t=wrap(n,8)
      s.oct=0
      if(s.door!==null){s.overlay=null;s.loan=false;s.sel=0;return}
      page(wasMixer?4:browse&&at===1?1:s.mem[s.t]||(at===2||at===3?at:1))
    }
    function back(){
      if(s.pinned){s.pinned=false;return}
      // Closing a slot menu must let a still-held SEL give back the keys.
      if(s.overlay){s.overlay=null;return}
      if(s.door!==null){
        const d=active(s)
        if(d.discard?.(s,bus(d)))return
        leave();s.loan=false;s.sel=0;return
      }
      if(s.page!==1){page(1);return}
      s.pinned=true
    }
    const menu=(title,items,kind='list',extra={})=>{
      // Never stack a question on top of a draft, module and core page.
      if(s.part?.draft)return say('SEL TAKE / HOME')
      s.overlay={title,items,kind,i:0,...extra}
    }
    function openDoor(i){
      if(s.page===0)page(1)
      const same=s.door===i,loan=s.loan
      close()
      const d=s.doors[i]
      if(!same)leave()
      if(!s.visible.includes(d.group))return menu('Add '+d.name+'?',['Add'],'ask',{target:i})
      s.door=i
      s.loan=same&&!s.pref.selHold&&!loan
      if(!same)d.open?.(s,bus(d))
    }
    function section(n){
      const same=s.page===n&&s.door===null&&!s.overlay
      if(same&&(n===2||n===4)){
        if(!s.pref.selHold)s.loan=!s.loan
        return
      }
      page(n)
    }
    function selectTarget(){
      s.target=s.current??Math.max(0,s.slots.indexOf(null))
    }
    function newProject(){
      // Keep a boundary even when both projects happen to be blank.
      s.undo=[...s.undo.slice(-30),{p:s.p,current:s.current}]
      s.redo=[]
      s.take=false
      s.current=null
      s.p=blank()
      s.dirty=true
      page(1)
    }
    function requestSave(i){
      if(s.slots[i]&&i!==s.current)
        return menu('Replace slot?',['Confirm'],'confirm',{slot:i,action:'Save here'})
      store(i)
    }
    function store(i){
      // A replaced slot belongs to the new song. A prior undo frame can
      // restore its music, but must not silently reclaim the destination.
      if(i!==s.current)for(const frame of [...s.undo,...s.redo]){
        if(frame.current===i)frame.current=null
      }
      s.slots[i]=copy(s.p)
      s.current=s.resume=s.target=i
      s.dirty=false
      s.take=false
      saveState()
      say('Saved  '+(i+1),'SAVE')
    }
    function load(i,demo=false){
      emit('stop')
      s.play=s.rec=s.take=false
      s.tick=-1
      s.undo=[];s.redo=[]
      s.held={}
      s.current=demo?null:i
      if(!demo)s.resume=s.target=i
      s.p=demo?example(s.doors[1].group):copy(s.slots[i]||blank())
      s.dirty=demo
      s.t=s.oct=s.drum=0
      s.mem=roles.map(()=>0)
      page(1)
      if(!demo)saveState()
      say(demo?'Example':'Opened  '+(i+1))
    }
    function slot(i){
      menu('Slot '+(i+1),s.slots[i]?['Open','Save here']:['Save here','New here'],'slot',{slot:i})
    }
    function list(){
      if(s.door!==null)return menu('Module',active(s).in_use?.(s.p)?['Hide','Remove']:['Hide'])
      if(!s.page)return s.cursor===4?page(1):pick(entry[s.cursor])
      if(s.page===5)return s.current===null?requestSave(s.target):slot(s.current)
      menu(pages[s.page],[[],['Modules','Example','New project','Grid','Sound'],
        ['Clear','Double','Shift','Copy bar','Settings'],['Save sound','Reset sound','Grid'],
        ['Mute','Unmute all','Overview']][s.page])
    }
    function dup(){
      const t=track(s),len=t.length
      if(len>32)return say('Full')
      edit(()=>{rows(s).push(...rows(s).filter(n=>n.at<len).map(n=>({...n,at:n.at+len})));t.length*=2})
      say('Doubled')
    }
    function clip(paste){
      const offset=s.bar*16
      if(!paste){
        s.clip=rows(s).filter(n=>n.at>=offset&&n.at<offset+16).map(n=>({...n,at:n.at-offset}))
        say('Copied')
      }else if(s.clip){
        edit(()=>{track(s).patterns[track(s).pattern]=rows(s).filter(n=>n.at<offset||n.at>=offset+16)
          .concat(s.clip.map(n=>({...n,at:n.at+offset})))})
        say('Pasted')
      }else say('Empty')
    }
    function choose(){
      const o=s.overlay
      if(!o&&active(s)?.take?.(s,bus()))return
      if(!o)return list()
      const item=o.items[o.i], t=track(s)
      s.overlay=null
      if(o.kind==='ask'){
        s.visible.push(s.doors[o.target].group)
        saveState()
        return openDoor(o.target)
      }
      if(o.kind==='slots')return slot(o.i)
      if(o.kind==='confirm'){
        if(o.action==='Save here')store(o.slot)
        else if(o.action==='New project')newProject()
        else load(o.slot,o.action==='Example')
        return
      }
      if(o.kind==='slot'){
        if(item==='Save here')return requestSave(o.slot)
        if(s.dirty)return menu('Discard edits?',['Confirm'],'confirm',{slot:o.slot,action:item})
        load(o.slot)
        return
      }
      if(o.kind==='parts'){
        if(o.i===6)s.visible=[0,1,2,3,4,5]
        else if(s.visible.includes(o.i))s.visible=s.visible.filter(i=>i!==o.i)
        else s.visible.push(o.i)
        saveState()
        say(o.i===6?'All shown':s.visible.includes(o.i)?'Shown':'Hidden')
        return
      }
      switch(item){
        case 'Modules':return menu('Modules',[...s.doors.slice(0,5).map(d=>d.name),'Depth','Show all'],'parts')
        case 'Hide':s.visible=s.visible.filter(i=>i!==s.doors[s.door].group);saveState();leave();return close()
        case 'Remove':{
          const d=active(s)
          edit(()=>{delete s.p.parts[d.id]})
          leave();close();bus(d).silence()
          return say('Removed')
        }
        case 'Example':case 'New project':
          if(s.dirty)return menu('Discard edits?',['Confirm'],'confirm',{slot:s.current,action:item})
          if(item==='Example')return load(s.current,true)
          return newProject()
        case 'Grid':return section(2)
        case 'Sound':return section(3)
        case 'Overview':return page(1)
        case 'Mute':return mute(s.t)
        case 'Unmute all':edit(()=>s.p.tracks.forEach(t=>t.mute=false));emit('sync');return
        case 'Double':return dup()
        case 'Copy bar':return clip(false)
        case 'Shift':edit(()=>rows(s).forEach(n=>n.at=wrap(n.at+1,t.length)));return say('Shift +1')
        case 'Settings':return page(1)
        case 'Clear':edit(()=>t.patterns[t.pattern]=[]);return say('Cleared')
        case 'Save sound':s.user[s.t]={voice:t.voice??t.preset,tone:copy(t.tone),drums:copy(t.drums)};saveState();return say('Sound saved')
        case 'Reset sound':edit(()=>{t.tone=copy(defaults[s.t]);t.drums={}});emit('sync');return
      }
    }
    function mute(i){
      const t=s.p.tracks[i]
      edit(()=>t.mute=!t.mute)
      emit('sync')
    }
    function turn(k,d,reset){
      const t=track(s),i=+k.slice(1)-1
      if(k==='MASTER'){s.master=clamp(s.master+d,0,100);emit('sync');return}
      if(k==='SELECT'){
        if(s.overlay)s.overlay.i=wrap(s.overlay.i+d,s.overlay.items.length)
        else if(!s.page)s.cursor=wrap(s.cursor+d,5)
        else if(s.door!==null)list()
        else if(s.page===5&&s.current===null)s.target=wrap(s.target+d,3)
        else if(s.page===5)menu('Project',['Slot 1','Slot 2','Slot 3'],'slots',{i:wrap(s.current+d,3)})
        else if(s.page===2)s.bar=wrap(s.bar+d,Math.ceil(t.length/16))
        else if(s.page===3&&!s.t)s.drum=wrap(s.drum+d,27)
        else if(s.page===1||s.page===4)pick(s.t+d,true)
        else list()
        return
      }
      if(k==='ALGO'){
        const m=active(s)
        if(!s.overlay&&m?.variant&&m.proposed(s))return m.variant(s,bus(),d)
        return pick(s.t+d,true)
      }
      if(k==='PRESETS'){
        if(!s.page)page(1)
        edit(()=>{
          t.preset=wrap(t.preset+d,3+Number(!!s.user[s.t]))
          const user=t.preset===3?s.user[s.t]:null
          if(user)t.voice=user.voice??0
          else delete t.voice
          t.tone=copy(user?user.tone:defaults[s.t])
          t.drums=copy(user?user.drums:{})
        })
        emit('sync');say(name(s));return
      }
      if(!/^K[1-4]$/.test(k))return
      if(!s.page){if(!reset)pick(entry[i]);return}
      if(s.overlay)return
      const [label,v,lo,hi,base]=knobs(s)[i], value=reset?base:clamp(v+d,lo,hi)
      if(label==='-')return
      if(s.door!==null)return active(s).knob?.(s,bus(),i,value)
      edit(()=>{
        const h=Object.values(s.held).find(h=>h.kind==='steps'&&h.t===s.t&&h.at!=null)
        const n=h&&rows(s).find(n=>n.at===h.at&&n.key===h.key)
        if(s.page===3){
          if(!s.t&&!t.drums[s.drum])t.drums[s.drum]=copy(t.tone)
          tone(s)[i]=value
        }else if(s.page===2&&n){
          n[['vel','len','chance','key'][i]]=value
          h.key=n.key;h.remove=false
        }else if(label==='Length'){t.length=value;s.bar=Math.min(s.bar,Math.floor((value-1)/16))}
        else if(label==='Pattern'){t.pattern=value-1;t.patterns[t.pattern]??=[]}
        else if(label==='Divide')t.div=value
        else if(label==='Swing')s.p.swing=value
        else if(label==='Tempo')s.p.tempo=value
        else if(label==='Level')t.volume=value
        else if(label==='Pan')t.pan=value
        else if(label==='Space')t.tone[3]=value
      })
      emit('sync')
      if(reset)say('Reset')
    }
    function pulse(){
      s.tick++
      const ahead=s.ahead;s.ahead=null
      if(s.rec&&s.tick%4===0)emit('click',{accent:s.tick%16===0})
      s.p.tracks.forEach((tr,i)=>{
        const at=position(s,tr)
        if(tr.mute||(tr.div===0&&s.tick%2)||player(s,i))return
        tr.patterns[tr.pattern].forEach((n,j)=>{
          if(n.at>=tr.length||!(n.at===at||tr.div===2&&n.at===(at+1)%tr.length))return
          if((e.chance??0)>=n.chance)return
          // Recorded just before this step: the player's own stroke is still sounding.
          if(ahead?.some(a=>a.t===i&&a.at===n.at&&a.key===n.key))return
          const unit=speed(s)/[0.5,1,2][tr.div]
          emit('hit',{id:'loop-'+s.tick+'-'+i+'-'+j,t:i,key:n.key,vel:n.vel,duration:unit*n.len,delay:n.at===at?0:unit})
        })
      })
      for(const d of s.doors)if(d.pulse)d.pulse(s,bus(d))
      emit('clock',{delay:speed(s)})
    }
    function transport(){
      s.play=!s.play
      s.tick=-1
      s.ahead=null
      if(s.play)pulse()
      else{s.rec=s.take=false;emit('halt')}
    }
    function keydown(k){
      const kind=owner(s), w=k[0]==='W',i=+k.slice(1)-1
      const h=s.held[k]={kind,t:s.t}
      if(kind==='door'){
        h.door=s.door
        return active(s).key?.(s,bus(),k,true)
      }
      if(kind==='slots'&&w&&i<3)slot(i)
      if(kind==='mute'&&!w&&i<8)mute(i)
      if(kind==='steps'){
        if(!w){if(!s.t){s.drum=i;emit('hit',{id:k,t:s.t,key:i,vel:90})}return}
        const at=s.bar*16+i,key=s.t?s.key:s.drum
        if(at>=track(s).length)return
        h.at=at;h.key=key;h.pattern=track(s).pattern
        h.remove=rows(s).some(n=>n.at===at&&n.key===key)
        if(!h.remove)edit(()=>rows(s).push(note(at,key)))
        emit('hit',{id:k,t:s.t,key,vel:80})
      }
      if(kind!=='play')return
      if(!s.page)page(1)
      const key=keys.indexOf(k)+(s.t?s.oct*12:0)
      h.key=key
      if(s.t)s.key=key
      else s.drum=key
      emit('hit',{id:k,t:s.t,key,vel:93})
      if(s.rec){
        // A stroke in the second half of a step belongs to the next one.
        const early=s.play&&e.phase>0.5
        if(!s.play)transport()
        const tick=s.tick+Number(early), at=position({...s,tick})
        if(early)s.ahead=[...(s.ahead||[]),{t:s.t,at,key}]
        h.record={at,key,tick,pattern:track(s).pattern}
        edit(()=>{
          if(!rows(s).some(n=>n.at===at&&n.key===key))rows(s).push(note(at,key))
        },true)
      }
    }
    function up(k){
      delete s.pressed[k]
      const h=s.held[k]
      if(h){
        delete s.held[k]
        if(h.kind==='door'&&h.door===s.door)active(s).key?.(s,bus(),k,false)
        emit('off',{id:k})
        if(h.remove&&h.t===s.t&&s.page===2&&s.door===null&&h.pattern===track(s).pattern){
          edit(()=>track(s).patterns[track(s).pattern]=rows(s).filter(n=>n.at!==h.at||n.key!==h.key))
        }
        if(h.record&&s.rec){
          const r=h.record,t=s.p.tracks[h.t]
          const n=t.patterns[r.pattern]?.find(n=>n.at===r.at&&n.key===r.key)
          if(n)edit(()=>n.len=clamp(s.tick-r.tick,1,16),true)
        }
      }
      if(k==='HOME'){
        const tap=s.home===1
        s.home=0
        if(tap)back()
      }
      if(k==='SEL'&&s.sel){
        const unused=s.sel===1
        s.sel=0;s.loan=!s.loan
        if(unused)choose()
      }
    }
    function shortcut(k){
      if(s.home)s.home=3
      s.pinned=false
      const i=+k.slice(1)-1
      if(/^B\d+$/.test(k))return i<8?pick(i):i===10?dup():clip(i===9)
      if(k==='REC'||k==='PLAY')return history(k==='PLAY')
      if(/^K[1-4]$/.test(k))return turn(k,0,true)
      const d=s.doors.findIndex(d=>d.button===k)
      if(d>=0)return openDoor(d)
      // Expert routes retained only as doors when their engines are out of scope.
      const legacy={SEL:'Pitch',GLO:'Route',EDIT:'Sound',SEQ:'Feel',SAVE:'Spore'}
      if(k==='EDIT')return section(3)
      if(legacy[k])menu(legacy[k],['Back'])
    }
    function down(k){
      if(s.pressed[k])return
      s.pressed[k]=true
      const again=s.lastSave
      s.lastSave=false
      s.msg=s.flash=''
      // SEL is a tap only if nothing else used the held key.
      if(s.sel)s.sel=2
      if(k==='HOME'){s.home=1;return}
      if(s.home||s.pinned)return shortcut(k)
      if(keys.includes(k))return keydown(k)
      if(k==='SEL'){
        if(!s.overlay&&s.pref.selHold&&canLoan(s)){
          s.loan=!s.loan;s.sel=1;return
        }
        return choose()
      }
      if(k==='PLAY')return transport()
      if(k==='REC'){s.rec=!s.rec;s.take=false;return}
      if(k==='SAVE'){
        if(s.current===null||again){
          selectTarget()
          page(5,!s.pref.selHold)
          return
        }
        requestSave(s.current);s.lastSave=true;return
      }
      if(k==='SEQ')return section(2)
      if(k==='EDIT')return section(3)
      if(k==='GLO')return section(4)
      if(k==='OCT-'||k==='OCT+'){
        const d=k==='OCT+'?1:-1
        if(owner(s)==='steps')s.bar=wrap(s.bar+d,Math.ceil(track(s).length/16))
        else {s.oct=clamp(s.oct+d,-2,2);say('Oct '+s.oct)}
        return
      }
      const i=s.doors.findIndex(d=>d.button===k)
      if(i>=0)openDoor(i)
    }
    switch(e.type){
      case 'down':down(id);break
      case 'up':up(id);break
      case 'turn':
        if(s.sel)s.sel=2
        s.lastSave=false;s.msg=s.flash=''
        if((s.home||s.pinned)&&/^K/.test(id))shortcut(id)
        else turn(id,e.delta,false)
        break
      case 'hold':if(s.home===1)s.home=2;break
      case 'clock':if(s.play)pulse();break
      case 'expire':s.msg=s.flash='';break
      case 'prefs':s.pref[e.id]=!!e.value;s.loan=false;s.sel=0;break
      case 'ram':s.ram=true;break
      case 'blur':
        for(const [k,h] of Object.entries(s.held))
          if(h.kind==='door'&&h.door===s.door)active(s).key?.(s,bus(),k,false)
        s.home=s.sel=0;s.held={};s.pressed={};s.pinned=s.loan=s.play=s.rec=s.take=false
        s.tick=-1;emit('stop');break
    }
    return {state:s,actions}
  }
  return {initial,step,owner,player,lights,knobs,role:roles,icons,keys,gaps,status,desk,rows,
    track,tone,name,pageName,position,entry,example}
})()
if(typeof module!=='undefined')module.exports=Kern
