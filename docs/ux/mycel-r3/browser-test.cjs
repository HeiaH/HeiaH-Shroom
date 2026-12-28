// Optional: Playwright + Chromium. Test the self-contained page without a server.
const assert=require('node:assert/strict'),fs=require('node:fs'),{chromium}=require('playwright')
const html=fs.readFileSync(__dirname+'/MYCEL-Runde-3.html','utf8')
async function test(){
 const errors=[],requests=[];
 const b=await chromium.launch({executablePath:process.env.CHROMIUM||'/usr/bin/chromium',headless:true})
 try{
  const p=await b.newPage({viewport:{width:1280,height:920}})
  p.setDefaultTimeout(4000)
  p.on('pageerror',e=>errors.push(e.message))
  p.on('request',r=>requests.push(r.url()))
  await p.setContent(html)
  const run=async f=>p.evaluate(f)
  for(let w of [360,390,768,1280]){
   await p.setViewportSize({width:w,height:930});
   await run(()=>{
    for(let k of ['views','signs','paths']){
     document.querySelector('#'+k).click()
     if(document.body.scrollWidth>innerWidth)throw Error('overflow '+innerWidth+' '+k)
    }
    document.getElementById('views').click()
   })
  }
  await run(()=>{
   for(let i=0;i<3;i++){
    $('theme').selectedIndex=i;$('theme').dispatchEvent(new Event('change'))
    for(let j=1;j<=28;j++){
     load(j)
     if($('screen').toDataURL()!==$('thumbs').children[j-1].querySelector('canvas').toDataURL())throw Error('thumbnail '+j)
     for(let slider of $('turn').querySelectorAll('input')){
      for(let v of [slider.min,slider.max]){slider.value=v;slider.dispatchEvent(new Event('input'))}
     }
    }
    for(let id of ['signs','paths','views'])$(id).click()
   }
   $('theme').selectedIndex=0;$('theme').dispatchEvent(new Event('change'));load(9)
  })
  const click=s=>p.locator('#actions').getByRole('button',{name:s,exact:true}).click()
  const picture=()=>run(()=>$('screen').toDataURL())
  const open=k=>p.evaluate(k=>load(k),k)
  const old=await picture()
  await click('GLO');const all=await picture()
  assert.notEqual(old,all)
  for(let i=1;i<=8;i++){
   await click('B'+i);assert.equal(await run(()=>state.muted),1<<(i-1))
   await click('B'+i);assert.equal(await run(()=>state.muted),0)
  }
  await click('GLO');assert.equal(await picture(),old)
  for(let k of [5,7]){
   await open(k);const before=await picture()
   await click('SEQ');await click('SEQ');assert.equal(before,await picture())
   await click('SEQ');const steps=await picture();await click('W1');assert.notEqual(await picture(),steps)
   await click('W1');assert.equal(await picture(),steps)
  }
  for(let k of [16,18,20,22,27]){
   await open(k);let before=await picture()
   for(let key of ['GLO','SAVE']){await click(key);assert.equal(await picture(),before)}
   await click('SEL');assert.notEqual(await picture(),before)
   await open(k);await click('HOME');assert.notEqual(await picture(),before)
  }
  // The examples can be re-opened without resetting the current track, edits or mute.
  await open(9)
  await run(()=>{let a=$('turn').querySelectorAll('input');a[1].value=5;a[1].dispatchEvent(new Event('input'));a[0].value=30;a[0].dispatchEvent(new Event('input'))})
  const mixed=await picture()
  await click('SEL');await click('HOME');assert.equal(await picture(),mixed)
  await click('GLO');await click('GLO');assert.equal(await picture(),mixed)
  await open(6);await click('B2');await click('W1');const edited=await picture()
  for(let key of ['SEL','HOME halten']){
   await click(key);await click('HOME');assert.equal(await picture(),edited)
  }
  await click('SEL');await click('SEL');assert.equal(await picture(),edited)
  await click('SEL');await click('SELECT ›');await click('SEL');await click('HOME')
  assert.equal(await picture(),edited)
  await open(15);let chords=await picture()
  await click('K2 drehen');await click('HOME');assert.equal(await picture(),chords)
  await open(25);const notSaved=await picture();await click('SAVE');assert.equal(await picture(),notSaved)
  await click('SEL');assert.equal(await run(()=>n),31)
  await open(26);await click('SELECT');await click('SEL');assert.equal(await run(()=>n),26)
  await open(29);const song=await picture();await click('HOME + W4');await click('HOME + W4');assert.equal(await picture(),song)
  await open(28);await click('W1');assert.equal(await run(()=>state.active),true)
  await open(23);await click('SEL');await click('SEL');await click('SELECT ›');await click('SEL');assert.equal(await run(()=>n),27)
  await run(()=>{
   for(let v=2;v<=31;v++){
    load(v)
    for(let i=0;n!==2&&i<4;i++){
     const key=[...$('actions').children].find(b=>b.textContent==='HOME')
     if(!key)throw Error('Missing HOME '+n)
     key.click()
    }
    if(n!==2)throw Error('HOME path '+v)
   }
   for(let v=1;v<=28;v++){
    load(v);const len=$('actions').children.length
    for(let j=0;j<len;j++){load(v);$('actions').children[j].click()}
   }
   for(let pg in toolsByPage)for(let i=0;i<toolsByPage[pg].length;i++){
    transition(23,{page:pg,pick:i});[...$('actions').children].find(x=>x.textContent==='SEL').click()
   }
  })
  let file=p.waitForEvent('download');await p.click('#download');let down=await file
  let p2=await b.newPage();p2.on('pageerror',e=>errors.push(e.message))
  await p2.setContent(fs.readFileSync(await down.path(),'utf8'))
  assert.equal(await p2.locator('#thumbs button').count(),28)
  assert.deepEqual(requests,[]);assert.deepEqual(errors,[])
  console.log('Chromium '+b.version()+' OK. Widths 360/390/768/1280, 84 theme thumbnails, GLO, SEQ, TRY, SAVE, SONG, REC, tools, HOME paths, edit retention, offline export. No network requests.')
 }finally{await b.close()}
}
test().catch(e=>{console.error(e.stack.split('\n').filter(x=>x.length<256).join('\n'));process.exitCode=1})

