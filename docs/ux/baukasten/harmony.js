// SPDX-License-Identifier: MPL-2.0
// Browser module. Stored progressions are independent of the two instrument
// patterns. The monitor and edited proposal only live while this page is open.
const Harmony = (() => {
  const id='harmony'
  const shapes=[
    ['Pop', [1,5,6,4]], ['Soul',[2,5,1,6]], ['Turn',[1,6,2,5]],
    ['Rise',[4,5,6,5]], ['Loop',[1,4,1,5,6,4,2,5]]
  ]
  const colors=['Triad','7th','Add9','Open']
  const notes='C C# D D# E F F# G G# A A# B'.split(' ')
  const scales=[[0,2,4,5,7,9,11],[0,2,3,5,7,8,10]]
  const base=()=>({key:0,shape:0,color:0,bass:0,slots:[...shapes[0][1]]})
  const saved=s=>s.p.parts?.[id]
  const current=s=>s.part?.draft||saved(s)||base()
  const wrap=(v,n)=>(v%n+n)%n
  const keyName=k=>notes[k%12]+(k>=12?'m':'')
  // Keys are relative to F3. The existing T2 sound is one octave lower.
  function chord(q,degree){
    const scale=scales[Math.floor(q.key/12)]
    const pitch=i=>scale[i%7]+12*Math.floor(i/7)
    const d=degree-1, r=pitch(d)
    const root=wrap(q.key-5,12)+r
    // A flat ninth on a minor or diminished degree only clashes. Keep the triad.
    const triad=[0,2,4].map(i=>pitch(d+i)-r)
    const seventh=pitch(d+6)-r
    const minor=triad[1]===3, dim=triad[2]===6
    const quality=dim?'dim':minor?'m':''
    let suffix=quality, intervals=triad
    if(q.color===1){
      suffix=dim?'m7b5':minor?'m7':seventh===11?'maj7':'7'
      intervals=[...triad,seventh]
    }else if(q.color===2&&pitch(d+8)-r===14){
      suffix+='add9'
      intervals=[...triad,pitch(d+8)-r]
    }else if(q.color===3){
      intervals=[0,triad[2],triad[1]+12]
    }
    const tonic=notes[(q.key+r)%12]
    return {name:tonic+suffix,short:tonic+(dim?'o':quality),
      keys:intervals.map(i=>root+i),bass:wrap(root+5,12)-5}
  }
  const active=s=>s.door!==null&&s.doors[s.door].id===id
  const bass=s=>current(s).bass
  const at=(s,q)=>s.play?Math.floor(s.tick/16)%q.slots.length:s.part?.slot??0
  function knobs(s){
    const q=current(s)
    return [
      ['Key',q.key,0,23,0,'pick',keyName(q.key),true],
      ['Phrase',q.shape,0,shapes.length-1,0,'pick',q.custom?'Own':shapes[q.shape][0]],
      ['Color',q.color,0,colors.length-1,0,'pick',colors[q.color]],
      ['Bass',bass(s),0,1,0,'pick',bass(s)?'T2':'Off']
    ]
  }
  // Audition voices have their own bus. Never release a player's T3 note
  // or a recorded pattern hit when replacing the monitored chord.
  function voice(s,a,q,degree,withBass,held=false){
    a.silence()
    if(!degree)return
    const c=chord(q,degree)
    const duration=held?0:s.play?a.barLeft*.94:1350
    c.keys.forEach((key,i)=>a.hit(i,2,key,59,duration))
    if(withBass)a.hit('bass',1,c.bass,86,duration)
  }
  function listen(s,a){
    const q=current(s)
    voice(s,a,q,s.part.held?.degree||q.slots[at(s,q)],bass(s),!!s.part.held)
  }
  function pulse(s,a){
    if(s.tick%16)return
    const live=active(s)
    if(live&&s.part.held)return
    const q=live?current(s):saved(s)
    if(q)voice(s,a,q,q.slots[at(s,q)],live?bass(s):q.bass)
  }
  function open(s,a){
    s.part={slot:0,held:null,draft:null}
    listen(s,a)
  }
  function knob(s,a,i,v){
    const q=current(s)
    if(i===3){
      // K4 is a mixer-like switch, not a proposal: it stays after HOME and
      // takes the phrase on display with it. Both are one undo step.
      if(v===q.bass)return
      a.write({...q,bass:v})
      s.part.draft=null
    }else{
      const next={...q}
      if(i===0)next.key=v
      if(i===1){
        delete next.custom
        next.shape=v
        next.slots=[...shapes[v][1]]
        s.part.slot=0
      }
      if(i===2)next.color=v
      s.part.draft=next
    }
    listen(s,a)
  }
  function key(s,a,k,down){
    const m=s.part
    if(!down){
      if(m.held?.id===k){
        m.held=null
        if(s.play)listen(s,a)
        else a.release()
      }
      return
    }
    if(!k.startsWith('W'))return
    const n=+k.slice(1)
    if(n<=8){
      m.held={id:k,degree:n}
      listen(s,a)
      return
    }
    const i=n-9,q=current(s)
    if(m.held){
      m.slot=i
      // Holes are silent bars. W9..W16 are absolute positions, never append.
      const slots=[...q.slots]
      while(slots.length<=i)slots.push(0)
      slots[i]=m.held.degree
      m.draft={...q,slots,custom:true}
    }else if(!q.slots[i])a.say('Hold W1-8')
    else if(!s.play){
      m.slot=i
      listen(s,a)
    }else a.say('Hold W1-8')
  }
  const proposed=s=>!!s.part.draft||!saved(s)
  function leave(s,a){
    // Leaving a preview during playback brings back this bar's stored voicing.
    if(!s.play)return a.silence()
    if(!proposed(s)&&!s.part.held)return
    const q=saved(s)
    if(q)voice(s,a,q,q.slots[at(s,q)],q.bass)
    else a.silence()
  }
  function take(s,a){
    if(!proposed(s))return false
    a.write(current(s))
    s.part.draft=null
    a.say('Taken','SEL')
    return true
  }
  // While Harmony plays the bass, the player's own T2 notes rest untouched.
  const plays=s=>(active(s)?bass(s):saved(s)?.bass)?[1]:[]
  function discard(s,a){
    if(!s.part.draft)return false
    open(s,a)
    a.say('Cancelled')
    return true
  }
  function lights(s,k){
    if(k[0]!=='W')return 0
    const n=+k.slice(1),q=current(s),pos=at(s,q),degree=s.part.held?.degree||q.slots[pos]
    if(n<=8)return n===degree?3:1
    return q.slots[n-9]?(n-9===pos?3:2):1
  }
  function draw(s,ui){
    const {rect,box,text,pitch,icon,ink,dim,soft,dark,bg}=ui
    const q=current(s),pos=at(s,q),degree=s.part.held?.degree||q.slots[pos]
    const preview=proposed(s),borrow=s.loan
    icon('chord',7,35,2)
    const label=degree?chord(q,degree).name:'-'
    pitch(label,36,36,ink,label.length>6?2:3)
    text(preview?'PREVIEW':'PART',232,34,preview?dim:ink,1,false,true)
    text(bass(s)?'T3 + T2':'T3',232,49,ink,1,false,true)
    // Each column lines up a bar, its chord and its white destination key.
    for(let i=0;i<8;i++){
      const x=4+29*i,on=i===pos,d=q.slots[i]
      const fill=d&&!preview, paper=fill?ink:bg, fg=fill?bg:ink
      box(x,65,27,39,on?ink:d?dim:soft,paper)
      if(d){
        const c=chord(q,d).short
        pitch(c,x+13,72,fg,c.length<=2?2:1,true)
        text(String(d),x+13,92,fill?bg:dim,1,true)
      }else text('-',x+13,82,soft,1,true)
      if(on)rect(x,106,27,3,ink)
      text(borrow?'W'+(i+9):i+1,x+13,113,on?ink:dim,1,true)
    }
    rect(3,125,234,17,dark)
    text(borrow?(s.part.held?'W9-16  PLACE':'W1-8  HOLD'):s.pref.selHold?'HOLD SEL  KEYS':'HOME+W2  KEYS',8,130,ink)
    text(preview?'SEL  TAKE':'SEL  MENU',176,130,ink)
  }
  return {id,name:'Harmony',icon:'chord',button:'W2',group:1,initial:true,
    open,leave,draw,lights,key,knob,knobs,take,discard,pulse,in_use:p=>!!p.parts?.[id],
    proposed,plays,variant:(s,a,d)=>knob(s,a,1,wrap(current(s).shape+d,shapes.length))}
})()
if(typeof module!=='undefined')module.exports=Harmony
