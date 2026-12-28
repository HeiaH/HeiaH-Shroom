// SPDX-License-Identifier: MPL-2.0
// MYCEL · Runde 3 · FM-1 · 240 × 240 · RGB565
// 5×7 pixel font from Faden c2f32346, original drawing primitives and signs.
const bits={"0":"0e11111111110e","1":"02060202020207","2":"0e11010204081f","3":"1e01010601011e","4":"02060a121f0202","5":"1f10101e01011e","6":"0e10101e11110e","7":"1f010202040808","8":"0e11110e11110e","9":"0e11110f01010e","A":"0e11111f111111","B":"1e11111e11111e","C":"0f10101010100f","D":"1e11111111111e","E":"1f10101e10101f","F":"1f10101e101010","G":"0f10101311110f","H":"1111111f111111","I":"07020202020207","J":"0701010111110e","K":"11121418141211","L":"1010101010101f","M":"111b1515111111","N":"11191915131311","O":"0e11111111110e","P":"1e11111e101010","Q":"0e11111115120d","R":"1e11111e141211","S":"0f10100e01011e","T":"1f040404040404","U":"1111111111110e","V":"11111111110a04","W":"1111111515150a","X":"11110a040a1111","Y":"11110a04040404","Z":"1f01020408101f","+":"0004041f040400","-":"0000000f000000","/":"01010204081010",".":"00000000000303",":":"00030300030300"," ":"00000000000000",">":"00040201020400","|":"01010101010101"};

Object.assign(bits,{'?':'0e110102040004','!':'04040404040004','%':'19190204081313','<':'01020408040201'});
const role=['kit','bass','chords','pad','melody','keys','pluck','spark'];
const drum=['kick','snare','hat','open','clap','tom','rim','conga','shake','string','bell'];
const beatNames=['House','Disco','Rock','Funk','Hip-Hop','Trap','Dembow','Break'];
// Source masks, sound indices and layer thresholds from bg_styles, MYCEL 0.11.0.
// Separate from the drum editor's example data. No audio is generated.
const beatLayers=[[[4369,0,0],[4112,4,0],[17476,3,1],[39321,2,2]],[[4369,0,0],[4112,1,0],[17476,3,1],[13107,2,2]],[[1281,0,0],[4112,1,0],[21845,2,1],[64,0,2],[16384,3,2]],[[1025,0,0],[4112,1,0],[21845,2,1],[8,0,2],[640,1,2]],[[1025,0,0],[4112,1,0],[21845,2,1],[128,0,2]],[[1025,0,0],[256,4,0],[21845,2,1],[41120,2,2]],[[4369,0,0],[18504,1,0],[21845,2,1],[16448,4,2]],[[3077,0,0],[4112,1,0],[21845,2,1],[33408,1,2]]];
const beats=beatLayers.map(a=>a.map(v=>v[0]));
const axis=[21,43,65,109,130,174,196,218], blacks=[1,2,3,5,6,8,9,10,12,13,15];
const caps=['93d9ff','77f1b4','ffda57','ff823e'];
const palettes=[
  ['101820','1d2934','283748','8b9eaf','c0ccda','fff5da','cbb2ff','8cf4b5','ff9089'],
  ['0d211d','192e29','233f35','99ab9d','cdd8c5','fff5da','d2bcff','84f4b6','ff998d'],
  ['faf3e8','eae2d7','ddd9cf','606561','454b4c','14252c','583882','006342','a22237']
];
function rgb565(hex){
 return parseInt(hex,16).toString(16).padStart(6,'0').match(/../g).map((h,i)=>{
  const n=i===1?6:5,t=parseInt(h,16)>>(8-n);return t<<(8-n)|t>>(2*n-8)
 }).reduce((n,v)=>n*256+v,0)
}
function lum(c){return [16,8,0].reduce((s,b,i)=>{const f=((c>>b)&255)/255;return s+[.2126,.7152,.0722][i]*(f>.04045?((f+.055)/1.055)**2.4:f/12.92)},0)}
function ratio(a,b){let x=lum(a),y=lum(b);return (Math.max(x,y)+.05)/(Math.min(x,y)+.05)}
const K=caps.map(rgb565), black=rgb565('101820'),ivory=rgb565('fff5da');
let bg,card,bed,edge,soft,ink,lilac,green,red,buf,labels;
function startDrawing(theme=0){
 [bg,card,bed,edge,soft,ink,lilac,green,red]=palettes[theme].map(rgb565);
 buf=new Uint32Array(57600).fill(bg); labels=[]
}
function pixel(x,y,c){
 x=Math.round(x);y=Math.round(y);
 if(x<0||y<0||x>=240||y>=240||typeof c!=='number')throw Error('Out of bounds '+x+' / '+y+' / '+c);
 buf[240*y+x]=c
}
function box(x,y,w,h,c,r=0){
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){
  const a=Math.min(i,w-1-i),b=Math.min(j,h-1-j);
  if(r&&a<r&&b<r&&(r-a-.5)**2+(r-b-.5)**2>r*r)continue;
  pixel(x+i,y+j,c)
 }
}
function outline(x,y,w,h,c,fill,r=3){box(x,y,w,h,c,r);box(x+1,y+1,w-2,h-2,fill,Math.max(0,r-1))}
function dot(x,y,r,c){for(let i=-r;i<=r;i++)for(let j=-r;j<=r;j++)if(i*i+j*j<=r*(r+.45))pixel(x+i,y+j,c)}
function ring(x,y,r,c,base,w=2){dot(x,y,r,c);dot(x,y,r-w,base)}
function line(c,x1,y1,x2,y2,w=1){
 let n=Math.max(1,Math.ceil(Math.abs(x2-x1)),Math.ceil(Math.abs(y2-y1)));
 for(let j=0;j<=n;j++)box(x1+(x2-x1)*j/n,y1+(y2-y1)*j/n,w,w,c)
}
function text(t,x,y,c=ink,s=1,align='c'){
 t=String(t).toUpperCase();const width=(6*t.length-1)*s;
 x=Math.round(x-(align==='c'?width/2:align==='r'?width:0));
 labels.push([t,x,y,width,7*s]);
 for(let a of t){
  if(!bits[a])throw Error('Missing glyph '+a);
  for(let j=0;j<7;j++){let r=parseInt(bits[a].slice(2*j,2*j+2),16)
   for(let i=0;i<5;i++)if((r>>(4-i))&1)box(x+i*s,y+j*s,s,s,c)
  }x+=s*6
 }
}
function pointer(x,y,c,up=false){for(let j=0;j<4;j++)box(x-3+j,y+(up?-j:j),7-2*j,1,c)}
function tag(x,y,str,c=ink,base=bg,w=str.length*6+11){
 outline(x-Math.floor(w/2),y-7,w,15,c,base,4);text(str,x,y-3,c)
}
// Song glyphs are the project's original 13×13 matrices in app/baukasten_song_view.c (bf6464ee).
const partNames=['intro','loop','build','drop','break','interlude','climax','outro'];
const partPixels=[[0,7,7,7,119,119,119,1911,1911,1911,8191,8191,0],[64,112,2040,3956,3142,6147,6147,6147,3078,3870,2044,496,0],[3,7,15,31,63,127,255,511,1023,2047,4095,8191,0],[496,496,496,496,496,4094,2044,1016,496,224,64,8191,8191],[0,1980,1980,1980,1980,1980,1980,1980,1980,1980,1980,1980,0],[0,120,126,110,102,100,96,96,2016,4064,4064,1984,0],[64,64,224,224,8191,4094,2044,1016,1016,2044,1980,3598,2050],[6144,7783,6555,6555,7783,7783,6555,6555,7783,6144,6144,6144,6144]];
function icon(k,X,Y,c=ink,b=bg,z=1){
 const px=v=>X+(v-7)*z,py=v=>Y+(v-7)*z;
 const l=(...p)=>{for(let i=2;i<p.length;i+=2)line(c,px(p[i-2]),py(p[i-1]),px(p[i]),py(p[i+1]),z)};
 const r=(x,y,w,h,t=c)=>box(px(x),py(y),w*z,h*z,t);
 const o=(x,y,a,t=c)=>dot(px(x),py(y),a*z,t);
 const q=(x,y,a)=>ring(px(x),py(y),a*z,c,b,Math.max(1,z+1));
 const pane=(x,y,w,h)=>{r(x,y,w,h);r(x+1,y+1,w-2,h-2,b)};
 switch(k){
 case 'kit': l(1,1,6,5,13,1);o(1,1,1);o(13,1,1);r(0,5,15,2);r(1,8,13,5);for(let i of [3,7,11])r(i,8,1,4,b);r(2,13,11,1);break;
 case 'bass': for(let i=0;i<14;i++){let h=[2,4,6,6,5,3,1,-1,-3,-5,-6,-6,-4,-2][i];r(i,7-Math.max(h,0),1,Math.abs(h)+1)}break;
 case 'chords':for(let y of [2,7,12]){o(5,y,2);r(5,y-2,4,4)}r(9,0,2,13);break;
 case 'pad':o(3,8,3);o(6,5,4);o(11,7,3);r(3,8,9,4);o(4,8,2,b);o(6,5,2,b);o(10,7,2,b);r(4,7,7,3,b);r(2,13,11,1);break;
 case 'melody':r(4,3,2,10);r(12,1,2,10);r(4,3,5,3);r(7,2,5,3);r(10,1,4,3);o(2,12,2);o(10,10,2);break;
 case 'idea':r(0,9,3,3);r(4,4,3,3);r(8,7,3,3);r(12,1,3,3);l(1,13,6,8,9,11,14,6);break;
 case 'keys':r(0,1,15,13);for(let i of [4,10]){r(i-1,1,3,7,b);r(i,8,1,6,b)}break;
 case 'pluck':l(1,1,5,13,13,1,9,4,5,4,1,1);r(4,4,1,7);r(7,4,1,6);r(10,4,1,2);break;
 case 'spark':for(let i=0;i<5;i++)r(i,8-i,11-2*i,1+2*i);r(12,0,1,7);r(9,3,6,1);break;
 case 'kick':q(7,7,6);o(7,7,2);l(2,11,0,14);l(12,11,14,14);break;
 case 'snare':l(2,1,11,6);r(0,5,15,2);r(0,11,15,2);for(let x of [2,6,10])l(x,7,x+2,10);break;
 case 'hat':case 'open':r(6,1,2,11);r(1,k==='hat'?5:2,12,2);r(0,8,14,2);l(3,14,7,11,11,14);break;
 case 'clap':for(let i=0;i<4;i++)r(4+3*i,2+Math.abs(1-i),2,8);r(4,8,10,4);r(6,12,6,2);l(0,6,5,11,6,10,1,5);break;
 case 'tom':r(1,3,13,2);pane(2,6,11,7);break;
 case 'rim':l(0,10,13,3);r(2,11,12,2);o(12,4,2);break;
 case 'conga':r(2,0,11,2);l(3,3,5,13,9,13,11,3,3,3);r(6,4,2,8);break;
 case 'shake':o(10,4,4);l(2,13,8,7,6,7,1,12);r(8,4,2,1,b);break;
 case 'string':l(2,0,2,14);l(12,0,12,14);l(0,6,14,2);l(0,11,14,7);break;
 case 'bell':l(1,11,4,4,6,2,8,2,10,4,13,11,1,11);r(1,11,13,1);o(7,13,1);break;
 case 'groove':for(let [x,y] of [[7,1],[12,4],[12,10],[7,13],[2,10],[2,4]])o(x,y,1);o(2,4,2);o(12,10,2);break;
 case 'harmony':q(7,3,3);q(3,11,3);q(11,11,3);break;
 case 'song':r(0,7,4,6);r(5,1,4,12);r(10,4,4,9);l(0,14,14,14);break;
 case 'live':l(0,7,3,7,6,1,8,13,11,7,14,7);r(6,2,1,7);break;
 case 'copy':pane(1,1,9,10);r(4,4,11,11,b);pane(5,5,9,10);break;
 case 'paste':pane(2,2,11,13);r(5,0,5,4);r(5,7,5,1);r(5,10,4,1);break;
 case 'double':pane(0,2,6,11);pane(8,2,6,11);for(let i of [2,10]){r(i,5,2,2);r(i,9,2,2)}break;
 case 'undo': case 'redo':{let m=p=>k==='undo'?p:14-p;l(m(5),1,m(1),5,m(5),9);l(m(2),5,m(10),5,m(13),8,m(13),10,m(10),13,m(7),13);break}
 case 'clear':r(1,2,13,2);r(5,0,5,2);pane(3,5,9,9);r(6,7,1,5);r(8,7,1,5);break;
 case 'remove':q(7,7,6);r(4,6,7,2);break;
 case 'bank':for(let i of [1,6,11]){r(0,i,3,3);r(5,i+1,10,1)} break;
 case 'reset':l(1,1,1,6,6,6);l(1,6,4,2,9,1,13,5,13,10,9,13,4,12);o(7,8,1);break;
 case 'unmute':icon('vol',X,Y,c,b,z);r(10,2,5,1);r(12,0,1,5);break;
 case 'follow':r(1,1,12,3);l(2,6,2,9,12,9);l(9,6,12,9,9,12);r(4,13,8,2);break;
 case 'wide':l(3,4,0,7,3,10);l(11,4,14,7,11,10);r(1,7,13,1);r(6,1,3,3);r(6,11,3,3);break;
 case 'mute':case 'vol':r(0,5,4,5);for(let i=0;i<5;i++)r(3+i,5-i,1,5+i*2);
 if(k==='mute'){for(let i=0;i<13;i++)r(i,12-i,1,3,b);l(1,14,14,1);l(0,14,13,1)}
 else {l(9,5,11,7,9,9);l(11,3,14,7,11,11)}break;
 case 'yes':l(1,7,5,11,13,2);l(1,8,5,12,13,3);break;
 case 'no':l(2,2,12,12);l(12,2,2,12);l(3,2,13,12);l(11,2,1,12);break;
 case 'loan':for(let i of [0,7]){l(i+1,2,i+6,7,i+1,12);l(i+1,1,i+6,6,i+1,11)}break;
 case 'save':case 'load':r(1,12,13,2);r(1,9,2,4);r(12,9,2,4);r(6,1,3,9);if(k==='save')l(3,5,7,9,11,5);else l(3,5,7,1,11,5);break;
 case 'off':q(7,7,6);l(1,13,13,1);break;
 case 'arp':r(0,11,4,3);r(5,6,4,3);r(10,1,4,3);break;
 case 'echo':for(let i=0;i<4;i++)r(i*4,1+i,2,13-i*2);break;
 case 'room':l(1,13,1,5,7,1,13,5,13,13,1,13);l(4,13,4,7,7,5,10,7,10,13);break;
 case 'note':o(5,11,3);r(7,1,2,10);r(7,1,6,3);break;
 case 'tap':r(5,3,2,10);r(6,8,6,6);l(1,9,6,14);r(1,3,2,1);r(9,3,2,1);r(5,0,2,1);break;
 case 'hold':r(0,13,15,2);r(5,1,2,11);r(6,6,6,6);l(1,7,6,12);break;
 case 'play':for(let i=0;i<10;i++)r(2+i,1+Math.floor(i*.65),1,13-2*Math.floor(i*.65));break;
 case 'intro':case 'loop':case 'build':case 'drop':case 'break':case 'interlude':case 'climax':case 'outro':
  for(let j=0;j<13;j++)for(let i=0;i<13;i++)if(partPixels[partNames.indexOf(k)][j]>>i&1)r(i+1,j+1,1,1);break;
 case 'lock':pane(4,1,7,9);r(2,6,11,8);r(6,8,2,3,b);break;
 default:throw Error('Unknown sign '+k)
 }
}


const titles=['Start','Spuren','Spurkarte','Werkzeuge im Raster','Drums spielen','Drums setzen','Noten spielen','Noten setzen','Pegel','Stummschalten','Filter','Release','Klangliste','Harmony spielen','Akkorde einsetzen','Akkorde prüfen','Eigener Groove','Rhythmus prüfen','Effekte','Echo prüfen','Arpeggiator','Arpeggio prüfen','Werkzeuge im Raster','Harmony-Werkzeuge','Projektplätze','Anderer Platz','Änderung prüfen','Aufnahmebereit'];
const keys=['SEL','HOME','HOME','HOME halten','SEQ','SEQ','SEQ','SEQ','GLO','GLO','EDIT','K2','PRESETS','HOME + W2','HOME + W2','K2','HOME + W1','K1','FX','K1','ARP','K1','SEL','SEL','SAVE','W2','SEL','REC'];
const info=[
'Blau, Mint, Gelb und Orange entsprechen den vier Reglern. Drehen wählt Beat, Bass, Melodie oder Akkorde. SEL führt zur Übersicht.',
'Die gelochten Streifen stehen über B1 bis B8. Die drei Gruppen behalten ihren Platz beim Wechsel in den Mixer.',
'B1 bis B8 wählen die Spur. W1 bis W5 öffnen die fünf Bausteine. Die Rückstellpfeile unten gehören zu K1 bis K4.',
'HOME im Raster halten. Kopieren, Einfügen und Verdoppeln stehen unter den Spuren. Einfügen bleibt bei leerer Zwischenablage gesperrt.',
'Die Kick ist ausgewählt. Die kleinen Tasten spielen die Klänge. Die senkrechte Linie zeigt die Position im Takt.',
'Die großen Tasten oben wählen den Klang. Die weißen Tasten unten setzen Schritte. Der zweite Druck auf SEQ verändert keinen Schlag.',
'Die Tastatur spielt Töne auf T3. Das Raster zeigt bereits zwei Noten.',
'Die beiden Noten bleiben stehen. Die weißen Tasten schalten jetzt Schritte. OCT bewegt den Takt.',
'Jeder Fader steht über seiner schwarzen Taste. Der kleine Pfeil zeigt die Spur, deren Pegel K4 verändert.',
'GLO tauscht Fader gegen Lautsprecher. Erst B1 schaltet T1 stumm. Das Dreieck für die Auswahl bleibt auch auf stummen Spuren sichtbar.',
'K1 verändert die Filteröffnung. Die Flanke im Bild und die blaue Anzeige folgen dem Wert.',
'K2 bewegt die rechte Flanke und zeigt den Zahlenwert. Der Klang und die Spur bleiben dieselben.',
'PRESETS blättert durch die Klänge. Die zweite Liste ist über SEL und das Listenzeichen erreichbar.',
'Die Folge läuft über der spielbaren Tastatur. OCT verschiebt die Umkehrung. Erneut HOME mit der zweiten weißen Taste wechselt die Belegung.',
'W1 bis W8 wählen eine Stufe. Stufe halten und W9 bis W16 antippen, um sie einem Platz zuzuordnen.',
'Der Umriss zeigt den Versuch. HOME verwirft, SEL übernimmt. Ein anderer Seitenknopf darf die Folge nicht löschen.',
'Die Hand steht für den eigenen Beat. Die Zeilen zeigen die Stimmen des Beats.',
'K1 wählt einen Rhythmus. Die Löcher zeigen die Originalebenen bis MORE 2. Das Instrument links unterscheidet zum Beispiel Clap und Snare.',
'K1 wählt den Effekt. Im Zustand OFF bleiben die übrigen Reglerfelder leer.',
'Die abnehmenden Impulse zeigen Echo. K2 ist der Mischanteil, K3 die Zeit, K4 die Rückkopplung.',
'K1 wählt die Form. Solange der Arpeggiator ausgeschaltet ist, spielen die Tasten wie gewohnt.',
'Die Stufen zeigen die Richtung. Octaves gibt den Tonumfang an, Gate die Länge jedes Tons.',
'Mit SELECT auswählen, mit SEL bestätigen. HOME schließt die Leiste. Die kürzeren Griffe stehen direkt unter den Zeichen.',
'Bass folgt, Lage eng oder weit, Harmonie entfernen und die letzte Aktion zurücknehmen. Der Papierkorb bleibt dem Leeren vorbehalten.',
'Entwurf E2. SAVE zeigt den eigenen Platz. Erst SEL würde speichern. In dieser Studie wird nie auf ein Projekt geschrieben.',
'Ein anderer Platz bietet Öffnen und Sichern an. Die Richtung des Pfeils zeigt den Datenweg. Belegte Ziele brauchen eine zusätzliche Rückfrage.',
'Oben steht der bisherige Takt, unten der Vorschlag. HOME lehnt ab, SEL bestätigt. Beide Muster bleiben bis zur Entscheidung sichtbar.',
'Die Aufnahme wartet auf die erste Note. Erst beim Spielen beginnt die Aufzeichnung. Das offene Symbol unterscheidet Warten und Aufnehmen.'
];
const barNames={
 home:['TEMPO','LENGTH','SWING','LEVEL'],grid:['PATTERN','LENGTH','SWING','SPEED'],
 mixer:['PAN','ECHO','SPACE','LEVEL'],edit:['FILTER','RELEASE','SPACE','SHAPE'],
 harm:['KEY','PHRASE','NOTES','SCALE'],groove:['RHYTHM','MORE','SWING','FILL'],
 echo:['EFFECT','MIX','TIME','FEEDBACK'],room:['EFFECT','MIX','SIZE','DECAY'],
 arp:['SHAPE','SPEED','OCTAVES','GATE'],step:['FORCE','LENGTH','CHANCE','PITCH'],
 song:['SONG','VERSION','BARS','LEAD IN']
};
const toolsByPage={
 HOME:['groove','harmony','idea','song','live','undo'],SEQ:['copy','paste','double','clear','undo'],
 EDIT:['bank','reset','undo'],GLO:['unmute','undo'],HARMONY:['follow','wide','remove','undo'],
 GROOVE:['undo'],FX:['undo'],ARP:['undo'],ENV:['undo'],LFO:['undo'],MELODY:['undo'],SONG:['undo']
};
const signWords={
 groove:'GROOVE',harmony:'HARMONY',idea:'MELODY',song:'SONG',live:'LIVE',undo:'UNDO',redo:'REDO',
 copy:'COPY',paste:'PASTE',double:'DOUBLE',clear:'CLEAR BAR',bank:'SOUND BANK',reset:'RESET SOUND',
 unmute:'UNMUTE ALL',follow:'BASS FOLLOWS',wide:'VOICING',remove:'REMOVE',pad:'PAD'
};
const shortNames={groove:'W1',harmony:'W2',idea:'W3',song:'W4',live:'W5',undo:'REC',redo:'PLAY',copy:'B9',paste:'B10',double:'B11'};
const INDEX=['','MYCEL','HOME','TRACKS','TOOLS','SEQ','STEPS','SEQ','STEPS','GLO','MUTE','EDIT','EDIT','EDIT','HARMONY','CHORDS','HARMONY','GROOVE','GROOVE','FX','FX','ARP','ARP','SEQ','HARMONY','SLOTS','SAVE','SEQ','REC','SONG','PARTS','SAVED'];
function mushroom(x,y,s=1){
 // Cap with gills, three pores and fluted stem. y marks the centre.
 const d=(u,v,r,c)=>dot(x+u*s,y+v*s,r*s,c);
 const a=(u,v,w,h,c)=>box(x+u*s,y+v*s,w*s,h*s,c);
 for(let j=-12;j<=0;j++){
  let h=Math.round(14*Math.sqrt(1-(j/12)**2));a(-h,j,2*h+1,1,lilac)
 }
 a(-14,0,29,2,lilac);a(-12,2,25,1,ink);a(-9,3,19,1,ink);
 for(let i=-8;i<=8;i+=4)a(i,2,1,2,bg);
 a(-3,3,7,9,ink);a(-4,10,9,3,ink);a(-2,6,1,2,bg);a(2,6,1,2,bg);a(0,8,1,1,bg);
 for(let [u,v,r] of [[-7,-4,2],[2,-8,2],[8,-3,1]])d(u,v,r,bg);
}
function header(n,t,opt){
 const loan=[3,4,6,8,10,15,25,30].includes(n);
 const label=opt.page||INDEX[n];
 if(n===1){text('MYCEL',8,7,ink,2,'l');icon('spark',80,13,lilac)}
 else {
  box(5,4,40,20,lilac,5);icon(role[t],15,13,bg,lilac);text('T'+(t+1),34,11,bg);
  if(loan)icon('loan',57,13,lilac);
  text(label,loan?70:53,11,loan?lilac:ink,1,'l')
 }
 if(opt.pending){outline(110,4,42,19,lilac,bg);text('TRY',131,10,lilac)}
 else if(loan&&n!==25){text('KEYS',137,11,soft)}
 else if(n===28)text(opt.active?'REC':'ARM',136,10,red);
 else{for(let i=0;i<4;i++)box(115+9*i,10,6,6,i===0?ink:edge,2)}
 icon('note',164,13,soft);text('120',184,10,ink);
 if(opt.stop)box(200,8,10,10,ink,1);else icon('play',205,13,green)
 if(n===28&&opt.active)dot(226,13,6,red);else ring(226,13,6,n===28?red:edge,bg);
 box(5,27,230,1,edge)
}
function dialMark(t,x,y,v,c){
 const r=(u,d,w,h)=>box(x+u,y+d,w,h,c);
 const l=(u,d,a,b)=>line(c,x+u,y+d,x+a,y+b);
 const mark={EFFECT:v==='ROOM'?'room':'echo',SHAPE:v==='SAW'?'bass':'arp',SPACE:'room',ECHO:'echo',KEY:'keys',NOTES:'chords',SONG:'song',VERSION:'bank',SCALE:'melody',PHRASE:'harmony',MORE:'double','LEAD IN':'live'};
 if(v==='OFF'){icon('off',x,y,c,black);return}
 if(mark[t]){icon(mark[t],x,y,c,black);return}
 const m=typeof v==='number'?Math.round(v*.12):6;
 switch(t){
 case 'TEMPO':l(-6,6,-2,-6);l(-2,-6,2,-6);l(2,-6,6,6);r(-6,6,13,1);l(0,4,5,-4);r(2,-3,4,3);break;
 case 'PATTERN':case 'RHYTHM':case 'FILL':
   for(let i=0;i<9;i++){let a=i%3*5-6,j=Math.floor(i/3)*5-6;
    if(((Number(v)||[1,2,3][['PATTERN','RHYTHM','FILL'].indexOf(t)])*13+i*3)%7<3)r(a,j,3,3);else r(a+1,j+1,1,1)}break;
 case 'LENGTH':case 'BARS': r(-6,-4,1,9);r(6,-4,1,9);r(-6,0,13,1);for(let i=0;i<Math.min(+v,4);i++)r(-5+3*i,4,2,3);break
 case 'SWING':r(-6,-4,3,3);r(4,-4,3,3);r(-6,2,3,3);r(-2+Math.round(m/2),2,3,3);break;
 case 'SPEED':r(-6,4,3,3);r(-1,0,3,7);r(4,-5,3,12);break;
 case 'PAN':l(-3,-3,-6,0);l(-6,0,-3,3);l(3,-3,6,0);l(6,0,3,3);dot(x-6+m,y,2,c);break;
 case 'LEVEL':case 'FORCE':for(let i=0;i<4;i++)r(-6+i*3,4-i*3,2,2+i*3);break;
 case 'FILTER':l(-6,-5,m-6,-5);l(m-6,-5,6,6);r(-6,6,13,1);break;
 case 'RELEASE':case 'DECAY':l(-6,5,-6,-6);l(-6,-6,Math.max(-2,m-6),5);r(-6,5,13,1);break;
 case 'GATE':r(-6,5,13,1);r(-6,-4,1,10);r(-6,-4,m+1,1);r(m-6,-4,1,10);break;
 case 'TIME':case 'OCTAVES':r(-6,-4,2,9);r(5,-4,2,9);r(-2,0,5,1);break;
 case 'MIX':ring(x-2,y,4,c,black,1);ring(x+2,y,4,c,black,1);break;
 case 'PITCH':r(-6,0,13,1);r(0,-6,1,13);l(-2,-4,0,-6);l(0,-6,2,-4);break;
 case 'FEEDBACK':for(let j=0;j<4;j++){let h=12-Math.round((13-m)*j/4);r(-6+j*4,6-h,2,h)}break;
 default:for(let i=0;i<12;i++){const a=Math.PI*(i/12*1.6+.7);dot(x+Math.cos(a)*6,y+Math.sin(a)*6,i===m?2:1,c)}
 }
}
function footer(kind,values=[]){
 const labels=barNames[kind];
 for(let i=0;i<4;i++){
  let x=30+i*60, disabled=values[i]==='-', c=disabled?edge:K[i];
  box(x-27,185,54,50,black,5);
  if(disabled){ring(x,206,7,rgb565('a3b1bd'),black);text('-',x,220,ivory);continue}
  if(kind==='reset'){icon('reset',x,201,c,black);text('K'+(i+1),x,219,ivory);continue}
  let t=labels[i],v=values[i]??0;
  dialMark(t,x-17,200,v,c);
  let amount=typeof v==='number'?v/100:[.68,.45,.32,.76][i];
  if(typeof v==='number'&&['LEVEL','FILTER','RELEASE','MIX','GATE','SPACE','FEEDBACK','ECHO','SWING','PAN','TIME','MORE','DECAY','FORCE','CHANCE'].includes(t)){
   text(v,x+8,191,c,2);
   for(let j=0;j<11;j++)box(x-21+4*j,209,3,4,j<Math.round(11*amount)?c:rgb565('75869c'))
  }else{
   let s=String(v);text(s,x+8,s.length<4?195:199,c,s.length<4?2:1);
   box(x-12,187,24,2,c)
  }
  text(t,x,220,ivory);
 }
}
function answer(){
 outline(6,151,110,27,edge,card,6);outline(124,151,110,27,lilac,card,6)
 icon('no',32,164,ink);text('HOME',70,161,ink);icon('yes',151,164,green);text('SEL',191,161,ink)
}
function keyboard(oct='OCT',lit=[]){
 box(6,146,228,33,card,5);text('<',15,153,soft);text('>',41,153,soft);text(oct,28,165,ink);
 for(let i=0;i<16;i++){
  let x=54+i*11;box(x,151,10,23,ivory,1)
  if(lit.includes(i))dot(x+4,168,3,black)
 }
 for(let i of blacks)box(50+i*11,151,7,13,black,1)
}
function posts(t){
 for(let i=0;i<8;i++){
  let x=axis[i],sel=i===t;box(x-10,34,20,21,sel?lilac:bed,4);icon(role[i],x,44,sel?bg:ink,sel?lilac:bed);
  if(sel)pointer(x,56,lilac)
 }
}
function overview(t){
 posts(t);
 for(let i=0;i<8;i++){
  const x=axis[i],sel=i===t;
  box(x-10,61,20,79,sel?bed:card,3)
  for(let j=0;j<16;j++){
   let h=62+4*j,hit=([0x5555,0x4541,0x0101,0,0x1014,0x1230,0,0][i]>>j)&1;
   if(j===5)box(x-9,h,18,3,green);
   if(hit)box(x-6,h,12,3,j===5?bg:sel?lilac:ink,1)
   else box(x-1,h,3,2,j===5?bg:edge);
  }
  text('B'+(i+1),x,129,sel?lilac:ink)
 }
 keyboard();footer('home',['120','16',12,86])
}
function mapPage(t,grid,clip=false){
 posts(t);
 for(let i=0;i<8;i++){
  let x=axis[i];box(x-9,61,18,18,card,3);text('B'+(i+1),x,67,ink);
  if(i===t)box(x-7,76,14,2,lilac)
 }
 for(let i=0;i<5;i++){
  let x=26+47*i;outline(x-20,86,40,grid?39:56,edge,card,4);icon(toolsByPage.HOME[i],x,grid?98:104,lilac,card);
  text('W'+(i+1),x,grid?112:125,ink)
 }
 if(grid)for(let i=0;i<3;i++){
  let x=43+77*i;box(x-35,131,70,45,bed,4);
  icon(['copy','paste','double'][i],x-18,145,ink,bed);text('B'+(9+i),x+11,142);
  text(['COPY',clip?'PASTE':'EMPTY','DOUBLE'][i],x,162,soft);
  if(i===1&&!clip)icon('lock',x+25,164,soft,bed)
 }
 else{icon('undo',21,163,soft);text('HOME+REC',63,160);icon('redo',142,163,soft);text('HOME+PLAY',192,160)}
 footer('reset')
}
function mixer(t,mute,o){
 posts(t)
 for(let i=0;i<8;i++){
  let x=axis[i],sel=t===i,on=!(o.muted>>i&1),v=o.levels?.[i]??[83,68,51,42,76,45,65,35][i];
  if(sel&&o.knob!==undefined)v=o.knob
  const bg2=sel?lilac:card,fg=sel?bg:ink;
  if(sel)box(x-10,60,20,82,bg2,5);else outline(x-10,60,20,82,edge,bg2,5)
  if(mute){
   icon(on?'vol':'mute',x,83,fg,bg2);if(!on)box(x-7,97,15,1,fg);
   for(let j=0;j<3;j++)if(on||j===2)box(x-5,104+j*4,11,2,fg);
  }else{
   let y=119-Math.round(v*.58);box(x-1,68,3,53,sel?bg:edge)
   for(let j=0;j<5;j++)box(x-7,70+j*12,3,1,sel?bg:edge)
   box(x-7,y-3,15,7,fg,2);box(x-4,y,9,1,bg2);if(!on){box(x-8,101,16,16,bg2,2);icon('mute',x,108,fg,bg2)}
  }
  text('B'+(i+1),x,128,fg)
 }
 if(mute){
  box(7,149,226,29,card,4);icon('tap',21,163,ink);text('B1-B8',53,161,soft);
  let s=o.last??t;icon(role[s],122,163,lilac,card);text('T'+(s+1),146,161,lilac);
  icon(o.muted>>s&1?'mute':'vol',178,163,ink);text(o.muted>>s&1?'MUTE':'ON',211,161,ink)
 }else keyboard();
 footer('mixer',[50,18,34,o.knob??o.levels?.[t]??[83,68,51,42,76,45,65,35][t]])
}


function miniDrum(id,x,y,c){
 // Nine-pixel lane marks avoid collisions between adjacent rows.
 const a=[[28,98,130,146,186,146,130,98,28],[64,32,16,511,146,146,511,0,0],[16,16,254,0,511,16,16,40,68],[254,16,16,16,511,16,16,40,68],[16,84,85,85,469,253,124,124,56],[0,511,0,254,130,130,130,254,0]][id];
 if(!a){text(id+1,x,y-3,c);return}
 for(let j=0;j<9;j++)for(let i=0;i<9;i++)if(a[j]>>i&1)pixel(x+4-i,y-4+j,c)
}
function keyGrid(o,isDrum,steps){
 const row=o.row??0,pos=o.pos??5, hits=o.hits??[0x1111,0x1010,0x4444,0,0,0],tune=o.tune??0x108;
 let Y=67,lead=11;
 if(!steps){icon(isDrum?drum[row]:'note',16,39,lilac);text(isDrum?['KICK','SNARE','HAT','OPEN','CLAP','TOM','RIM','CONGA','SHAKER','STRING','BELL'][row]:'NOTES',32,36,ink,1,'l');text('1 / 4',210,36,soft)}
 else if(isDrum){
  for(let i=0;i<11;i++){
   let x=15+i*21,sel=row===i,any=!!hits[i],f=sel?lilac:card;
   box(x-9,32,19,25,f,3);icon(drum[i],x,42,sel?bg:ink,f)
   if(any)box(x-5,52,11,2,sel?bg:ink);
   if(sel)pointer(x,58,lilac)
  }
 }else{
  icon('note',20,44,lilac);text('NOTES',47,41,ink);text('< BAR 1 >',203,41,ink)
 }
 let offset=isDrum?Math.max(0,row-5):0;
 for(let j=0;j<6;j++){
  let y=Y+j*lead, id=j+offset,sel=isDrum&&id===row;
  if(isDrum)box(6,y-5,14,10,sel?lilac:card,2);
  if(isDrum)miniDrum(id,13,y,sel?bg:soft)
  else text(['G','E','D','C','B','A'][j],13,y-3,soft);
  for(let i=0;i<16;i++){
   let x=31+i*12+Math.floor(i/4)*3,hit=((isDrum?hits[id]:(j===2?tune&0x8:j===3?tune&~8:0))>>i)&1;
   if(i%4===0)box(x-6,y-4,1,9,edge);
   if(hit){box(x-4,y-4,9,9,sel||!isDrum?lilac:ink,1);if(o.hold===i&&sel)dot(x,y,2,bg)}
   else if(i%4===0)outline(x-3,y-3,7,7,edge,bg,1);
   else box(x-2,y-1,5,3,edge,1)
  }
 }
 const p=31+pos*12+Math.floor(pos/4)*3
 if(!o.stop){box(p+5,Y-5,2,5*lead+10,green);pointer(p+5,Y-8,green)}
 if(!steps){
  for(let j=0;j<4;j++){let x=26+j*51;box(x,136,45,1,edge);box(x,133,2,4,edge)}
  keyboard('OCT')
 }
 else{
  for(let i=0;i<16;i++){
   const x=5+i*14+Math.floor(i/4)*2,hit=((isDrum?hits[row]:tune)>>i)&1;
   box(x,134,13,29,ivory,2);if(hit)box(x+2,145,9,14,black,2);else dot(x+6,155,1,black);
   if(o.hold===i)dot(x+6,151,2,ivory)
  }
  if(isDrum)for(let [i,u] of blacks.entries()){
   let x=4+u*14+Math.floor(u/4)*2;box(x-4,133,9,11,black,1);if(i===row)dot(x,139,2,lilac)
  }
  if(isDrum)text('< BAR 1 >',38,170,soft);else text('STEPS',28,170,soft);text(o.hold!==undefined?'HOLD W'+(o.hold+1):'W1 - W16',199,170,ink)
 }
 if(o.hold!==undefined)footer('step',[80,'1',100,'0']);else footer('grid',['P1','16',12,'1X'])
}
function synth(n,o){
 let f=o.filter??65,r=o.knob??(n===12?72:28);
 if(n===13){
  for(let i=-3;i<=3;i++){
   let x=120+32*i;if(i===0){dot(120,68,29,lilac);icon('bass',120,68,bg,lilac,3)}
   else for(let j=0;j<5;j++)box(x+j*4-8,68-((i*i+j*5)%17),2,2*((i*i+j*5)%17)+1,edge)
  }
  text('DEEP BASS',120,107,ink,2);text('< PRESETS >',120,130,soft)
 }else{
  text('ROUND SUB',9,38,ink,1,'l');text(n===12?'RELEASE '+r:'FILTER '+f,231,38,ink,1,'r');
  for(let i=0;i<4;i++)box(9,57+i*26,221,1,bed);
  let x=38+Math.round(f*.95),end=x+24+Math.round(r*.7)
  for(let i=9;i<=end;i+=4){
   let v=i<=x?(i-9)/(x-9):(end-i)/(end-x),h=Math.round(v*60)
   box(i,134-h,2,h,bed)
  }
  const a=bg===palettes[2].map(rgb565)[0];
  line(a?ink:K[0],9,133,x,73,2);line(a?lilac:K[1],x,73,end,133,2);
  mushroom(x,59);ring(end,133,4,ink,bg);
  if(n===12){let m=Math.round((end+x)/2);box(m+3,79,43,21,lilac,4);text(r,m+24,83,bg,2)}
 }
 keyboard();footer('edit',[f,r,30,'SAW'])
}
function strip(names,sel,Y,cells=8,draft=false){
 for(let i=0;i<cells;i++){
  let x=5+i*29,focus=i===sel,f=focus?lilac:card,c=focus?bg:ink;
  outline(x,Y,26,45,focus?lilac:edge,f,4)
  if(names[i]){
   text(names[i],x+13,Y+6,c);
   for(let j=0;j<3;j++){let w=6+((j*2+i)%3)*5;box(x+13-w/2,Y+19+j*7,w,4,c,1)}
  }else dot(x+13,Y+23,2,edge)
  if(focus)pointer(x+13,Y+46,lilac)
  if(draft&&names[i])box(x+3,Y+41,20,2,c)
 }
}
function halfKeys(active,items,parts=false){
 for(let i=0;i<16;i++){
  let x=5+14*i+(i>=8?6:0),first=i<8,ch=first?active===i:i-8<items,face=first?(ch?lilac:ivory):(ch?ink:card);
  outline(x,127,13,51,first?face:ch?ink:edge,face,2)
  if(first&&parts){
   for(let j=0;j<13;j++)for(let k=0;k<13;k++)if(partPixels[i][j]>>k&1)pixel(x+k,140+j,ch?bg:black);
   text(i+1,x+7,161,ch?bg:black)
  }else if(first){for(let v=0;v<3;v++)box(x+2+v,138+(v*4),9-v*2,2,ch?bg:black);text(i+1,x+7,160,ch?bg:black)}
  else if(ch)box(x+4,147,5,22,bg,2)
  else if(i===items+8)text('+',x+7,157,ink)
 }
 icon('hold',15,113,ink);text('W1-8',51,110);text('>',113,109,lilac);icon('tap',133,113,ink);text('W9-16',174,110);
}
function harmony(n,o){
 let heard=o.accepted&&n===16;
 text('< INVERT >',39,36,soft);text(n===15?'DEGREE / SLOT':n===16&&!heard?'NEW PHRASE':'C MAJOR',231,36,ink,1,'r');
 strip((n===16||o.phrase)?['C','AM','F','G']:['C','G','AM','F'],0,50,8,n===16&&!heard);
 if(n===15)halfKeys(o.degree??-1,4);
 else{
  if(n===16&&!heard){icon('harmony',89,123,lilac);text('TRY',132,120,ink)}else{tag(76,123,'HOME');text('+',101,120);tag(123,123,'W2');icon('chords',153,123,lilac)}
  if(n===16&&!heard)answer();else keyboard('INV',[0,2,4])
 }
 footer('harm',['C',n===16||o.phrase?'02':'01','3','MAJ'])
}
function groove(n,o){
 let idx=o.beat??0,orig=n===17,ms=orig?[[0x1111,0],[0x1010,1],[0x4444,2]]:beatLayers[idx];
 icon(orig?'tap':'groove',15,44,lilac);text(orig?'MINE':beatNames[idx],32,37,ink,2,'l');text(orig?'OWN':(idx+1)+' / 8',207,40,soft)
 for(let j=0;j<ms.length;j++){
  let y=(ms.length===3?68:62)+j*(ms.length===3?21:15);icon(drum[ms[j][1]],14,y,j?ink:lilac);
  for(let i=0;i<16;i++){
   const x=26+12*i+Math.floor(i/4)*4,hit=(ms[j][0]>>i)&1;
   if(hit)box(x,y-5,10,11,j?ink:lilac,2);else outline(x+1,y-4,8,9,edge,bg,2)
  }
 }
 for(let i=0;i<8;i++){
  let x=14+i*27;box(x,125,22,13,(!orig&&idx===i)?lilac:bed,2);text(i+1,x+11,128,(!orig&&idx===i)?bg:soft)
 }
 if(n===18&&!o.accepted)answer();else keyboard();
 footer('groove',[orig?'OWN':idx+1,'2',12,'1/4'])
}
function effect(n,o){
 let arp=n>20,on=n%2===0,room=o.room&&!arp;
 let k=arp?'arp':room?'room':'echo',key=on?(arp?'DOWN':room?'ROOM':'ECHO'):'OFF';
 icon(on?k:'off',21,45,lilac);text(key,39,38,ink,2,'l')
 if(!on){
  icon(arp?'arp':'echo',70,98,ink,bg,3);text('>',123,92,lilac,2)
  dot(173,99,27,K[0]);line(black,172,99,157,113,3);text('K1',173,77,black)
 }else if(arp){
  for(let i=0;i<8;i++){let x=14+i*27,y=65+(i%4)*20;
   box(x,y,21,10,i===1?lilac:ink,3);box(x+1,y+13,19,1,edge)}
  text('2 OCT',212,41,soft);
 }else {
  let v=o.knob??62;
  for(let i=0;i<53;i++){
   let h=2+Math.round(36*Math.pow(.975-(100-v)/1250,i)*Math.abs(Math.cos(i*(room?.9:.31))));
   box(14+i*4,101-h,room?2:3,h*2,i<5?lilac:ink,1)
  }
  text((room?'DECAY ':'FEEDBACK ')+v,229,41,soft,1,'r')
 }
 if(on&&!o.accepted)answer();else keyboard();
 footer(k,[key,on?(arp?'1/8':40):'-',on?(arp?'2':room?'42':'1/4'):'-',on?(arp?64:o.knob??62):'-'])
}
function toolPage(page,o){
 let list=toolsByPage[page].map(s=>s==='undo'&&o.redo?'redo':s),col=list.length===4?2:3,sel=Math.min(o.pick??0,list.length-1),width=col===2?112:74;
 text('SELECT',9,35,soft,1,'l');text(signWords[list[sel]],231,35,lilac,1,'r')
 for(let i=0;i<list.length;i++){
  let x=6+i%col*(width+3),y=47+Math.floor(i/col)*54,k=list[i],active=sel===i,b=active?lilac:card,c=active?bg:ink;
  if(k==='paste'&&!o.clip)c=active?bg:soft;
  outline(x,y,width,50,active?lilac:edge,b,5);
  let cx=x+width/2;
  icon(k,cx,y+12,c,b);
  text(k==='paste'&&!o.clip?'EMPTY':signWords[k],cx,y+24,c);
  text(shortNames[k]?'HOME+'+shortNames[k]:'-',cx,y+36,c)
 }
 tag(33,166,'HOME');text('BACK',74,163);tag(169,166,'SEL');icon('yes',202,166,green)
 text('< SELECT >',120,204,ink,2);text('TOOLS',120,225,soft)
}
function project(n,o){
 let picked=o.place??(n===26?1:0);
 for(let i=0;i<3;i++){
  const x=6+77*i,f=i===picked?lilac:card,c=i===picked?bg:ink
  outline(x,35,73,90,i===picked?lilac:edge,f,6);
  text('W'+(i+1),x+36,42,c);
  if(i!==2){icon(i?'groove':'song',x+36,73,c,f,2);text(i?'BEATS':'MY SONG',x+36,104,c)}
  else{icon('save',x+36,73,c,f,2);text('EMPTY',x+36,104,c)}
  if(i===picked)pointer(x+36,126,lilac)
 }
 if(n===25){
  // Pending and confirmed share a tray. Before SEL the block is outside it.
  outline(48,146,11,10,lilac,bg,2);line(lilac,42,157,42,164,2);line(lilac,42,164,64,164,2);line(lilac,64,157,64,164,2);
  text('NOT SAVED',139,149,ink,2);
  text('SEL TO SAVE',120,198,ink,2);text('HOME   BACK',120,222,soft)
 }else if(n===26){
  for(let i=0;i<2;i++){
   let x=6+117*i,sel=i===(o.action??0);outline(x,140,111,37,sel?lilac:edge,sel?lilac:card,4);
   icon(i?'save':'load',x+23,158,sel?bg:ink,sel?lilac:card);text(i?'SAVE HERE':'OPEN',x+67,155,sel?bg:ink)
  }
  text('< SELECT >',120,189,ink);tag(48,216,'HOME');text('BACK',93,213);tag(160,216,'SEL');icon('yes',197,216,green)
 }else{
  box(110,150,21,15,green,2);box(102,151,4,21,green);box(102,169,37,4,green);box(135,151,4,21,green);
  text('SAVED',120,191,green,2);text('SLOT '+(picked+1),120,216,soft)}
}
function song(n){
 let parts=['IN','UP','DR','BR','CL','END'],v=[2,4,7,2,8,1],keys=n===30;
 for(let i=0;i<6;i++){
  let x=7+i*38,h=v[i]*(keys?2:5);box(x,82-h,34,h,i===0?lilac:ink,1);icon(partNames[[0,2,3,4,6,7][i]],x+17,92,ink,bg)
 }
 if(keys){posts(2);halfKeys(-1,6,true)}else {text('HOME + W4',120,119,lilac);keyboard()}
 footer('song',['MINE','1','4','CUT'])
}
function draw(n,o={}){
 startDrawing(o.theme??0);
 let t=o.track??([7,8,14,15,16,24,28,29,30].includes(n)?2:[11,12,13,19,20,21,22].includes(n)?1:0);
 const pending=[16,18,20,22,27].includes(n)&&!o.accepted;
 header(n,t,{...o,pending});
 if(n===1){
  for(let j=0;j<4;j++){
   let x=30+60*j;line(edge,119,110,x,138);dot(x,138,2,lilac);
   box(x-26,185,53,49,black,5);dot(x,201,13,K[j]);icon(['kit','bass','melody','harmony'][j],x,201,black,K[j]);text(['BEAT','BASS','MELODY','CHORDS'][j],x,220,ivory)
  }
  mushroom(120,75,3);mushroom(54,93);mushroom(186,93);icon('spark',66,52,soft);icon('spark',182,48,soft)
  tag(120,126,'SEL',lilac,bg,43);keyboard()
 }else if(n===2)overview(t)
 else if(n<=4)mapPage(t,n===4,o.clip)
 else if(n<=8)keyGrid(o,n<7,n%2===0)
 else if(n<=10)mixer(t,n===10,o)
 else if(n<=13)synth(n,o)
 else if(n<=16)harmony(n,o)
 else if(n<=18)groove(n,o)
 else if(n<=22)effect(n,o)
 else if(n<=24)toolPage(o.page||(n===23?'SEQ':'HARMONY'),o)
 else if(n<=26||n===31)project(n,o)
 else if(n===27){
  for(let j=0;j<2;j++){
   text(j?'NEW':'NOW',8,42+j*55,soft,1,'l');
   for(let i=0;i<16;i++){
    let hit=(j?0x1511:0x1111)>>i&1,x=8+i*14;
    outline(x,55+j*55,12,24,hit?j?lilac:ink:edge,hit?j?lilac:ink:card,2)
   }
  }answer();text('APPLY?',120,200,ink,2)
 }else if(n===28){
  ring(60,88,31,red,bg,4);if(o.active)dot(60,88,21,red);else icon('note',60,86,red,bg,2)
  for(let i=0;i<8;i++)outline(110+15*i,69,10,39,i===0?lilac:edge,i===0&&o.active?red:card,3)
  text(o.active?'RECORDING':'PLAY FIRST NOTE',120,128,ink);keyboard('OCT',o.active?[0]:[]);footer('home',['120','16',12,86])
 }else song(n)
 return {buf,labels,track:t,pending}
}
const atlas=[
 ['Acht Spuren',role,['Drums','Bass','Akkorde','Pad','Melodie','Keys','Pluck','Akzente']],
 ['Elf Drum-Tasten',drum,['Kick','Snare','Hi-Hat zu','Hi-Hat auf','Clap','Tom','Rim','Conga','Shaker','String','Bell']],
 ['Fünf Wege über HOME',toolsByPage.HOME.slice(0,5),['Groove','Harmony','Melody','Song','Live']],
 ['Acht Songteile',partNames,['Intro','Loop','Build','Drop','Break','Interlude','Climax','Outro']],
 ['Werkzeuge und Projekte',['copy','paste','double','clear','undo','redo','bank','reset','unmute','follow','wide','remove','save','load'],['Kopieren','Einfügen','Verdoppeln','Takt leeren','Zurücknehmen','Wiederholen','Klangliste','Zurücksetzen','Alle laut','Bass folgt','Lage','Entfernen','Speichern','Öffnen']],
 ['Aktionen und Zustände',['tap','hold','loan','yes','no','vol','mute','lock','play','note','off','echo','room','arp'],['Tippen','Halten','Neue Belegung','Ja','Nein','Hörbar','Stumm','Gesperrt','Wiedergabe','Ton','Aus','Echo','Raum','Arpeggio']]
];

function glyph(k,theme=0){
 startDrawing(theme);icon(k,10,10,ink,bg);
 return Uint32Array.from({length:441},(_,i)=>buf[Math.floor(i/21)*240+i%21])
}
// Companion to the GLO sequence, outside the 240 px LCD.
// Four schematic LED states. Snapshot between hits on the drum track.
function gloLights(mode,track=0,muted=0){
 return {white:Array(16).fill(mode===9?1:0),black:blacks.map((_,i)=>
   mode===9?1:i>=8?0:i===track?3:muted>>i&1?1:2)}
}
function keyboardLights(mode,o={}){
 startDrawing()
 const levels=gloLights(mode,o.track,o.muted),shade=[0x101820,0x536170,0xa7b5bc,0xfffaf0]
 for(let i=0;i<16;i++){
  const x=8+14*i;
  outline(x,29,13,31,0x728298,shade[levels.white[i]],2);
 }
 blacks.forEach((v,i)=>{
  const x=7+14*v,level=levels.black[i]
  outline(x-6,9,13,31,0x728298,shade[level],2);
  if(mode===10&&i<8)text(i+1,x,20,level<2?ivory:black)
 })
 return buf.slice(0,240*68)
}
function signTile(k){
 startDrawing()
 const p=glyph(k)
 for(let j=0;j<15;j++)for(let i=0;i<15;i++){
  if(p[(j+3)*21+i+3]!==p[0])box(42+4*i,14+4*j,4,4,ink)
 }
 text(k,72,87,lilac,2);
 return Uint32Array.from({length:144*116},(_,i)=>buf[Math.floor(i/144)*240+i%144])
}
if(typeof module!=='undefined')module.exports={gloLights,keyboardLights,signTile,draw,axis,rgb565,palettes,ratio,titles,role,toolsByPage,beats,atlas,glyph,beatLayers}

