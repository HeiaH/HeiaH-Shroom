const {chromium}=require('playwright'),assert=require('node:assert/strict'),fs=require('fs');
(async()=>{
const browser=await chromium.launch({executablePath:process.env.CHROMIUM||'/usr/bin/chromium',args:['--disable-dev-shm-usage']});
try {
 const p=await browser.newPage({viewport:{width:1366,height:850},reducedMotion:'reduce'}),errors=[];
 p.setDefaultTimeout(2800);
 p.on('pageerror',e=>{errors.push(e.message);console.error(e.message)});
 console.log('Chromium '+browser.version()+' · '+(process.argv[2]?'HTTP':'embedded HTML, network off'));
 if(process.argv[2])await p.goto(process.argv[2]);
 else{
   await p.context().setOffline(true);
   await p.setContent(fs.readFileSync(__dirname+'/index.html','utf8'));
 }
 const key=async(...ks)=>{for(const k of ks)await p.locator('[data-k="'+k+'"]').click()};
 const mode=i=>p.locator('[data-mode="'+i+'"]').click();
 const reset=()=>p.locator('#restart').click();
 const state=()=>p.evaluate(()=>[mode,phase,items().map(x=>x?.id??'-').join(''),track,redo]);
 const check=async(...args)=>assert.deepEqual((await state()).slice(0,args.length),args);
 const shot=async n=>p.screenshot({path:'proof/'+n+'.png',fullPage:true});
 const lcd=async n=>fs.writeFileSync('proof/'+n+'.png',Buffer.from((await p.locator('#lcd').evaluate(c=>c.toDataURL())).split(',')[1],'base64'));
 fs.mkdirSync('proof',{recursive:true});
 await check(0,'base','01234567');await shot('start');
 const strip=(y,h)=>p.evaluate(([y,h])=>Array.from(ctx.getImageData(0,y,240,h).data),[y,h]);
 const knobs=await strip(187,49),keyboard=await strip(153,29);
 await p.evaluate(()=>{idle=Date.now()-2*bar;draw()});await lcd('cue');
 assert.deepEqual(await strip(187,49),knobs,'K1..4 missing during hint');
 assert.notDeepEqual(await strip(153,29),keyboard,'no idle hint');
 await p.evaluate(()=>{idle=Date.now()-4*bar;draw()});
 assert.deepEqual(await strip(153,29),keyboard,'keyboard did not return');
 const double=k=>p.locator('[data-k="'+k+'"]').dblclick();
 await key('HOME');await double('W16');await check(0,'bin','01234567');
 await double('SEL');await check(0,'confirm','01234567');await reset();
 console.log('PASS · rotating hint, K1..4 stay pixel-identical, W16 and SEL double-click guards');
 await key('HOME');await lcd('map');await key('W16');await check(0,'bin','01234567');await lcd('chords');
 await key('W10');await check(0,'bin','0-234567');await lcd('gap');
 await key('W10','W16');await check(0,'bin','0-23456-');
 await key('HOME','HOME','REC');await check(0,'base','01234567',2,true);await lcd('undo');
 await key('HOME','PLAY');await check(0,'base','0-23456-',2,false);await lcd('redo');
 await mode(1);await key('HOME');assert.equal(await p.evaluate(()=>nextKey()),'W16');
 await key('REC');await check(0,'base','01234567',2,true);
 await reset();await mode(1);await key('HOME','W16');await lcd('parts');
 await double('W10');await check(1,'bin','02345---');await lcd('shift');await key('HOME','HOME','REC');await check(1,'base','012345--');
 await reset();await key('HOME','W16','SEL');await check(1,'confirm','012345--');await lcd('all');await key('HOME');await check(1,'bin','012345--');
 await key('SEL','SEL');await check(1,'base','--------');await key('HOME','REC');await check(1,'base','012345--');
 await reset();await mode(2);await key('HOME','W16');await shot('desktop');await lcd('clips');
 await key('B7');await check(2,'blocked','012-456-');await lcd('blocked');await key('HOME','B3');await check(2,'confirm','012-456-');await lcd('shared');
 await key('HOME','B5');await check(2,'bin','012--56-',2);await key('B7','HOME','HOME','HOME','REC');await check(2,'base','012-456-',2,true);
 await reset();await key('HOME','W16','B5','B6');await check(2,'confirm','012--56-');await key('SEL','HOME','HOME','REC');await check(2,'base','012--56-');
 await reset();await key('HOME','W16','B5','HOME','HOME','W16','B6');await check(2,'confirm','012--56-');
 await key('HOME','HOME','HOME','REC');await check(2,'base','012-456-');
 console.log('PASS · double click removes one part, undo across tabs, clip warning after reopening');
 await reset();await key('HOME','W16','SEL','SEL');await check(2,'base','01--456-',2);await key('HOME','REC');await check(2,'base','012-456-');
 await reset();await key('HOME','REC');await check(2,'base','012-456-');
 await key('HOME','W4');await check(1,'base');await key('HOME','W2');await check(0,'base');
 await key('HOME','B6','HOME','W16','SEL','SEL');await check(2,'base','012-4-6-',5);
 await reset();await mode(0);await key('HOME','W16',...Array.from({length:8},(_,i)=>'W'+(i+9)));await check(0,'base','--------');
 await key('HOME','REC');await check(0,'base','01234567');await reset();
 for(const w of [1280,1024,810,768,412,375,320]){
   await p.setViewportSize({width:w,height:w>780?760:810});
   assert(await p.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'overflow '+w);
   if(w===375){await key('HOME','W16');await shot('phone');await key('W10','HOME','HOME','REC');await check(0,'base','01234567')}
 }
 for(let i=0;i<3;i++){await p.locator('#tones button').nth(i).click();await p.locator('#zoom').click();await p.locator('#close').click()}
 await p.setViewportSize({width:1150,height:910});
 await p.locator('#allHints').click();
 assert.equal(await p.locator('#cards canvas').count(),17);
 assert(await p.evaluate(()=>Object.keys(ART.hints).every(t=>document.getElementById('tip'+t))));
 await shot('hints');
 await p.setViewportSize({width:320,height:680});
 assert(await p.evaluate(()=>$('modal').scrollWidth<=$('modal').clientWidth));
 await p.keyboard.press('Escape');
 await p.emulateMedia({reducedMotion:'no-preference'});
 await mode(0);await reset();await key('HOME','W16');
 assert.equal(await p.locator('[data-k="W10"]').evaluate(e=>getComputedStyle(e,'::after').animationName),'none');
 await p.locator('#allHints').click();
 assert(await p.evaluate(()=>{beat=0;draw();const a=$('tipBACK').toDataURL();beat=2;draw();return a!==$('tipBACK').toDataURL()&&a!==$('tipMORE').toDataURL()}));
 await p.keyboard.press('Escape');
 console.log('PASS · all 17 key hints from 0.15.1, narrow hint sheet, no page errors');
 await p.locator('#help').click();await p.keyboard.press('Escape');
 assert.deepEqual(errors,[]);console.log('PASS · chord gaps, part shifts, clips, SEL, shared patterns, full undo, history, 7 widths, 3 tones and zoom');
}finally{await browser.close()}
})().catch(e=>{console.error(e.message);process.exitCode=1})
