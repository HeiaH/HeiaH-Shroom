// SPDX-License-Identifier: MPL-2.0
// Native 240 x 240 framebuffer. Glyphs are 5 x 7 bitmaps.
const LCD = (canvas,K) => {
  const ctx=canvas.getContext('2d')
  ctx.imageSmoothingEnabled=false
  const ink='#eef2ed',dim='#989fa8',soft='#343b44',dark='#161a21',bg='#090c10',red='#ff5a5a'
  const caps=['#9bdcff','#9af0ba','#ffd34a','#ff8139']
  const alphabet='ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 +-/:.?!<>=*#'
  const bitmaps=[
    '0e11111f111111','1e11111e11111e','0f10101010100f','1e11111111111e','1f10101e10101f','1f10101e101010',
    '0f10101311110f','1111111f111111','0e04040404040e','0702020202120c','11121418141211','1010101010101f',
    '111b1515111111','11191915131311','0e11111111110e','1e11111e101010','0e11111115120d','1e11111e141211',
    '0f10100e01011e','1f040404040404','1111111111110e','11111111110a04','1111111515150a','11110a040a1111',
    '11110a04040404','1f01020408101f','0e11131519110e','040c040404040e','0e11010204081f','1e01010e01011e',
    '02060a121f0202','1f10101e01011e','0e10101e11110e','1f010204080808','0e11110e11110e','0e11110f01010e',
    '00000000000000','0004041f040400','0000001f000000','01010204081010','00040000000400','00000000000606',
    '0e110102040004','04040404040004','02040810080402','08040201020408','00001f001f0000','00150e1f0e1500','0a0a1f0a1f0a0a'
  ]
  const glyphs={
    beat:[0x401,0x202,0x104,0x7ff,0x401,0x5d1,0x551,0x5d1,0x401,0x7ff,0x202],
    bass:[0x00e,0x01f,0x016,0x028,0x050,0x1a0,0x340,0x6a0,0x620,0x3c0,0x180],
    chord:[0x20,0x38,0x20,0xe0,0xe0,0x20,0x20,0xe0,0xe0,0x20,0xe0],
    pad:[0,0x1c0,0x220,0x41c,0x402,0x22,0x1c2,0x200,0x400,0x3fe,0],
    // Arrow over a depressed key. Lead keeps the beamed notes, Keys the piano.
    play:[0x070,0x070,0x1fc,0x0f8,0x070,0x020,0x707,0x505,0x575,0x777,0x070],
    lead:[0x00f,0x07f,0x079,0x041,0x041,0x041,0x047,0x047,0x3c0,0x3c0,0x180],
    keys:[0,0x7ff,0x555,0x555,0x555,0x555,0x489,0x489,0x489,0x7ff,0],
    pluck:[0x20,0x020,0x104,0x050,0x020,0x7ff,0x020,0x050,0x104,0x20,0x20],
    fx:[0x0f8,0x084,0x102,0x7ce,0x110,0x0f8,0x048,0x090,0x120,0x100,0x200],
    live:[0x108,0x318,0x18c,0x0c6,0x063,0x031,0x063,0x0c6,0x18c,0x318,0x108],
    song:[0,0x7ff,0,0x7c0,0,0x3ff,0,0x0fc,0,0x01f,0],
    env:[0x080,0x080,0x140,0x140,0x220,0x23c,0x402,0x402,0x401,0x401,0x7ff],
    lfo:[0,0x180,0x240,0x240,0x420,0x421,0x021,0x012,0x012,0x00c,0],
    arp:[0x003,0,0x00c,0,0x030,0,0x0c0,0,0x300,0,0x600],
    home:[0x020,0x050,0x088,0x104,0x202,0x401,0x202,0x272,0x252,0x252,0x3de],
    slots:[0x7fe,0x492,0x492,0x4f2,0x402,0x402,0x5fa,0x50a,0x50a,0x50a,0x7fe],
    steps:[0,0x777,0x777,0x777,0,0x777,0x777,0x777,0,0x777,0x777],
    mute:[0,0x40,0xc0,0x1c9,0x7c6,0x7c6,0x7c9,0x1c0,0xc0,0x40,0]
  }
  function rect(x,y,w,h,c){ctx.fillStyle=c;ctx.fillRect(Math.floor(x),Math.floor(y),Math.floor(w),Math.floor(h))}
  function box(x,y,w,h,c,f=bg){rect(x,y,w,h,c);rect(x+1,y+1,w-2,h-2,f)}
  const music={m:'00001a15151515',o:'0e110e00000000',b:'10101e11111e00',
    a:'00000e010f110f',j:'0200060202120c',d:'01010f1111110f',i:'04000c0404040e'}
  function text(str,x,y,c=ink,z=1,center=false,right=false,pitch=false){
    str=String(str)
    if(center)x-=Math.floor((str.length*6-1)*z/2)
    if(right)x-=(str.length*6-1)*z
    for(const l of str){
      const bits=(pitch&&music[l])||
        bitmaps[alphabet.indexOf(l.toUpperCase())]||bitmaps[36]
      for(let j=0;j<7;j++){
        const row=parseInt(bits.slice(2*j,2*j+2),16)
        for(let i=0;i<5;i++)if(row&(16>>i))rect(x+i*z,y+j*z,z,z,c)
      }
      x+=6*z
    }
  }
  function icon(key,x,y,z=1,c=ink){
    ;(glyphs[key]||glyphs.lead).forEach((bits,j)=>{
      for(let i=0;i<11;i++)if(bits&(1<<(10-i)))rect(x+i*z,y+j*z,z,z,c)
    })
  }
  function draw(s,model){
    const t=K.track(s),p=s.p,active=K.position(s),home=K.desk(s),d=s.doors[s.door]
    rect(0,0,240,240,bg)
    rect(0,0,240,27,dark)
    if(s.page||home){
      text('T'+(s.t+1),6,7,ink,2)
      icon(K.icons[s.t],34,8)
      const title=home?'HOME':d?d.name:['','Overview','Grid','Sound','Mixer','Project'][s.page]
      text(title,53,title.length>8?10:7,ink,title.length>8?1:2)
    }else{text('SHROOM',6,7,ink,2);text('NEXT',84,11,dim)}
    text(p.tempo,174,7,ink,2)
    if(s.play){for(let i=0;i<5;i++)rect(213+i,9+i,1,9-i*2,ink)}
    else rect(213,10,6,6,dim)
    rect(226,10,7,7,s.rec?red:soft)
    const col=[bg,'#686e77','#a0a9b3',ink]
    if(home){
      for(let i=0;i<8;i++){
        const x=5+29*i,selected=i===s.t
        box(x,33,26,34,selected?ink:soft,selected?ink:dark)
        icon(K.icons[i],x+8,38,1,selected?bg:ink)
        text('B'+(i+1),x+13,54,selected?bg:dim,1,true)
      }
      for(let i=0;i<5;i++){
        const x=5+i*46, st=K.status(s,i)
        box(x,72,43,35,st===2?ink:soft,st===1?ink:bg)
        if(st)icon(s.doors[i].icon,x+15,77,1,st===1?bg:ink)
        else text('+',x+21,75,dim,2,true)
        text(s.doors[i].name,x+21,94,st===1?bg:ink,1,true)
      }
      text('B9 COPY   B10 PASTE   B11 DOUBLE',120,114,ink,1,true)
      text('REC UNDO      PLAY REDO',120,129,dim,1,true)
    }else if(s.overlay){
      const o=s.overlay
      if(['ask','confirm'].includes(o.kind)){
        icon(o.kind==='ask'?s.doors[o.target].icon:'slots',103,36,3)
        if(o.action==='Save here')text('SLOT '+(o.slot+1),153,49)
        text(o.title,120,79,ink,2,true)
        text('HOME  /  NO',18,115,dim)
        rect(137,106,84,25,ink);text('SEL  YES',179,115,bg,1,true)
      }else{
        const from=Math.min(Math.max(0,o.i-3),Math.max(0,o.items.length-5))
        text(o.title,8,33,dim);text((o.i+1)+'/'+o.items.length,204,33,dim)
        o.items.slice(from,from+5).forEach((item,j)=>{
          const y=45+19*j,i=from+j,on=i===o.i
          if(on)rect(5,y,230,18,ink)
          text(item,13,y+2,on?bg:ink,2)
          if(o.kind==='parts'&&i<6)text(['+','ON','USED'][K.status(s,i)],196,y+6,on?bg:dim)
          else if(on)text('SEL',204,y+6,bg)
        })
      }
    }else if(d?.draw){
      d.draw(s,{rect,box,text,icon,ink,dim,soft,dark,bg,
        pitch:(label,x,y,c,z,center)=>text(label,x,y,c,z,center,false,true)})
    }else if(d){
      icon(d.icon,98,45,4)
      text(d.name,120,99,ink,2,true)
      text('HOME  <',8,129,dim)
      text('PREVIEW',181,129,dim)
    }else if(!s.page){
      for(let i=0;i<4;i++){
        const x=5+i%2*116,y=32+Math.floor(i/2)*45,on=s.cursor===i
        box(x,y,113,42,on?ink:soft,on?ink:dark)
        icon(K.icons[K.entry[i]],x+7,y+10,2,on?bg:ink)
        text(['Beat','Bass','Melody',s.doors[1].name][i],x+36,y+17,on?bg:ink,1)
      }
      rect(5,123,229,17,s.cursor===4?ink:dark)
      text(s.slots[s.current]?'SEL   CONTINUE  '+(s.current+1):'SEL   START',120,128,s.cursor===4?bg:ink,1,true)
    }else if(s.page===1){
      s.p.tracks.forEach((tr,i)=>{
        const y=30+14*i,on=i===s.t, at=K.position(s,tr)
        if(on)rect(3,y,234,13,ink)
        const c=on?bg:tr.mute?soft:dim
        icon(K.player(s,i)?.icon||K.icons[i],7,y+1,1,c)
        text('T'+(i+1)+' '+K.role[i],24,y+3,c)
        const seq=tr.patterns[tr.pattern]
        for(let j=0;j<16;j++){
          const hit=seq.some(n=>n.at===j+(s.play?Math.floor(at/16)*16:0)),now=s.play&&at%16===j
          rect(91+j*9,y+(now?1:hit?3:5),7,now?11:hit?7:3,hit||now?c:on?'#bbc0c4':j%4?soft:'#626975')
        }
      })
    }else if(s.page===2){
      text((K.player(s,s.t)?K.player(s,s.t).name+' PLAYS':!s.t?'DRUM GRID':'PIANO ROLL')+'    '+(s.bar+1)+'/'+Math.ceil(t.length/16),8,34,dim)
      text(s.loan?'WRITE':'PLAY',191,34)
      const base=s.t?s.key-4:Math.min(19,Math.max(0,s.drum-4))
      const names=['C','C#','D','D#','E','F','F#','G','G#','A','A#','B']
      for(let j=0;j<8;j++){
        const key=base+7-j
        const held=Object.values(s.held).some(h=>h.t===s.t&&h.key===key)
        const activeRow=key===(s.t?s.key:s.drum),pitch=53+key-(s.t===1?12:0)
        rect(4,48+j*11,20,10,held?ink:activeRow?dim:soft)
        const label=s.t?names[pitch%12]+(Math.floor(pitch/12)-1):['KD','SN','HH','CL','TM','OH','RM','CB','BL','SH','CY'][key%11]
        text(label,14,49+j*11,held||activeRow?bg:ink,1,true)
        for(let i=0;i<16;i++){
          const x=26+i*13,at=i+16*s.bar,hit=K.rows(s).some(n=>n.at===at&&n.key===key)
          rect(x,48+j*11,12,10,hit?ink:at>=t.length?bg:i%4?dark:soft)
          if(s.play&&at===active)rect(x,48+j*11,2,10,hit?bg:ink)
        }
      }
    }else if(s.page===3){
      text(K.name(s),120,38,ink,2,true)
      const [a,b,c,h]=K.tone(s)
      for(let i=0;i<220;i++){
        const x=i/220,wave=Math.sin((4+c/12)*Math.PI*2*x)+.28*Math.sin((a+15)*x)
        const amp=28*Math.exp(-x*(100-b)/32)
        rect(10+i,93,1,1,dark)
        rect(10+i,93+wave*amp,1,2+Math.floor(h/24),ink)
      }
      text(K.player(s,s.t)?K.player(s,s.t).name+' PLAYS':s.t?K.role[s.t]:'PAD '+(s.drum+1),8,130,dim)
      text('PRESET '+(t.preset+1),178,130,dim)
    }else if(s.page===4){
      p.tracks.forEach((tr,i)=>{
        const x=6+29*i
        icon(K.icons[i],x+5,35,1,i===s.t?ink:dim)
        for(let j=0;j<12;j++)rect(x+1,112-j*5,19,4,tr.mute?dark:j<tr.volume*.12?i===s.t?ink:dim:soft)
        text(tr.mute?'X':'T'+(i+1),x+11,126,i===s.t?ink:dim,1,true)
      })
    }else{
      s.slots.forEach((slot,i)=>{
        const x=6+77*i,on=i===s.target
        box(x,40,73,90,on?ink:soft,on?ink:dark)
        const c=on?bg:ink
        text(i+1,x+37,51,c,4,true)
        text(i===s.current?'OPEN':slot?'SAVED':'EMPTY',x+36,89,c,1,true)
        text(on&&s.current===null?'SEL SAVE':'W'+(i+1),x+36,111,c,1,true)
      })
    }
    if(!home&&!s.overlay&&s.msg){
      box(9,65,222,39,ink)
      text(s.msg,120,78,ink,s.msg.length>17?1:2,true)
    }
    rect(0,144,240,36,dark)
    const m=model.mode
    icon(m==='door'?d.icon:m,7,156)
    text(m==='play'?'T'+(s.t+1):m==='steps'?'16':m==='slots'?'1-3':m==='mute'?'X':'',25,158)
    const led=k=>col[model.levels[K.keys.indexOf(k)]]
    for(let i=0;i<16;i++)rect(45+i*12,149,10,25,led('W'+(i+1)))
    K.gaps.forEach((n,j)=>box(45+n*12-5,148,9,16,bg,led('B'+(j+1))))
    K.knobs(s).forEach(([label,v,lo,hi,base,type,caption,isPitch],i)=>{
      const x=60*i,c=caps[i]
      rect(x+1,181,58,59,dark)
      text('K'+(i+1),x+6,186,c)
      for(let j=0;j<=i;j++)rect(x+49-5*j,188,3,3,c)
      if(!s.page){icon(K.icons[K.entry[i]],x+19,200,2,c)}
      else if(label!=='-'){
        const f=(v-lo)/(hi-lo||1)
        if(type==='pick'){
          if(hi-lo>10){
            rect(x+6,200,48,5,soft)
            rect(x+6+43*f,200,5,5,c)
          }else{
            const u=48/(hi-lo+1)
            for(let k=lo;k<=hi;k++)rect(x+6+u*(k-lo),200,u-2,5,k===v?c:soft)
          }
        }else{
          const start=lo<0?24:0
          rect(x+6,200,48,4,soft)
          rect(x+6+Math.min(start,48*f),200,Math.max(1,Math.abs(48*f-start)),4,c)
        }
        const value=caption??(label==='Divide'?['1/8','1/16','1/32'][v]:v)
        text(value,x+30,209,ink,label==='Divide'||String(value).length>4?1:2,true,false,isPitch)
      }
      text(label,x+30,228,c,1,true)
    })
    canvas.setAttribute('aria-label','T'+(s.t+1)+' '+K.pageName(s)+' / '+model.mode)
  }
  return {draw,caps}
}
