// Node 20+ · no package install needed.
const {draw,axis,titles,role,palettes,ratio,rgb565,toolsByPage,beats}=require('./zeichen.js');
const fs=require('node:fs'),zip=require('node:zlib'),assert=require('node:assert/strict')
const root=__dirname+'/', path=root+'bilder/';
fs.mkdirSync(path,{recursive:true})
function be(n){let b=Buffer.alloc(4);b.writeUInt32BE(n>>>0);return b}
function chunk(name,b){
 let c=Buffer.concat([Buffer.from(name),b]),v=-1
 for(let t of c){v^=t;for(let j=0;j<8;j++)v=(v>>>1)^(v&1?0xedb88320:0)}
 return Buffer.concat([be(b.length),c,be(~v)])
}
function write(name,p,w=240,h=240){
 let b=Buffer.alloc((w*3+1)*h),i=0;
 for(let y=0;y<h;y++){b[i++]=0;for(let x=0;x<w;x++){let c=p[y*w+x];b[i++]=c>>16;b[i++]=c>>8;b[i++]=c}}
 fs.writeFileSync(name,Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),chunk('IHDR',Buffer.concat([be(w),be(h),Buffer.from([8,2,0,0,0])])),chunk('IDAT',zip.deflateSync(b,{level:9})),chunk('IEND',Buffer.alloc(0))]))
}
function sheet(name,views,cols=4){
 let w=cols*252+12,h=Math.ceil(views.length/cols)*252+12,p=new Uint32Array(w*h).fill(0x070b11)
 views.forEach(([n,o],i)=>{let {buf}=draw(n,o);for(let y=0;y<240;y++)p.set(buf.subarray(y*240,y*240+240),(12+Math.floor(i/cols)*252+y)*w+12+i%cols*252)})
 write(root+name,p,w,h)
}
for(let n=1;n<=28;n++)write(path+'A'+String(n).padStart(2,'0')+'.png',draw(n).buf)
sheet('MYCEL-28.png',titles.map((_,i)=>[i+1]))
sheet('Wechsel.png',[[9],[10],[10,{muted:1}],[10],[5],[6],[6,{hold:0}],[6,{hits:[0x1110,0x1010,0x4444]}],[7],[8],[14],[15],[25],[26],[29],[30]])


const read=n=>fs.readFileSync(root+n,'utf8')
const page=read('layout.in').replace('/*RENDER*/',()=>read('zeichen.js')).replace('/*UI*/',()=>read('studio.js'))
fs.writeFileSync(root+'MYCEL-Runde-3.html',page)

// An atlas of the exact binary masks used in the web study.
const {atlas,glyph}=require('./zeichen.js')
const masks={}
for(let [,ids] of atlas)for(let id of ids){
 let p=glyph(id)
 masks[id]=Array.from({length:15},(_,j)=>{
  let m=0;for(let i=0;i<15;i++)if(p[(j+3)*21+i+3]!==p[0])m|=1<<i
  return m
 })
}
fs.writeFileSync(root+'zeichen-15.json',JSON.stringify({width:15,height:15,rowOrder:'top to bottom',bit0:'left',masks},null,1)+'\n')

const {signTile}=require('./zeichen.js')
const w=6*148+4,h=10*120+4,wall=new Uint32Array(w*h).fill(0x283248)
Object.keys(masks).forEach((id,i)=>{
 const tile=signTile(id)
 for(let y=0;y<116;y++)wall.set(tile.subarray(y*144,y*144+144),(4+Math.floor(i/6)*120+y)*w+4+(i%6)*148)
})
write(root+'Zeichen.png',wall,w,h)

// Five consecutive presses, the keyboard is drawn below the 240 × 240 display.
const {keyboardLights}=require('./zeichen.js')
const stripW=5*252+12,stripH=336,glo=new Uint32Array(stripW*stripH).fill(0x070b11)
;[9,10,10,10,9].forEach((v,i)=>{
 const o={muted:i===2?1:0}
 const screen=draw(v,o).buf,keys=keyboardLights(v,o)
 for(let y=0;y<240;y++)glo.set(screen.subarray(y*240,y*240+240),(12+y)*stripW+i*252+12)
 for(let y=0;y<68;y++)glo.set(keys.subarray(y*240,y*240+240),(256+y)*stripW+i*252+12)
})
write(root+'GLO.png',glo,stripW,stripH)
