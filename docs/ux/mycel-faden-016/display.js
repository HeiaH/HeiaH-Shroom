// SPDX-License-Identifier: MPL-2.0
// The LCD is a 240 × 240 design drawing. Masks and bitmap text come from MYCEL.
const $=id=>document.getElementById(id);
let ctx=$('lcd').getContext('2d',{alpha:false});
const cream='#fff5da',purple='#cbb2ff',red='#ff6952',green='#7ef3ae',yellow='#ffd12a';
let hole,bg,panel,tape,rail,key,lip,quiet,line,bed;
function palette(tone){[hole,bg,panel,tape,rail,key,lip,quiet,line,bed]=ART.tones.slice(tone*10,tone*10+10)}
function rect(x,y,w,h,c){ctx.fillStyle=c;ctx.fillRect(Math.round(x),Math.round(y),w,h)}
function box(x,y,w,h,c,r=3,stroke){
  ctx.fillStyle=c;ctx.beginPath();ctx.roundRect(x,y,w,h,r);ctx.fill();
  if(stroke){ctx.strokeStyle=stroke;ctx.beginPath();ctx.roundRect(x+.5,y+.5,w-1,h-1,r);ctx.stroke()}
}
function stamp(target,rows,w,x,y,k,c){
  target.fillStyle=c;
  rows.forEach((v,r)=>{for(let i=0;i<w;i++)if(v&(1<<(w-1-i)))target.fillRect(x+i*k,y+r*k,k,k)})
}
function icon(name,x,y,c=cream,k=1){
  stamp(ctx,ART.icons[name],15,Math.round(x-7*k),Math.round(y-7*k),k,c)
}
function label(t,x,y,c=cream,k=1){
  const s=String(t);
  for(let i=0;i<s.length;i++){
    const m=ART.chars[s[i]];
    if(!m)throw Error('Glyph '+s[i]);
    stamp(ctx,m,5,Math.round(x-(s.length*3-i*6)*k),y,k,c);
  }
}
function cap(t,x,y,w,c=cream,on=false){
  box(x-w/2,y,w,21,on?c:hole,4,c);label(t,x,y+7,on?hole:c)
}
function topLCD(){
  const alert=inBin()||phase==='confirm'||phase==='blocked',col=alert?red:purple;
  const title=phase==='map'?'HOME':phase==='blocked'?'LOCKED':phase==='confirm'?'CHECK':alert?'BIN':spec().title;
  box(0,0,240,26,panel,0);box(5,3,41,20,col);
  icon(alert?'CLEAR':spec().sign,16,13,hole);label('T'+(track+1),35,10,hole);
  if(phase!=='base')icon('LOAN',59,13,col);
  label(title,(phase==='base'?55:74)+3*title.length,10,phase==='base'?cream:col);
  for(let i=0;i<4;i++)box(144+i*8,10,5,6,i===beat?purple:rail,1);
  icon('NOTE',185,13,quiet);label(bpm,205,10,line);
  rect(222,9,10,8,line);rect(223,10,8,6,panel);rect(224,11,6,4,cream);rect(232,11,2,4,line)
}
function miniKeys(x,y,w,h,whites,blacks,focus){
  const pitch=w/16;
  for(let i=0;i<16;i++){
    const id='W'+(i+1),on=whites.includes(id);
    box(x+i*pitch,y,pitch-1,h,id===focus?purple:on?cream:rail,2);
    if(on&&inBin())rect(x+pitch*i+pitch/2-2,y+h-7,3,4,red)
  }
  blackAfter.forEach((a,i)=>{
    const id='B'+(i+1),on=blacks.includes(id);
    box(x+(a+1)*pitch-4,y,7,Math.round(.59*h),id===focus?purple:on?cream:hole,1);
    if(on&&inBin())rect(x+(a+1)*pitch-2,y+4,3,3,red)
  })
}
function objectSign(obj,x,y,c){
  if(mode===0){
    // miniature chord, with a different voicing for each scale degree
    const n=obj.d;for(let i=0;i<3;i++)rect(x-7+i*5,y+4-4*i-(n%3)+1,5,3,c);
  }else icon(obj.sign,x,y,c)
}
function rowLCD(){
  const row=items(),bin=inBin(),last=recent();
  icon(spec().sign,14,39,bin?red:purple);
  label(bin?spec().target:spec().part,29+(bin?spec().target:spec().part).length*3,36,line);
  label((mode===2?'B1 - B8':'W9 - W16'),195,36,cream);
  for(let i=0;i<8;i++){
    const x=5+29*i,mid=x+13,item=row[i],picked=mode===2&&track===i;
    const mark=!!item&&bin,lit=!!item&&nextKey()===keyAt(i),fresh=last&&last.at===i;
    box(x,53,27,79,picked?bed:item?panel:hole,4,lit?purple:picked?purple:item?key:rail);
    if(item){
      const tint=mode===0?ART.degree[item.d]:mode===1?purple:cream;
      if(mode===0){
        label(item.name,mid,62,tint);objectSign(item,mid,86,cream);
        rect(x+5,99,17,3,tint)
      }else if(mode===1){
        icon(item.sign,mid,69,tint);
        for(let j=0;j<8;j++){
          const h=3+Math.round(item.shape[j]*1.8);
          rect(x+5+2*j,104-h,2,h,tint)
        }
        label(item.name,mid,84,cream);
      }else{
        objectSign(item,mid,68,picked?purple:cream);label('P'+item.p,mid,83,cream);
        for(let j=0;j<8;j++)rect(x+5+2*j,96,1,item.bits[j]?7:2,item.bits[j]?purple:quiet)
      }
      if(item.locked)icon('LOCK',mid,117,yellow);
      else if(item.shared)icon('FOLLOW',mid,117,yellow);
      else if(mark)icon('CLEAR',mid,117,red);
      else label(mode===0?(''+item.d):mode===1?item.bars+'B':'T'+(i+1),mid,114,quiet);
    }else if(fresh)icon('NO',mid,91,red);
    else rect(x+10,92,7,2,rail);
    const lbl=keyAt(i);
    label(lbl,mid,139,lit?purple:item?cream:lip);
    if(lit)rect(mid-9,148,18,2,purple)
  }
  const ids=row.map((o,i)=>o?keyAt(i):'').filter(Boolean);
  if(!bin&&showCue()){
    box(4,153,232,29,panel,4);cue(167,false)
  }else miniKeys(8,156,224,24,mode===2?[]:ids,mode===2?ids:[],bin?nextKey():null)
}
function mapLCD(){
  icon('BANK',15,40,purple);label('TRACK',47,37);
  for(let i=0;i<8;i++){
    const x=5+29*i;
    box(x,53,27,44,i===track?purple:panel,4,i===track?purple:rail);
    const c=i===track?hole:cream;icon(roles[i],x+13,67,c);label('B'+(i+1),x+13,84,c)
  }
  const names=['GROOVE','HARMONY','IDEA','SONG','LIVE'];
  for(let i=0;i<5;i++){
    const x=6+34*i;
    box(x,106,30,44,panel,4,rail);icon(names[i],x+15,120,i===activeModule()?purple:line);label('W'+(i+1),x+15,136,cream)
  }
  const c=any()?red:lip;
  box(188,106,46,44,hole,4,c);icon('CLEAR',211,120,c);label('W16',211,136,c);
  if(history){
    icon('UNDO',25,169,redo?lip:green);label('REC',49,166,redo?lip:cream);
    icon('REDO',105,169,redo?green:lip);label('PLAY',134,166,redo?cream:lip)
  }
  if(any()){rect(209,156,4,5,red);rect(207,163,8,3,red);icon(spec().sign,211,175,cream)}
}
function alertLCD(){
  const locked=phase==='blocked',c=locked?yellow:red,who=request?.index,clip=mode===2?items()[who]:null;
  icon(locked?'LOCK':'CLEAR',120,62,c,2);
  const title=locked?'UNDO FULL':clip?'T'+(who+1)+' / P'+clip.p:mode===0?'ALL CHORDS':'ALL PARTS';
  label(title,120,93,cream,2);
  if(locked){label('NOTHING DELETED',120,128,yellow);label('NO UNDO SPACE',120,153,line)}
  else if(clip){
    if(clip.shared){icon('FOLLOW',68,132,yellow);label('2 SCENES',127,129,yellow)}
    else if(request.replace)label('LAST CLIP UNDO LOST',120,129,yellow);
    else label('1 SCENE',120,129,line);
    label(request.replace?'REPLACE UNDO?':'CLEAR CLIP?',120,154,cream)
  }else{
    label(items().filter(Boolean).length+' / 8',120,126,line);
    label('CLEAR ALL?',120,151,c)
  }
  cap('HOME',locked?120:60,198,66,line);
  if(!locked){cap('SEL',160,198,45,red);icon('CLEAR',203,208,red)}
}
function cue(y,choosing){
  const past=localHistory(),code=past?(redo?'PLAY':'REC'):'W16',tint=past?green:any()?red:lip;
  cap('HOME',33,y-10,45,purple,past&&!choosing&&beat%2===0);
  label('>',66,y-3,quiet);cap(code,100,y-10,44,choosing?purple:cream,past&&choosing&&beat%2===0);
  label('=',135,y-3,line);icon(past?(redo?'REDO':'UNDO'):'CLEAR',159,y,tint);
  if(past)label(redo?'REDO':'UNDO',202,y-3,tint);
  else{icon(spec().sign,184,y,cream);label('BIN',214,y-3,tint)}
}
function hintStrip(){
  box(4,187,232,49,panel,5);
  const b=inBin(),x1=29;
  if(b){
    cap('HOME',x1,195,42,line);icon('YES',66,205,green);label('DONE',40,222,line);
    if(canSel()){
      cap('SEL',139,195,37,line);icon('LOAN',172,205,quiet);icon('CLEAR',203,205,red);
      label(mode===2?'T'+(track+1)+' / P'+items()[track].p:'ALL',176,222,red)
    }else label('EMPTY',176,204,quiet);
  }else if(phase==='map'){
    cue(211,true)
  }else{
    for(let i=0;i<4;i++){
      const c=['#90d4ff','#73f0a2','#ffd12a','#ff6d28'][i],x=33+i*58;
      icon(spec().params[i][0],x,203,c);label(spec().params[i][1],x,220,cream)
    }
  }
}
function draw(){
  palette(theme);rect(0,0,240,240,bg);topLCD();
  if(phase==='blocked'||phase==='confirm')alertLCD();
  else{
    if(phase==='map')mapLCD();else rowLCD();
    hintStrip();
    const event=recent();
    if(event&&phase!=='map'){
      box(4,28,232,23,hole,3);
      icon(event.sign,16,39,event.color);
      label(event.text,124,36,event.color)
    }
  }
  if($('modal').open&&!$('catalog').hidden)drawCards();
  for(const name of ['mirror','big'])$(name).getContext('2d').drawImage($('lcd'),0,0)
}

// The review sheet is read-only. Actions and signs are packed from bk_hint_strip().
const cards=[
  ['TRACKS','Spur wählen'],['TRASH','Papierkorb öffnen'],['UNDO','Rückgängig'],
  ['REDO','Wiederholen'],['COPY','Im Raster kopieren'],['PASTE','Im Raster einsetzen'],
  ['SEQ','Von der Übersicht zu den Steps'],['STEP','Im Raster die Belegung wechseln'],['MUTE','Im Mixer die Belegung wechseln'],
  ['BACK','Eine Ebene zurück'],['MORE','Eine Ebene weiter'],['PRESET','Nächster Klang'],
  ['GROOVE','Groove öffnen'],['KEYS','Akkorde öffnen'],['SONG','Song öffnen'],
  ['LIVE','Live öffnen'],['LIST','Liste zeigen']
];
function initCards(){
  for(const [name,title] of cards){
    const row=document.createElement('div'),c=document.createElement('canvas'),s=document.createElement('strong');
    s.textContent=title;c.width=232;c.height=29;c.id='tip'+name;
    c.setAttribute('aria-label',ART.hints[name].slice(0,2).join(' '));
    row.append(s,c);$('cards').append(row)
  }
}
function turn(x,dir){
  // Ring around a knob with a moving tick. The arrow head remains legible at rest.
  ctx.save();ctx.translate(x,14);ctx.scale(dir,1);
  ctx.strokeStyle=cream;ctx.lineWidth=1.5;
  ctx.beginPath();ctx.arc(0,0,6,0,Math.PI*2);ctx.stroke();
  const t=(matchMedia('(prefers-reduced-motion: reduce)').matches?3:beat)*.6-2.6;
  ctx.beginPath();ctx.moveTo(0,0);ctx.lineTo(5*Math.cos(t),5*Math.sin(t));ctx.stroke();
  ctx.strokeStyle=purple;ctx.lineWidth=2;
  ctx.beginPath();ctx.arc(0,0,10.5,-2.8,-.25);ctx.stroke();
  ctx.beginPath();ctx.moveTo(6,-5);ctx.lineTo(11,-1);ctx.lineTo(14,-6);ctx.stroke();ctx.restore()
}
function drawCards(){
  const lcd=ctx;
  try{
    for(const [name] of cards){
      ctx=$('tip'+name).getContext('2d');rect(0,0,232,29,panel);
      const [a,b,result,sign]=ART.hints[name],rotation=b==='<'||b==='>',bin=name==='TRASH';
      const tint=bin?red:name==='UNDO'||name==='REDO'?green:purple;
      if(!b)icon('TAP',33,14,cream);
      cap(a,b?32:88,4,52,cream);
      if(rotation)turn(94,b==='>'?1:-1);
      else if(b){label('>',66,11,line);cap(b,96,4,42,cream)}
      label('=',130,11,line);icon(sign,151,14,tint);
      if(bin){icon(spec().sign,175,14,cream);label('BIN',207,11,red)}
      else if(name==='TRACKS'){
        for(let i=0;i<8;i++)rect(167+i*7,8,5,13,i===track?purple:quiet)
      }else label(result,195,11,tint)
    }
  }finally{ctx=lcd}
}
