// Run with Node.js after export.cjs. No firmware build is needed.
const {draw,axis,rgb565,palettes,ratio,titles,atlas,glyph,toolsByPage,beatLayers}=require('./zeichen.js')
const assert=require('node:assert/strict')
const masks=require('./zeichen-15.json').masks
let count=0
function checked(n,o){
 const f=draw(n,o)
 assert.equal(f.buf.length,57600)
 for(let [i,[t,x,y,w,h]] of f.labels.entries())for(let [u,a,b,c,d] of f.labels.slice(i+1))
  assert(!(x<a+c&&x+w>a&&y<b+d&&y+h>b),'overlap '+[n,t,u])
 count++;return f
}
function region(f,x,y,w,h){return Array.from({length:w*h},(_,i)=>f.buf[(y+Math.floor(i/w))*240+x+i%w])}
function has(f,k){return f.labels.some(row=>row[0]===k)}
assert.deepEqual(axis,[21,43,65,109,130,174,196,218])
assert.equal(titles.length,28)
assert.equal(Object.keys(masks).length,60)
assert.equal(new Set(Object.values(masks).map(String)).size,60)
for(let [name,mask] of Object.entries(masks)){
 const p=glyph(name)
 for(let j=0;j<21;j++)for(let i=0;i<21;i++)assert.equal(p[j*21+i]!==p[0],!!((mask[j-3]||0)&(1<<(i-3))),name+' mask')
}
for(let theme=0;theme<3;theme++){
 const p=palettes[theme].map(rgb565)
 const ratios=p.slice(3).flatMap(c=>p.slice(0,3).map(base=>ratio(c,base)))
 assert(Math.min(...ratios)>=3)
 let f=Array.from({length:32},(_,i)=>i&&checked(i,{theme}))
 for(let [a,b] of [[5,6],[7,8]]){
  assert.deepEqual(region(f[a],22,62,208,66),region(f[b],22,62,208,66))
  assert.deepEqual(region(f[a],159,0,80,26),region(f[b],159,0,80,26))
  assert.deepEqual(region(f[a],0,184,240,56),region(f[b],0,184,240,56))
 }
 assert.deepEqual(region(f[14],5,50,230,51),region(f[15],5,50,230,51))
 assert.deepEqual(region(f[9],0,184,240,56),region(f[10],0,184,240,56))
 assert.deepEqual(region(f[9],0,33,240,27),region(f[10],0,33,240,27))
 for(let track=0;track<8;track++){
  for(let n of [2,3,4,9,10]){
   const f=checked(n,{theme,track,muted:1<<track})
   for(let i=0;i<8;i++)assert.equal(f.buf[56*240+axis[i]]===p[6],track===i)
  }
  const a=checked(10,{theme,track}),b=checked(10,{theme,muted:1<<track,track})
  for(let i=0;i<8;i++)assert.equal(String(region(a,axis[i]-10,61,20,81))===String(region(b,axis[i]-10,61,20,81)),i!==track)
 }
 for(let [page,list] of Object.entries(toolsByPage)){
  assert(list.length<=6)
  list.forEach((_,pick)=>checked(23,{theme,page,pick}))
 }
 const rhythm=beatLayers.map((_,beat)=>String(region(checked(18,{theme,beat}),4,53,232,70)))
 assert.equal(new Set(rhythm).size,8)
 for(let knob of [0,50,100]){
  for(let i of [9,11,12,20])checked(i,{theme,knob,filter:knob})
  checked(20,{theme,knob,room:true})
 }
 for(let i of [5,6,7,8])for(let pos=0;pos<16;pos++)checked(i,{theme,pos,hold:i%2?undefined:pos})
 for(let i of [16,18,20,22])assert(!has(checked(i,{theme,accepted:true}),'TRY'))
 assert(has(f[25],'NOT SAVED')&&!has(f[25],'SAVED')&&has(f[31],'SAVED'))
 assert(has(f[20],'FEEDBACK')&&has(checked(20,{theme,room:true}),'DECAY'))
 assert(has(f[22],'OCTAVES')&&has(f[22],'GATE'))
 for(let n of [2,5,6,7,8,17,18])assert.equal(f[n].labels.find(a=>a[0]==='SWING')[1],136)
 for(let n of [9,10,11,12,13])assert.equal(f[n].labels.find(a=>a[0]==='SPACE')[1],136)
 let step=ratio(f[6].buf[67*240+43],f[6].buf[67*240+47])
 assert(step>=3)
 console.log(['Nacht','Moos','Kalk'][theme]+': empty step A06 '+step.toFixed(2)+' / minimum tested palette pairs '+Math.min(...ratios).toFixed(2))
}
console.log(count+' renders. 28 base views. 60 unique 15x15 bit masks. OK.')


const {gloLights}=require('./zeichen.js')
for(let t=0;t<8;t++)for(let m=0;m<256;m++){
 const leds=gloLights(10,t,m)
 assert(leds.white.every(n=>n===0))
 assert.equal(leds.black[t],3)
 assert.equal(leds.black.filter(x=>x===3).length,1)
 assert(leds.black.slice(8).every(x=>x===0))
 for(let i=0;i<8;i++)if(i!==t)assert.equal(leds.black[i],m&(1<<i)?1:2)
}
console.log("GLO schematic keyboard: 8 selected tracks x 256 mute masks OK.")
