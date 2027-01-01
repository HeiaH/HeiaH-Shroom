// SPDX-License-Identifier: MPL-2.0
const specs=[
  {name:'Akkorde',title:'HARMONY',target:'CHORDS',part:'C MAJOR',sign:'HARMONY',
    head:'Einen Akkord löschen',sub:'Entferne G auf W10. Der Platz bleibt frei, die anderen Akkorde bleiben stehen.',
    targetKey:'W10',params:[['NOTE','KEY'],['BANK','PHRASE'],['CHORDS','NOTES'],['KEYS','SCALE']]},
  {name:'Songteile',title:'SONG',target:'PARTS',part:'SONG',sign:'SONG',
    head:'Einen Songteil löschen',sub:'Entferne den Aufbau auf W10. Der Drop rückt vom dritten auf den zweiten Platz.',
    targetKey:'W10',params:[['SONG','SONG'],['BANK','WHO'],['WIDE','BARS'],['LOAN','INTO IT']]},
  {name:'Clips',title:'HOME',target:'CLIPS',part:'SCENE 1',sign:'BANK',
    head:'Einen Clip löschen',sub:'Entferne den Melodieclip mit B5. T3 bleibt ausgewählt, der Klang von T5 bleibt erhalten.',
    targetKey:'B5',params:[['NOTE','TEMPO'],['WIDE','LENGTH'],['ECHO','SWING'],['VOL','LEVEL']]}
];
const roles=['KIT','BASS','CHORDS','PLUCK','MELODY','PAD','KEYS','SPARK'];
const blackAfter=[0,1,2,4,5,7,8,9,11,12,14];
const tones=['Graphit','Blaugrau','Tanne'];
const bpm=120, period=60000/bpm,bar=period*4;
document.documentElement.style.setProperty('--period',period+'ms');
function examples(){
  // Untimed examples only. A clip refers to a pattern, not a sound.
  return [
    ['C','G','Am','F','Dm','Em','F','G'].map((name,i)=>({name,d:[1,5,6,4,2,3,4,5][i],id:i})),
    [['IN','INTRO','Intro',4,'11223344'],['BLD','BUILD','Aufbau',8,'12334567'],['DRP','DROP','Drop',8,'77555556'],['BRK','BREAK','Break',4,'32222223'],['MAX','CLIMAX','Höhepunkt',8,'56778788'],['END','OUTRO','Outro',4,'76543211']].map(([name,sign,de,bars,shape],i)=>({name,sign,de,bars,shape,id:i})).concat([null,null]),
    [1,3,1,0,2,1,4,0].map((p,i)=>p?{id:i,sign:roles[i],p,shared:i===2,locked:i===6,bits:Array.from('1011110011010010'.slice(i,i+8),Number)}:null)
  ]
}
let data=examples(),mode=0,phase='base',track=2,theme=1,beat=0,history=null,redo=false,session=0,last=null,request=null,info='',idle=Date.now();
const items=()=>data[mode],spec=()=>specs[mode],any=()=>items().some(Boolean),inBin=()=>phase==='bin';
const keyAt=i=>(mode===2?'B'+(i+1):'W'+(i+9));
const activeModule=()=>[1,3,-1][mode];
const recent=()=>last&&Date.now()-last.time<bar?last:null;
const localHistory=()=>history?.mode===mode;
const showCue=()=>localHistory()||any()&&Math.floor((Date.now()-idle)/(2*bar))%2===1;
const canSel=()=>any()&&(mode!==2||!!items()[track]);
const hw={},userInterface=$('machine');
function flash(text,sign='YES',color=green,at=-1){last={text,sign,color,at,time:Date.now()}}
function reset(){
  data=examples();history=null;redo=false;last=request=null;phase='base';track=2;idle=Date.now();session++;
  info='Die drei Beispiele sind zurückgesetzt. Beginne mit <b>HOME</b>.';render()
}
function choose(n,title=''){
  mode=n;phase='base';last=request=null;idle=Date.now();info=title;session++;render()
}
function suggested(){
  const target=spec().targetKey;
  if(items().some((x,i)=>x&&!x.locked&&keyAt(i)===target))return target;
  const i=items().findIndex(x=>x&&!x.locked);
  return i<0?'HOME':keyAt(i)
}
function nextKey(){
  if(phase==='confirm'||phase==='blocked')return 'HOME';
  if(phase==='map'){
    if(localHistory())return redo?'PLAY':'REC';
    return any()?'W16':'HOME'
  }
  if(inBin()){
    if(history&&history.session===session&&!redo)return 'HOME';
    return suggested()
  }
  return 'HOME'
}
function pathKeys(){
  if(phase==='blocked'||phase==='confirm')return {keys:['HOME'],idx:0};
  if(inBin())return nextKey()==='HOME'?{keys:['HOME'],idx:0}:{keys:['HOME','W16',nextKey()],idx:2};
  if(localHistory())return {keys:['HOME',redo?'PLAY':'REC'],idx:phase==='map'?1:0};
  if(!any())return{keys:['HOME'],idx:0};
  return {keys:['HOME','W16',suggested()],idx:phase==='map'?1:0}
}
function guidance(){
  if(info)return info;
  if(phase==='map')return localHistory()?'Tippe <b>'+(redo?'PLAY':'REC')+'</b> für '+(redo?'Wiederholen':'Rückgängig')+'. W16 öffnet wieder den Papierkorb.':'Drücke die <b>letzte weiße Taste W16</b>. Sie öffnet die Auswahl.';
  if(inBin()&&nextKey()==='HOME')return 'Mit <b>HOME</b> verlässt du die Auswahl.';
  if(inBin())return mode===2?'Mit <b>B1–B8</b> wählst du einen belegten Clip. Die Kette markiert mehrere Szenen, das Schloss schützt vor Datenverlust.':'Tippe <b>'+nextKey()+'</b> oder einen anderen belegten Platz. HOME beendet die Auswahl.';
  return 'Tippe im Modell auf <b>HOME</b>. Folge dann der leuchtenden Taste.'
}
function act(k){
  if($('modal').open)return;
  info='';last=null;idle=Date.now();
  if(phase==='blocked'||phase==='confirm'){
    if(k==='HOME'){
      phase='bin';request=null;flash('UNCHANGED','YES',green);
      info='Alles bleibt erhalten. Du bist wieder in der Auswahl.'
    }else if(k==='SEL'&&phase==='confirm'){
      const {index,all}=request;request=null;phase='bin';remove(index,all)
    }
  }else if(k==='HOME'){
    if(inBin()){
      phase='base';
      info=localHistory()&&!redo?'Auswahl beendet. Jetzt <b>HOME → REC</b> für Rückgängig.':'Auswahl beendet. HOME öffnet die Karte erneut.'
    }else if(phase==='map'){mode=2;phase='base';info='Zurück in der Übersicht. Deine Beispiele bleiben erhalten.'}
    else phase='map';
  }else if(phase==='map'){
    if(k==='W16'){
      if(any()){phase='bin';session++}
      else{phase='base';flash('EMPTY','OFF',line);info='Der Bereich ist bereits leer.'}
    }else if(k==='REC'||k==='PLAY'){
      if(history&&redo===(k==='PLAY')){
        const h=history;mode=h.mode;const current=items();data[mode]=h.snapshot;h.snapshot=current;
        redo=!redo;phase='base';session++;
        flash(redo?'RESTORED':'REMOVED',redo?'UNDO':'REDO',green);
        info=redo?'Zurückgeholt. <b>HOME → PLAY</b> wiederholt den Schritt.':'Wieder gelöscht. <b>HOME → REC</b> macht den Schritt rückgängig.'
      }else{phase='base';flash(k==='REC'?'NO UNDO':'NO REDO','OFF',yellow);info='Kein passender Schritt im Speicher. Aufnahme und Wiedergabe bleiben aus.'}
    }else if(k==='W2'||k==='W4'){choose(k==='W2'?0:1);return}
    else if(/^B[1-8]$/.test(k)){track=Number(k.slice(1))-1;choose(2,'Spur <b>T'+(track+1)+'</b> gewählt. Hier wechselt die schwarze Taste nur die Spur.');return}
    else info='Diese Funktion gehört nicht zur Probe. Mit <b>W16</b> öffnest du die Auswahl.'
  }else if(inBin()){
    if(k==='SEL'){
      if(canSel())consider(mode===2?track:-1,true);
      else{flash('EMPTY','OFF',quiet);info='Die aktuelle Spur hat keinen Clip. Andere Clips bleiben erhalten.'}
    }else{
      const i=items().findIndex((o,n)=>keyAt(n)===k);
      if(i>=0&&items()[i])consider(i,false);
      else if(i>=0){flash('EMPTY '+k,'OFF',line);info='Dieser Platz ist leer. Der letzte Schritt lässt sich weiter zurückholen.'}
      else info=mode===2?'Nur <b>B1–B8</b> löschen hier Clips. HOME verlässt die Auswahl.':'Nur <b>W9–W16</b> löschen hier einzelne Plätze. HOME verlässt die Auswahl.'
    }
  }else {
    info='Die Probe zeigt nur das Löschen. Tippe erst <b>HOME</b> und dann <b>W16</b>.';
  }
  render()
}
function consider(i,all){
  const obj=items()[i];
  const replace=mode===2&&localHistory()&&!redo;
  request={index:i,all,replace};
  if(obj?.locked){
    phase='blocked';info='Dieses Beispiel hat 26 Automationsseiten. Undo fasst nur 25. <b>HOME</b> geht zurück, der Clip bleibt erhalten.'
  }else if(all||obj?.shared||replace){
    phase='confirm';
    info=(obj?.shared?'T'+(i+1)+' / P'+obj.p+' betrifft <b>zwei Szenen</b>. ':all&&mode!==2?'Die ganze Folge löschen? ':'Clip T'+(i+1)+' / P'+obj.p+' leeren? ')+(replace?'Der vorige Clip verliert sein Undo. ':'')+'<b>HOME</b> bricht ab, <b>SEL</b> löscht.'
  }else{request=null;remove(i,all)}
}
function remove(i,all){
  // One undo record per series on the same target. Another clip gets its own last record.
  const row=items(),obj=row[i];
  if(!history||redo||history.session!==session||history.mode!==mode||mode===2){
    history={mode,session,snapshot:row.slice()};redo=false
  }
  let text;
  if(i<0){row.fill(null);text=mode===0?'CHORDS CLEARED':'PARTS CLEARED';info='Die Folge ist leer.'}
  else if(mode===0){
    row[i]=null;text=keyAt(i)+' EMPTY';
    info='<b>'+obj.name+'</b> entfernt. '+keyAt(i)+' bleibt frei.'
  }else if(mode===1){
    row.splice(i,1);row.push(null);
    text=row[i]?keyAt(i)+' > '+row[i].name:keyAt(i)+' EMPTY';
    info='<b>'+obj.de+'</b> entfernt. '+(row[i]?row[i].de+' liegt jetzt auf '+keyAt(i)+'.':'Der letzte Platz wird frei.')
  }else{
    row[i]=null;text='T'+(i+1)+' / P'+obj.p+' CLEARED';
    info='Clip <b>T'+(i+1)+' / P'+obj.p+'</b> geleert. Der Klang bleibt.'
  }
  flash(text,'CLEAR',red,i);
  if(!any()||all){phase='base';info+=' <b>HOME → REC</b> holt den Schritt zurück.'}
  else{phase='bin';info+=' <b>HOME</b> beendet die Auswahl.'}
}
function createKey(parent,k,cls,x){
  const b=document.createElement('button');b.type='button';b.dataset.k=k;b.className=cls;b.textContent=k;
  if(x!=null)b.style.left=x+'%';
  b.setAttribute('aria-label',k);
  if(k==='PLAY')b.innerHTML='PLAY<br>STOP';
  b.addEventListener('click',e=>{
    // A double-click must never accept a warning or remove two successive parts.
    if(e.detail>1&&(k==='SEL'||/^[WB]/.test(k)))return;
    act(k)
  });
  b.addEventListener('keydown',e=>{if(e.repeat)e.preventDefault()});
  $(parent).appendChild(b);hw[k]=b
}
function panelInit(){
  for(const [i,n] of ['MASTER','SELECT','PRESETS','ALGORITHM','K1','K2','K3','K4'].entries()){
    const x=i<4?10.3+(i%2)*11:61+10.4*(i-4),y=i===2||i===3?20.5:10;
    const knob=document.createElement('span');knob.className='knob';knob.dataset.label=n;
    knob.style.cssText='left:'+x+'cqw;top:'+y+'cqw;--at:'+[-26,18,-50,0,-38,30,-15,53][i]+'deg;--cap:'+(['#90d4ff','#73f0a2','#ffd12a','#ff6d28'][i-4]||'#48484e')+';--tick:'+(i<4?'#edeaf6':'#342f38');
    knob.innerHTML='<i></i>';$('knobs').append(knob)
  }
  for(const k of ['FX','SEL','ENV','LFO','EDIT','GLO','HOME','SAVE','ARP','SEQ','PLAY','REC'])createKey('controls',k,'hw');
  for(const k of ['OCT-','OCT+'])createKey('octaves',k,'hw');
  for(let i=0;i<16;i++)createKey('keybed','W'+(i+1),'key white',100*(1.2+(i+.5)*(90.9/16))/93.3);
  blackAfter.forEach((v,i)=>createKey('keybed','B'+(i+1),'key black',100*(1.2+(v+1)*(90.9/16))/93.3));
  specs.forEach((v,i)=>{
    const b=document.createElement('button');b.className='mode';b.dataset.mode=i;
    b.innerHTML='<canvas width="15" height="15"></canvas>'+v.name;b.onclick=()=>choose(i);$('modes').appendChild(b)
  });
  tones.forEach((s,i)=>{
    const b=document.createElement('button');b.title=s;b.setAttribute('aria-label',s);b.style.background=['#49464c','#405a78','#366456'][i];b.onclick=()=>{theme=i;render()};$('tones').append(b)
  });
}
function render(){
  const cues=pathKeys(),next=nextKey();
  document.body.dataset.phase=phase;
  for(const [k,b] of Object.entries(hw)){
    const map=phase==='map',num=Number(k.slice(1))-1;
    const object=items().some((x,i)=>x&&keyAt(i)===k);
    const valid=map?(['W2','W4'].includes(k)||/^B[1-8]$/.test(k)||k==='W16'&&any()||history&&k===(redo?'PLAY':'REC')):
                inBin()?(object||k==='SEL'&&canSel()):phase==='confirm'&&k==='SEL';
    b.classList.toggle('current',map&&k==='HOME');
    b.classList.toggle('avail',!!valid&&k!==next);
    b.classList.toggle('next',k===next);
    b.disabled=!(k==='HOME'||map&&(/^(REC|PLAY|W2|W4|W16|B[1-8])$/.test(k))||inBin()&&(/^[BW]/.test(k)||k==='SEL')||phase==='confirm'&&k==='SEL')
  }
  $('heading').textContent=spec().head;const original=mode===2?items()[4]&&track===2:items()[1]?.id===1;
  $('subtitle').textContent=original?spec().sub:[
    'Freie Plätze bleiben offen. Die übrigen Akkorde behalten ihre Position.',
    'Wenn du einen Teil entfernst, rückt der Rest des Songs nach links.',
    'B1 bis B8 wählen die Clips. T'+(track+1)+' bleibt aktiv, die Klänge bleiben erhalten.'
  ][mode];
  Array.from($('modes').children).forEach((b,i)=>{
    b.setAttribute('aria-pressed',mode===i);
    const c=b.firstChild.getContext('2d');c.clearRect(0,0,15,15);stamp(c,ART.icons[specs[i].sign],15,0,0,1,mode===i?'#ddcaff':'#736984')
  });
  Array.from($('tones').children).forEach((b,i)=>b.setAttribute('aria-pressed',theme===i));
  $('path').innerHTML=cues.keys.map((k,i)=>'<span class="cap '+(i===cues.idx?'now':i<cues.idx?'done':'')+'">'+k+'</span>').join(' → ');
  $('guide').innerHTML=guidance();
  draw()
}
function openDialog(isScreen){
  $('catalog').hidden=true;$('modal').classList.remove('catalog');
  $('big').hidden=!isScreen;$('details').hidden=isScreen;
  $('details').innerHTML='<h2>So probierst du es aus</h2><p>Wähle oben den Bereich. Tippe <b>HOME</b>, dann <b>W16</b>. Die rechte Hälfte der unteren Reihe steht für acht Akkorde oder Parts. Oben stehen B1–B8 für die Clips.</p><p><b>Eine Taste löscht sofort.</b> Bei einem geteilten Clip oder einer ganzen Folge erscheint im Entwurf eine Rückfrage. Auf der Clip-Seite meint SEL nur den gewählten Clip.</p><p><b>Rückgängig</b> · Verlasse die Auswahl mit HOME. Tippe dann HOME und REC. HOME und PLAY wiederholen die Änderung. Pro Runde werden Änderungen derselben Folge gemeinsam zurückgeholt. Bei mehreren Clips gilt das nur für den letzten Clip.</p><p><b>Ausprobieren</b> · B3 teilt sein Pattern mit einer zweiten Szene. B7 zeigt einen vollen Undo-Speicher. Tippe aufs Display, um es zu vergrößern.</p><p>Nur die für diese Probe benötigten Tasten sind aktiv. Alle Beispiele sind lokal und flüchtig. Achtung, auf 0.15.1 löscht HOME → W16 direkt im jeweiligen Bereich.</p>';
  $('modal').showModal();draw()
}
$('zoom').onclick=$('zoom2').onclick=()=>openDialog(true);
$('help').onclick=()=>openDialog(false);
$('close').onclick=()=>$('modal').close();
$('restart').onclick=reset;
$('modal').addEventListener('click',e=>{if(e.target===$('modal'))$('modal').close()});
document.addEventListener('keydown',e=>{
  if(e.repeat||e.ctrlKey||e.altKey||e.metaKey||$('modal').open)return;
  const k={h:'HOME',r:'REC',p:'PLAY',s:'SEL',Escape:'HOME'}[e.key];
  if(k&&!hw[k].disabled){e.preventDefault();act(k)}
});
$('allHints').onclick=()=>{
  $('details').hidden=$('big').hidden=true;
  $('catalog').hidden=false;$('modal').classList.add('catalog');
  $('modal').showModal();$('modal').scrollTop=0;draw()
};
panelInit();initCards();render();
setInterval(()=>{beat=(beat+1)%4;draw()},period);
