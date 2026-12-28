// SPDX-License-Identifier: MPL-2.0
const $=id=>document.getElementById(id);
const linkId=n=>'A'+String(n).padStart(2,'0');
const source='<!doctype html>\n'+document.documentElement.outerHTML;
let n=9,view=0,state={},theme=0,origin=9;
const option=()=>({...state,theme});
const newEl=(tag,cls='',str='')=>{let q=document.createElement(tag);q.className=cls;if(str)q.textContent=str;return q};
function button(parent,name,fn,cls=''){
 let b=newEl('button',cls,name);b.onclick=fn;parent.append(b);return b
}
function showPixels(c,data){
 const ctx=c.getContext('2d'),raw=ctx.createImageData(c.width,c.height);
 for(let j=0;j<data.length;j++){let k=data[j];raw.data.set([k>>16,(k>>8)&255,k&255,255],j*4)}
 ctx.putImageData(raw,0,0);return c
}
function bitmap(w,h,pixels){let c=newEl('canvas');c.width=w;c.height=h;c.setAttribute('aria-hidden','true');return showPixels(c,pixels)}
function crop(x,y,w,h){
 let a=new Uint32Array(w*h);for(let i=0;i<h;i++)a.set(buf.subarray((i+y)*240+x,(i+y)*240+x+w),i*w);return a
}
function notify(msg,flag=''){
 $('reply').className='advice '+flag;$('reply').textContent=msg
}
function transition(v,st={},s='',flag=''){
 n=v;state=st;paint();if(s)notify(s,flag);
}
function load(v,scroll=false){
 origin=v;transition(v);if(scroll)$('stage').scrollIntoView({block:'start'})
}
function single(k,v,info='',st={},cls=''){
 return button($('actions'),k,()=>transition(v,st,info),'key '+cls)
}
function action(k,fn,cls=''){return button($('actions'),k,fn,'key '+cls)}
function range(name,min,max,val,fn,display=String){
 let row=newEl('label','dial'),inp=newEl('input'),out=newEl('output','',display(val));
 inp.type='range';inp.min=min;inp.max=max;inp.value=val;
 inp.oninput=()=>{out.textContent=display(+inp.value);fn(+inp.value);redraw()};
 row.append(name,inp,out);$('turn').append(row)
}
function redraw(){
 let frame=draw(n,option());showPixels($('screen'),frame.buf);
 $('screen').setAttribute('aria-label',$('title').textContent+'. '+$('desc').textContent);
 return frame
}
function deny(s='Dieser Knopf hat keine zweite Belegung. HOME führt zurück.'){
 return e=>{
  let b=e.currentTarget;
  if(!matchMedia('(prefers-reduced-motion: reduce)').matches)b.animate([{opacity:.38},{opacity:1},{opacity:.38},{opacity:1}],{duration:320});
  notify('Zwei Lichtsignale · '+s,'warn')
 }
}
function paint(){
 const parent=$('actions'),old=parent.contains(document.activeElement)?document.activeElement.textContent:'';
 const extra={29:'Song hören',30:'Teile setzen',31:'Gesichert'};
 $('index').textContent=(n<=28?linkId(n)+' / 28':'Zusatzbild')+'  ·  '+(keys[n-1]||['HOME + W4','HOME + W4','SEL'][n-29]);
 $('title').textContent=state.page?'Werkzeuge · '+state.page:state.active?'Aufnahme läuft':titles[n-1]||extra[n];
 $('desc').textContent=state.page?'SELECT bewegt die Auswahl. Die Zeichen zeigen die Werkzeuge dieser Seite. Das Kürzel darunter führt später schneller ans Ziel.':n===28&&state.active?'Die erste Note hat die Aufnahme gestartet. Der gefüllte Kreis zeigt die laufende Aufzeichnung.':state.accepted?'Die Vorschau wurde im Bild übernommen. Die Frage ist verschwunden.':info[n-1]||['Die Tasten spielen noch das Instrument. Ein weiterer Aufruf schaltet sie auf Teile und Plätze.','W1 bis W8 wählen Teile. W9 bis W16 bestimmen ihre Position. B1 bis B8 schalten die Instrumente des Teils.','Dieses Bild zeigt den Erfolg nach SEL. Es wurden keine Daten gesichert.'][n-29];
 $('badge').textContent=([25,26,31].includes(n)?'SAVE · E2 OFFEN':n===29||n===30?'SONG · E3 OFFEN':'GRIFFE · ENTWURF');
 $('turn').replaceChildren();parent.replaceChildren();const fr=redraw();
 notify('Bildbeispiel · '+(keys[n-1]||'Vorschlag')+' am FM-1.');
 let track=fr.track;
 const tools=(page,entry=23)=>action('SEL',()=>transition(entry,{page,from:n,track,clip:state.clip,restore:state}));
 const backToGrid=(v,t)=>[5,6,7,8].includes(v)?(t===0?5:7)+(v%2===0?1:0):v;
 const backPreview=(v,params={})=>single('HOME',v,'Versuch verworfen. Der bisherige Zustand ist wieder da.',params);
 if(fr.pending){
  const src={16:14,18:17,20:19,22:21,27:6}[n];
  backPreview(state.from||src,state.restore||{});
  action('SEL',()=>transition(n===27?(state.from||6):n,n===27?{...state.restore,hits:[0x1511,0x1010,0x4444]}:{...state,accepted:true},'Übernommen. Im Projekt am Gerät wurde nichts geändert.','ok'),'ok');
  action('GLO',deny('Die Vorschau bleibt. HOME verwirft, SEL übernimmt.'));
  action('SAVE',deny('Erst die Vorschau entscheiden.'));
  notify('Offene Vorschau · Probiere auch GLO oder SAVE.','warn')
  if(n===18)range('K1 · Rhythm',0,7,state.beat??0,x=>state.beat=x,x=>beatNames[x]);
  if(n===20){action(state.room?'Echo':'Room',()=>transition(n,{...state,room:!state.room}));range(state.room?'K4 · Decay':'K4 · Feedback',0,100,state.knob??62,x=>state.knob=x,x=>x+' %')}
 }else if(n===1){
  single('SEL',2,'Die acht Spuren liegen über B1 bis B8.',{},'main');
  for(let j of [0,1,4,2])single('K'+([0,1,4,2].indexOf(j)+1),2,'Spur T'+(j+1)+' ist ausgewählt.',{track:j})
 }else if(n<=4){
  let from=state.from||(n===4?6:2);
  if(n===2){
   single('HOME',3,'Die Karte bleibt offen. B2 wählt die zweite Spur.',{track},'main');tools('HOME');
   single('GLO',9,'',{track});single('SEQ',track?7:5,'',{track});
   single('HOME + W4',29,'Die Klaviatur spielt noch. Ein zweiter Aufruf zeigt Teile.',{track})
  }else{
   single('HOME',from,'Die Karte ist wieder zu.',{...state.restore,track},'main')
   action('B2',()=>transition(backToGrid(from,1),{...state.restore,track:1},'T2 gewählt. Die Karte geht zu.'));
   if(n===3)action('B9',deny('Kopieren gehört ins Raster. Dort SEL drücken.'));
   single('W1',17);single('W2',14,'',{track});single('W4',29,'',{track})
   if(n===4){
    action('B9',()=>transition(from,{...state.restore,clip:true,track},'Kopiert. HOME halten öffnet die Karte erneut.','ok'));
    action('B10',state.clip?()=>transition(27,{from,restore:state.restore,track}):deny('Zwischenablage leer. Zuerst B9.'));
    single('B11',27,'Vor dem Ändern beide Takte vergleichen.',{from,restore:state.restore,track});
   }
   notify('HOME blieb nach dem Loslassen offen. Weiter mit nur einem Finger.')
  }
 }else if(n<=8){
  let write=n%2===0;
  action('SEQ',()=>transition(n+(write?-1:1),{...state,hold:undefined},write?'Die Tasten spielen wieder.':'Jetzt setzen die Tasten Schritte. Der Loop bleibt gleich.'),'main')
  if(write){
   if(n===6){
    for(let j of [0,1,2])action('B'+(j+1),()=>transition(n,{...state,row:j,hold:undefined},'Die Reihe ist ausgewählt. Die Schritte bleiben unverändert.'));
    action('W1 halten',()=>transition(6,{...state,hold:0},'K1 bis K4 gehören jetzt zum gehaltenen Schritt.'))
   }
   action('W1',()=>{
    const hits=(state.hits||[0x1111,0x1010,0x4444]).slice();hits[state.row||0]^=1;
    transition(n,{...state,hits,tune:(state.tune??0x108)^1,hold:undefined},'Schritt 1 umgeschaltet. W1 erneut macht es rückgängig.','ok')
   })
  }
  single('HOME halten',4,'Karte im Raster. B9 kopiert, B10 setzt ein.',{from:n,track,clip:state.clip,restore:state});
  tools('SEQ')
  notify(write?'W1 bearbeitet das Raster. SEQ gibt die Tasten zurück.':'Ein weiterer Druck auf SEQ ändert nur die Belegung.')
 }else if(n<=10){
  action('GLO',()=>transition(19-n,{...state,knob:undefined},n===9?'Die Lautsprecher zeigen jetzt die stummen und hörbaren Spuren.':'Die Fader sind zurück. Die Stummschaltung bleibt erhalten.'),'main')
  if(n===10)for(let i=0;i<8;i++)action('B'+(i+1),()=>{
    let muted=(state.muted||0)^(1<<i);
    transition(n,{...state,last:i,muted},'T'+(i+1)+(muted>>i&1?' stumm.':' wieder hörbar.')+' T'+(track+1)+' bleibt gewählt.','ok')
  })
  else{
   range('K4 · Level',0,100,state.knob??[83,68,51,42,76,45,65,35][track],v=>{state.knob=v;state.levels={...state.levels,[track]:v}})
   tools('GLO')
  }
  range('ALGO · Spur',1,8,track+1,v=>{track=state.track=v-1;state.last=v-1;delete state.knob;if(n===9){let level=state.levels?.[v-1]??[83,68,51,42,76,45,65,35][v-1];$('turn').querySelector('input').value=level;$('turn').querySelector('output').textContent=level}},v=>'T'+v)
  notify(n===9?'Drücke GLO. Die acht Spalten bleiben an Ort und Stelle.':'Tippe B1 zweimal. Achte auf das Dreieck über der Spur.')
 }else if(n<=13){
  if(n===11)single('K2 drehen',12,'Die rechte Flanke wandert mit K2.',{...state},'main');
  if(n===11)range('K1 · Filter',0,100,state.filter??65,v=>state.filter=v)
  if(n===12)range('K2 · Release',0,100,state.knob??72,v=>state.knob=v)
  if(n!==13)single('PRESETS',13)
  action('EDIT',deny());tools('EDIT')
 }else if(n===14||n===15||n===16){
  single('HOME + W2',n===15?14:15,'Die Klaviatur wechselt. Die Folge bleibt gleich.',{track,phrase:state.phrase||n===16},'main');
  single('K2 drehen',16,'Eine andere Folge steht zur Wahl.',{from:n,track,restore:state})
  tools('HARMONY',24);if(n===15)range('Stufe halten',1,8,state.degree+1||1,v=>state.degree=v-1,v=>'W'+v)
 }else if([17,18,19,20,21,22].includes(n)){
  const name=n<=18?'GROOVE':n<=20?'FX':'ARP';
  if(!state.accepted)single('K1 drehen',n+1,'Versuch läuft. HOME verwirft, SEL übernimmt.',{},'main')
  action(name,deny());tools(name);single('HOME',2)
 }else if(n===23||n===24){
  const pg=state.page||(n===23?'SEQ':'HARMONY'),list=toolsByPage[pg],p=state.pick||0;
  const label=list[p];const turn=d=>transition(n,{...state,pick:(p+d+list.length)%list.length});
  action('‹ SELECT',()=>turn(-1));action('SELECT ›',()=>turn(1));
  const back=state.from||({SEQ:6,HARMONY:14,HOME:2,GLO:9,EDIT:11,GROOVE:17,SONG:29,ARP:21,FX:19}[pg]||2);
  action('SEL',e=>{
   if(label==='paste'&&!state.clip)return deny('Leer. B9 kopiert den Takt.')(e);
   if(label==='undo')return transition(n,{...state,redo:!state.redo},state.redo?'Wiederholt.':'Der nächste Griff bietet Wiederholen an.');
   if(label==='copy')return transition(back,{...state.restore,track,clip:true},'Kopiert. SEL zeigt jetzt Einfügen.','ok')
   if(label==='double'||label==='paste')return transition(27,{from:back,restore:state.restore,track});
   if(label==='clear')return notify('Zum Leeren muss die Rückfrage bestätigt werden. Hier wird nichts gelöscht.','warn')
   const dest={groove:17,song:29,harmony:14,bank:13,unmute:9}[label];
   if(dest)return transition(dest,{});
   notify('Zeichenvorschau · '+signWords[label]+'. Die Ausführung gehört in den Simulator.')
  },'ok');
  single('HOME',back,'Werkzeuge geschlossen.',{...state.restore,track,clip:state.clip})
  notify('Werkzeugleiste · SELECT wählt. SEL bestätigt. HOME schließt.')
 }else if([25,26,31].includes(n)){
  if(n===25){
   action('SAVE',deny('Noch ungesichert. SEL würde auf W1 speichern.'))
   single('SEL',31,'Nur ein Bild. Es wurden keine Gerätedaten geschrieben.',{},'ok');
   single('W2',26);single('HOME',2,'Ohne Speichern zurück.')
   notify('Vorschlag E2 · SAVE allein sichert hier noch nichts.','warn')
  }else if(n===26){
   action('SELECT',()=>transition(n,{action:1-(state.action||0)}),'main');
   action('SEL',()=>notify(state.action?'Vor dem Überschreiben von W2 wäre eine Rückfrage nötig.':'Ungesicherte Änderungen müssen vor dem Öffnen geprüft werden.','warn'));
   single('HOME',25)
   notify('W2 ist belegt. Diese Studie endet vor dem Überschreiben.')
  }else single('HOME',2)
 }else if(n===28){
  if(!state.active)action('W1',()=>transition(28,{active:true},'Erster Ton gespielt. Aufnahme läuft.','ok'),'main');
  single('REC',2,'Aufnahme beendet.')
 }else if(n===29||n===30){
  single('HOME + W4',59-n,'Die Abfolge bleibt unverändert.',{track},'main');
  single('HOME',2);notify('E3 · Die zweite Belegung im Song ist ein Vorschlag.')
 }
 if(n>4&&![...parent.children].some(b=>b.textContent==='HOME'))action('HOME',()=>transition(2,{track},'Zurück zur Übersicht.'));
 if(old)[...parent.children].find(b=>b.textContent===old)?.focus({preventScroll:true})
 for(let b of $('thumbs').children)b.setAttribute('aria-pressed',+b.dataset.n===n)
}


function cardButton(parent,v,num,label,obj={}){
 let b=button(parent,'',()=>{view=0;tabs();load(v,true);if(Object.keys(obj).length)transition(v,obj)},'thumb');
 b.dataset.n=v;b.setAttribute('aria-pressed',parent===$('thumbs')&&n===v)
 let pic=bitmap(240,240,draw(v,{...obj,theme}).buf);
 let cap=newEl('div','caption');cap.append(newEl('b','',num),newEl('span','',label))
 b.append(pic,cap);return b
}
function thumbs(){
 $('thumbs').replaceChildren();titles.forEach((t,i)=>cardButton($('thumbs'),i+1,linkId(i+1),t))
}
function makeAtlas(){
 const root=$('atlas');root.replaceChildren()
 root.append(newEl('p','note','Originalzeichen auf einem Raster von 15 × 15 Pixeln. Die vergrößerte Ansicht macht einzelne Pixel sichtbar. Darunter stehen acht Rhythmen aus den MYCEL-Tabellen.'))
 for(let [title,ids,names] of atlas){
  let wall=newEl('div','wall');root.append(newEl('h2','',title),wall)
  ids.forEach((s,i)=>{
   let item=newEl('div','glyph'),group=newEl('div');
   startDrawing(theme);icon(s,10,10,ink,bg);item.append(bitmap(21,21,crop(0,0,21,21)));
   group.append(newEl('small','',title===atlas[0][0]?'T'+(i+1)+' / B'+(i+1):ids===drum?'B'+(i+1):title===atlas[2][0]?'HOME + W'+(i+1):shortNames[s]?'HOME + '+shortNames[s]:s),newEl('h3','',names[i]));
   item.append(group);wall.append(item)
  })
 }
 root.append(newEl('h2','','Rhythmen'),newEl('p','note','Wähle ein Muster für A18. Treffer in den Ebenen bis MORE 2, ohne Fill. Mehrere Schichten können zum selben Klang gehören.'))
 let wall=newEl('div','wall rhythm');root.append(wall);
 beatNames.forEach((name,i)=>{
  let b=button(wall,'',()=>{view=0;tabs();load(18,true);transition(18,{beat:i})});
  draw(18,{theme,beat:i});b.append(bitmap(240,81,crop(0,46,240,81)),newEl('h3','',name))
 })
 let p=newEl('div','preview');root.append(p);
 p.append(newEl('h2','','Werkzeugleisten über SEL'),newEl('p','note','Jede Leiste enthält höchstens sechs Ziele. Die Ansicht für Wiederholen ersetzt Zurücknehmen nach dem ersten Undo.'));
 let g=newEl('div','wall');p.append(g);
 for(let k in toolsByPage)cardButton(g,k==='HARMONY'?24:23,'SEL',k,{page:k})
}
const sequences=[
 ['GLO · Pegel und Mute','Unter dem Display siehst du die Tastenlichter, schematisch zwischen zwei Schlägen. B1 bleibt hell, weil T1 gewählt ist. Am durchgestrichenen Lautsprecher siehst du, dass T1 stumm ist.',[[9,'Pegel'],[10,'GLO erneut'],[10,'B1 · Stumm',{muted:1}],[10,'B1 · Laut'],[9,'GLO · Zurück']]],
 ['SEQ · Drums','Gleicher Takt, gleiche Kick. Erst das Loslassen von W1 ändert den Schritt, wenn du keinen Regler drehst.',[[5,'Spielen'],[6,'SEQ erneut'],[6,'W1 halten',{hold:0}],[6,'W1 loslassen',{hits:[0x1110,0x1010,0x4444]}]]],
 ['SEQ · Töne und Akkorde','Die gleichen zwei Töne vor und nach SEQ. Bei Harmony bleiben die Akkordplätze gleich.',[[7,'Töne spielen'],[8,'SEQ erneut'],[14,'Harmony'],[15,'HOME + W2 erneut']]],
 ['HOME · Auswahl und Abkürzung','Die erste Folge beginnt auf der Übersicht. Die zweite beginnt im bereits geöffneten Raster.',[[2,'Übersicht'],[3,'HOME'],[6,'Raster'],[4,'HOME halten und lösen']]],
 ['Song · E3 offen','Der erste Aufruf lässt die Tastatur zum Spielen frei. Erst der nächste leiht sie an den Song aus.',[[29,'HOME + W4'],[30,'Erneut aufrufen']]],
 ['SAVE · E2 offen','SAVE allein und ein zweites SAVE schreiben nichts. SEL würde im Beispiel auf den eigenen Platz sichern.',[[25,'SAVE · Noch offen'],[25,'Erneut · Gesperrt'],[31,'SEL · Gesichert']]],
 ['Regler · Wirkung und Auswahl','Der Wert verändert sein Zeichen. Beim Raum heißt die Ausklingdauer Decay, beim Echo heißt die Rückkopplung Feedback.',[[11,'Klang'],[12,'K2 · Release'],[20,'Echo'],[20,'Raum',{room:true}]]]
];
function makePaths(){
 const root=$('sequences');root.replaceChildren();
 for(let [title,descr,items] of sequences){
  let wall=newEl('div','wall');root.append(newEl('h2','',title),newEl('p','note',descr),wall);
  if(items.length===5)wall.classList.add('glo')
  items.forEach(([num,t,obj],i)=>{
   const elem=cardButton(wall,num,'0'+(i+1),t,obj)
   if(num===9||num===10)elem.insertBefore(bitmap(240,68,keyboardLights(num,obj)),elem.lastChild)
  })
 }
}
function tabs(){
 $('atlas').hidden=view!==1;$('study').hidden=view!==0;$('sequences').hidden=view!==2;$('scale').hidden=!!view;
 ['views','signs','paths'].forEach((id,i)=>$(id).setAttribute('aria-pressed',i===view))
 $('head').textContent=['28 Ansichten für MYCEL','Die Zeichen des FM-1','Was ein Griff verändert'][view];
 if(view===1)makeAtlas();if(view===2)makePaths()
}
function download(url,name){let a=newEl('a');a.href=url;a.download=name;a.click()}
$('save').onclick=()=>download($('screen').toDataURL(),'MYCEL-R3-'+linkId(n)+'.png')
$('download').onclick=()=>{
 const u=URL.createObjectURL(new Blob([source],{type:'text/html;charset=utf-8'}));download(u,'MYCEL-Runde-3.html');setTimeout(()=>URL.revokeObjectURL(u),30000)
}
$('theme').onchange=()=>{theme=$('theme').selectedIndex;thumbs();tabs();redraw()}
$('mono').onchange=()=>document.body.classList.toggle('mono',$('mono').checked)
$('real').onchange=()=>$('bezel').classList.toggle('real',$('real').checked)
$('reset').onclick=()=>load(origin)
$('prev').onclick=()=>load(n>1&&n<=28?n-1:28)
$('next').onclick=()=>load(n%28+1)
document.onkeydown=e=>{if(!view&&!['SELECT','INPUT'].includes(e.target.tagName)&&!e.altKey&&!e.ctrlKey&&!e.metaKey){
 if(e.key==='ArrowLeft')$('prev').click();if(e.key==='ArrowRight')$('next').click()
}}
;['views','signs','paths'].forEach((id,i)=>$(id).onclick=()=>{view=i;tabs()})
for(let [l,id] of [['HOME',2],['SEQ',5],['GLO',9],['Harmony',14],['Song',29],['SAVE',25]])button($('jump'),l,()=>load(id,true))
startDrawing();mushroom(19,19);showPixels($('mark'),crop(0,0,38,38));thumbs();tabs();load(9)

