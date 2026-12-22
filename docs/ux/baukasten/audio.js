// SPDX-License-Identifier: MPL-2.0
// Local audition only. Oscillators and a small shared echo, no device access.
function instrument(){
  let ctx,master,echo,noise,muted=false
  const voices=new Map()
  function start(){
    if(!ctx){
      const C=window.AudioContext||window.webkitAudioContext
      if(!C)return false
      // iPhone: play even with the ring switch on silent.
      try{if(navigator.audioSession)navigator.audioSession.type='playback'}catch{}
      ctx=new C()
      master=ctx.createGain()
      master.gain.value=muted?0:.32
      const limit=ctx.createDynamicsCompressor()
      master.connect(limit).connect(ctx.destination)
      echo=ctx.createDelay()
      echo.delayTime.value=.21
      const feedback=ctx.createGain()
      feedback.gain.value=.29
      echo.connect(feedback).connect(echo)
      echo.connect(master)
      noise=ctx.createBuffer(1,ctx.sampleRate,ctx.sampleRate)
      const data=noise.getChannelData(0)
      for(let j=0;j<data.length;j++)data[j]=Math.random()*2-1
    }
    if(ctx.state!=='running')ctx.resume()
    return true
  }
  function stop(id,fast=false){
    const v=voices.get(id)
    if(!v)return
    if(!fast&&!v.t)return
    clearTimeout(v.timer)
    voices.delete(id)
    const now=fast?ctx.currentTime:Math.max(ctx.currentTime,v.start+.055), tail=fast ? .007 : v.tail
    v.amp.gain.cancelScheduledValues(now)
    v.amp.gain.setTargetAtTime(0,now,tail)
    v.nodes.forEach(n=>n.stop(now+tail*6+.01))
  }
  function sync(s){
    if(!ctx)return
    const now=ctx.currentTime
    master.gain.setTargetAtTime(muted?0:s.master*.0045,now,.01)
    voices.forEach(v=>{
      const t=s.p.tracks[v.t],k=v.t?t.tone:t.drums[v.key]||t.tone
      v.level.gain.setTargetAtTime(t.mute?0:t.volume/100,now,.008)
      v.pan.pan.setTargetAtTime(t.pan/50,now,.015)
      if(!v.t)return
      v.filter.frequency.setTargetAtTime(120*2**(k[0]/15),now,.012)
      v.color.gain.setTargetAtTime(.035+k[2]/100,now,.012)
      v.send.gain.setTargetAtTime(k[3]/140,now,.012)
      v.tail=.018+k[1]*k[1]/24000
    })
  }
  function hit(s,e){
    if(!ctx)return
    stop(e.id,true)
    const t=s.p.tracks[e.t], k=e.t?t.tone:t.drums[e.key]||t.tone
    const now=ctx.currentTime+(e.delay||0)/1000, v={t:e.t,key:e.key,nodes:[],start:now}
    voices.set(e.id,v)
    for(const n of ['amp','level','color','send']) v[n]=ctx.createGain()
    v.filter=ctx.createBiquadFilter()
    v.pan=ctx.createStereoPanner()
    v.color.connect(v.filter)
    v.filter.connect(v.amp).connect(v.level).connect(v.pan).connect(master)
    v.pan.connect(v.send).connect(echo)
    v.send.gain.value=0
    const osc=(type,f,dest=v.filter)=>{
      const o=ctx.createOscillator()
      o.type=type;o.frequency.value=f;o.connect(dest);v.nodes.push(o);return o
    }
    const gain=v.amp.gain,vol=e.vel/100
    const preset=t.voice??t.preset
    if(e.t===0){
      const n=((e.key%11)+11)%11,len=.045+k[1]*.006, f=[56,174,5500,284,113,4060,265,730,940,1788,3600][n]*2**((k[0]-50)/60+preset*.16)
      const hiss=[1,2,5,9,10].includes(n)
      if(hiss){
        const src=ctx.createBufferSource()
        src.buffer=noise;src.loop=true;src.connect(v.filter);v.nodes.push(src)
        v.filter.type=n===1?'bandpass':'highpass'
        if(n===1)osc('triangle',f)
      }else{
        const o=osc(preset===1?'triangle':'sine',f)
        o.frequency.setValueAtTime(f*(1+k[2]*.045),now)
        o.frequency.exponentialRampToValueAtTime(f,now+.062)
        if(n>=3)osc('sine',f*1.52,v.color)
        v.color.gain.value=.35
      }
      v.filter.frequency.value=hiss?f*(.4+k[3]/85):180+k[3]*65
      gain.setValueAtTime(.0001,now)
      gain.exponentialRampToValueAtTime(vol*(.16+k[2]*.005),now+.003)
      gain.exponentialRampToValueAtTime(.0001,now+len*(n===2?.35:1))
      v.nodes.forEach(o=>{o.start(now);o.stop(now+len+.01)})
      v.timer=setTimeout(()=>{if(voices.get(e.id)===v)voices.delete(e.id)},(len+.05)*1000+(e.delay||0))
    }else{
      const f=440*2**((53+e.key-69)/12)*(e.t===1?.5:1)
      const types=['sine','triangle','sawtooth','square']
      const o=osc(types[([0,1,1,2,3,0,1,0][e.t]+preset)%4],f)
      osc(types[(e.t+preset)%4],f*[1,2,1.5,1.008,2.01,3,4.01,1.42][e.t],v.color)
      if(e.t===7)o.frequency.exponentialRampToValueAtTime(f*3,now+.32)
      const attack=e.t===3?.085:.007
      gain.setValueAtTime(0,now);gain.linearRampToValueAtTime(.2*vol,now+attack)
      gain.setTargetAtTime([0,.15,.09,.085,.075,.04,.003,.035][e.t]*vol,now+attack,e.t===6?.11:.26)
      v.nodes.forEach(n=>n.start(now))
      if(e.duration)v.timer=setTimeout(()=>stop(e.id),e.duration+(e.delay||0))
    }
    sync(s)
  }
  function mute(s){
    muted=!muted
    sync(s)
    return muted
  }
  // Metronome, only while recording. Straight to the output, never in the pattern.
  function click(accent){
    if(!ctx||muted)return
    const o=ctx.createOscillator(),g=ctx.createGain(),now=ctx.currentTime
    o.frequency.value=accent?1760:1175
    g.gain.setValueAtTime(accent?.3:.17,now)
    g.gain.exponentialRampToValueAtTime(.0001,now+.035)
    o.connect(g).connect(master)
    o.start(now);o.stop(now+.04)
  }
  function run(s,e){
    if(e.type==='silence'||e.type==='release'){
      for(const id of voices.keys())if(id.startsWith(e.group))stop(id,e.type==='silence')
    }
    if(e.type==='click')click(e.accent)
    if(e.type==='hit')hit(s,e)
    if(e.type==='sync')sync(s)
    if(e.type==='off')stop(e.id)
    if(e.type==='stop'||e.type==='halt'){
      for(const id of [...voices.keys()])if(e.type==='stop'||id.startsWith('loop-')||id.startsWith('part-'))stop(id,true)
      sync(s)
    }
  }
  return {start,mute,run}
}
