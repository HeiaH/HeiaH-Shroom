# SPDX-License-Identifier: MPL-2.0
"""Optional Playwright test. Pass --pictures to refresh the native LCD captures."""
from pathlib import Path
import base64, json, sys
from playwright.sync_api import sync_playwright
here = Path(__file__).resolve().parent
def run(browser, name, pictures):
    ctx = browser.new_context(viewport={'width':1360,'height':910},has_touch=True)
    p=ctx.new_page()
    errors=[]
    p.on('pageerror',lambda e: errors.append(str(e)))
    p.on('request',lambda r: errors.append(r.url) if not r.url.startswith('file:') else None)
    if name=='chromium':
        ctx.set_offline(True)
    # Passive test tap on the real browser synth, before its master output.
    p.add_init_script("""(() => {
      window.pitches=[]
      const start=OscillatorNode.prototype.start, link=AudioNode.prototype.connect
      OscillatorNode.prototype.start=function(...args){
        window.pitches.push(Math.round(this.frequency.value))
        return start.apply(this,args)
      }
      AudioNode.prototype.connect=function(node,...args){
        if(node===this.context.destination && !window.probe){
          window.probe=this.context.createAnalyser()
          probe.fftSize=8192
          probe.smoothingTimeConstant=0
          link.call(this,window.probe)
        }
        return link.call(this,node,...args)
      }
    })()""")
    p.goto((here/'index.html').as_uri())
    p.set_default_timeout(5000)
    def item(k): return p.locator('[data-id="'+k+'"]')
    def key(k,right=False):
        box=item(k).bounding_box()
        p.mouse.click(box['x']+box['width']/2,box['y']+box['height']*.78,button='right' if right else 'left')
    def chord(k):
        key('HOME',True)
        key(k)
        key('HOME',True)
    def label():return p.locator('canvas').get_attribute('aria-label')
    def check(title):
        assert title in label(),(title,label(),errors)
    def glyph(x,y):
        # Foreground mask, independent of header/strip background shades.
        return p.locator('canvas').evaluate("""(c,[x,y])=>Array.from(
            c.getContext('2d').getImageData(x,y,11,11).data
        ).filter((v,i)=>i%4===0).map(v=>Number(v>220)).join('')""",[x,y])
    def storage():
        return p.evaluate("JSON.parse(localStorage.getItem('shroom.011.core.v1'))")
    def shot(title):
        # Pixel and button levels agree even with the modal selection overlay.
        assert p.evaluate("""() => Kern.keys.every((k,j)=>{
          let x=k[0]==='W'?48+(+k.slice(1)-1)*12:43+Kern.gaps[+k.slice(1)-1]*12
          const v=+document.querySelector('[data-id="'+k+'"]').dataset.level
          const r=document.querySelector('canvas').getContext('2d').getImageData(x,k[0]==='W'?170:154,1,1).data[0]
          return r===[9,104,160,238][v]
        })"""),title
        if pictures:
            dest=here/'img'
            dest.mkdir(exist_ok=True)
            data=p.locator('canvas').evaluate('c=>c.toDataURL()').split(',')[1]
            (dest/(title+'.png')).write_bytes(base64.b64decode(data))
    assert p.locator('.key').count()==27 and p.locator('.dial').count()==8 and p.locator('.pad').count()==14
    shot('01-start')
    if pictures:
        p.screenshot(path=str(here/'img'/'panel.jpg'),type='jpeg',quality=84,full_page=True)
    key('K3');check('T5 Overview');shot('02-overview')
    play_mark=glyph(7,156)
    lead_mark=glyph(34,8)
    assert '1' in play_mark and '1' in lead_mark and play_mark!=lead_mark
    key('ALGO');check('T6 Overview')
    assert glyph(7,156)==play_mark and glyph(34,8) not in (play_mark,lead_mark)
    chord('B5');check('T5 Overview')
    key('REC');key('W2');key('REC');p.wait_for_timeout(270);key('REC');key('B3');key('REC');key('PLAY')
    key('EDIT');check('Sound');key('PRESETS');p.wait_for_timeout(950);key('K1')
    shot('03-sound')
    key('SEQ');check('Grid / play');shot('04-grid')
    # Overdub B3 may itself land on step six. Select a distinct pitch in
    # play first, so entering W6 is always an addition, never a toggle.
    key('W3');key('SEQ');check('steps');key('W6');shot('05-write')
    key('W6',True);key('K2');shot('05-held');key('W6',True)
    key('HOME');key('HOME');check('Home');shot('06-home')
    key('B1');key('SEQ');key('SEQ');key('B2');key('W5');key('W13');shot('07-drum')
    key('GLO');key('GLO');key('B4');shot('08-mixer')
    key('SAVE');key('SAVE');check('Project');shot('09-project')
    key('W2');shot('10-slot');key('SEL')
    key('W1');key('SELECT');key('SEL');check('Replace slot?');shot('10-confirm')
    key('HOME');check('Project');p.reload()
    key('SEL');check('Overview')
    persistent=not p.locator('#memory').inner_text()
    if persistent:
        data=storage()
        assert data['current']==1
        tracks=data['slots'][1]['tracks']
        lead=tracks[4]['patterns'][0]
        assert tracks[3]['mute'] and len(tracks[0]['patterns'][0])==2,tracks[0]['patterns'][0]
        assert sorted(n['key'] for n in lead)==[2,4,5],lead
        assert any(n['at']==5 and n['key']==4 and n['len']==2 for n in lead),lead
        assert tracks[4]['tone'][0]==74 and tracks[4]['preset']==1
    else: assert 'RAM' in p.locator('#memory').inner_text()
    # Explicitly hide the initially visible module before checking re-entry.
    key('SEL');key('SEL');key('SELECT');key('SEL')
    key('EDIT');chord('W2');check('Add Harmony');shot('11-question');key('SEL');shot('12-door')
    key('HOME');check('Sound');key('HOME');check('Overview')
    for i,k in enumerate(['W1','W3','W4','W5','ENV','LFO','ARP','FX']):
        chord(k) if k.startswith('W') else key(k)
        if 'Add ' in label():key('SEL')
        shot('door-'+k);key('HOME')
    key('SEL');shot('13-menu');key('SEL');shot('14-modules')
    key('SELECT');key('SEL') # Hide the second module, then open the example.
    key('SEL');key('SELECT');key('SEL')
    p.wait_for_timeout(900);key('HOME');shot('15-example')
    assert item('W2').get_attribute('data-level')=='2',label()
    key('HOME');key('SEQ');p.keyboard.down('a');key('EDIT');assert item('W1').get_attribute('aria-pressed')=='true'
    p.keyboard.up('a');assert item('W1').get_attribute('aria-pressed')=='false'
    p.keyboard.down('w');p.evaluate("window.dispatchEvent(new Event('blur'))")
    assert item('B1').get_attribute('aria-pressed')=='false'
    p.keyboard.up('w')
    # Real panel events, unmuted T2/T3. Shortcuts preserve the sound page,
    # a held T3 note and every pixel of the filter on return.
    chord('B3');key('EDIT');key('K1')
    check('T3 Sound / play')
    def lcd():return p.locator('canvas').evaluate('c=>c.toDataURL()')
    def soundcheck(roots):
        pitches=p.evaluate('window.pitches.splice(0)')
        assert pitches[::2]==roots,(roots,pitches)
        p.wait_for_function("""() => {
            const buf=new Float32Array(probe.fftSize)
            probe.getFloatTimeDomainData(buf)
            return buf.some(x=>Math.abs(x)>0.001)
        }""")
    key('HOME');key('SEL');key('SEL');key('SELECT');key('SEL') # unhide
    key('EDIT')
    p.keyboard.down('f')
    before=lcd()
    p.evaluate('window.pitches.length=0')
    chord('W2');check('T3 Harmony / play')
    soundcheck([262,330,392]);shot('16-chord')
    key('K4');soundcheck([262,330,392,65]);shot('17-bass')
    key('HOME');check('T3 Sound / play')
    assert lcd()==before
    p.keyboard.up('f');shot('18-filter')
    # H1: K4 already took the phrase on the previous visit.
    chord('W2');chord('W2');check('Harmony / door')
    assert glyph(7,156) not in (play_mark,lead_mark)
    p.evaluate('window.pitches.length=0')
    key('W2',True)
    soundcheck([294,349,440,73]);shot('19-degree')
    key('W9');key('W2',True);shot('20-placed')
    key('SEL');p.wait_for_timeout(920);shot('21-part')
    # H5: this is still the Example. The first two slots belong to the old song.
    key('HOME');key('SAVE');check('Project');shot('23-save-target')
    if persistent:
        assert storage()['slots']==data['slots'] and storage()['current']==1
        assert item('W3').get_attribute('data-level')=='3'
    key('SEL')
    if persistent:
        assert storage()['current']==2 and storage()['slots'][:2]==data['slots'][:2]
        def part():
            state=storage()
            return state['slots'][state['current']]['parts']['harmony']
        assert part()['slots']==[2,5,6,4] and part()['bass']==1
        p.reload();key('K4');key('EDIT');chord('W2');check('T3 Harmony / play')
        assert part()['slots'][0]==2
        key('K2');key('K3');shot('22-proposal')
        key('HOME');check('T3 Harmony');key('HOME');check('Sound');key('SAVE')
        assert part()['slots']==[2,5,6,4] and part()['color']==0
    print(name,'T3 chord and T2 bass frequencies and audio signal, filter pixels, degree to bar, SEL and HOME OK',flush=True)
    if name=='chromium':
        session=ctx.new_cdp_session(p)
        def finger(k,i):
            box=item(k).bounding_box()
            return dict(x=box['x']+box['width']/2,y=box['y']+box['height']*.8,id=i)
        def touch(event,points):
            session.send('Input.dispatchTouchEvent',dict(type='touch'+event,touchPoints=points))
        chord('W2');chord('W2');check('T3 Harmony / door')
        first=finger('W5',1);second=finger('W11',2)
        touch('Start',[first]);touch('Start',[first,second]);touch('End',[])
        key('SEL');key('HOME');key('SAVE')
        if persistent:assert part()['slots']==[2,5,5,4]
        first=finger('HOME',1);second=finger('B6',2)
        touch('Start',[first]);touch('Start',[first,second]);touch('End',[])
        p.wait_for_timeout(150);check('T6')
        # A pinned mouse key and keyboard key refer to the same contact.
        p.keyboard.down('a');key('W1',True);p.keyboard.up('a')
        assert item('W1').get_attribute('aria-pressed')=='true'
        key('W1');assert item('W1').get_attribute('aria-pressed')=='false'
        p.get_by_text('Vergleich',exact=True).click()
        p.get_by_text('SEL halten',exact=True).click()
        p.locator('#options .x').click()
        key('SEQ');key('SEL',True);check('steps');key('W7');key('SEL',True);check('play')
    if persistent:
        # All slots are now occupied. Compare the complete saved data after
        # cancellation and prove the working copy survived by saving it.
        p.reload();key('SEL');check('Overview')
        before=storage()
        assert before['current']==2 and all(before['slots'])
        key('K1');key('SEL');key('SELECT');key('SELECT');key('SEL')
        check('Discard edits?');key('SEL');key('K1')
        key('SAVE');key('SAVE');check('Project')
        assert storage()==before
        key('SELECT');key('SEL');check('Replace slot?');shot('24-replace')
        key('HOME');check('Project')
        assert storage()==before and 'Ungesichert' in p.locator('#memory').inner_text()
        key('SEL');check('Replace slot?');key('SEL')
        after=storage()
        assert after['current']==1 and after['slots'][1]['tempo']==115
        assert after['slots'][0::2]==before['slots'][0::2]
        assert not any(t['patterns'][0] for t in after['slots'][1]['tracks'])
        key('HOME');key('SEL');key('SELECT');key('SELECT');key('SEL')
        chord('REC');key('K1');key('SAVE');check('Overview')
        assert storage()['current']==1 and storage()['slots'][1]['tempo']==116
        last=storage()
        key('SEL');key('SELECT');key('SEL');key('SAVE');check('Project')
        key('SEL');check('Replace slot?');key('HOME')
        assert storage()==last
        p.reload();key('SEL');check('Overview')
        assert '116 BPM' in p.locator('#transport').inner_text() and storage()==last
        print(name,'H5 Example/New, free/full, cancel, confirm, Undo, direct SAVE and reload OK',flush=True)
    print(name,'N3 play marker distinct from Lead, Keys and Harmony OK',flush=True)
    # Last observation task: save and reload in the same tab, then export.
    # No recording unless explicitly selected. Reset only affects the trial.
    p.reload()
    assert p.locator('#logging').is_checked() is False
    p.locator('#logButton').click()
    assert p.locator('#export').is_disabled()
    p.locator('#logging').check()
    p.locator('[data-panel="options"]').click()
    for option in ['drumSteps','selHold']:
        p.locator(f'[data-pref="{option}"][value="1"]').click()
    p.locator('#options .x').click()
    key('K1');key('SEQ');key('SEQ');check('steps')
    key('SEL',True);check('play');key('W5');key('SEL',True);check('steps')
    key('EDIT');chord('W1')
    if 'Add ' in label():key('SEL')
    key('SEL',True);key('HOME');key('SEL',True)
    check('Sound / play')
    key('SAVE');key('SAVE');key('SEL',True);key('W2');check('Slot 2')
    key('HOME');key('SEL',True);check('Project / play')
    p.reload()
    assert p.locator('#logging').is_checked()
    assert p.locator('[data-pref="selHold"][value="1"]').get_attribute('aria-pressed')=='true'
    key('SEL');check('Overview')
    p.locator('#logButton').click()
    if name=='chromium':
        with p.expect_download() as save:
            p.locator('#export').click()
        events=json.loads(Path(save.value.path()).read_text())
        assert [x['type'] for x in events if x.get('id')=='W5']==['down','up']
        assert events[0]['type']=='start'
        reloaded=next(i for i,row in enumerate(events) if row['type']=='reload')
        assert any(row.get('id')=='SAVE' for row in events[:reloaded])
        assert events[-1]['to']=='Overview' and events[-1]['id']=='SEL'
    assert 'reload' in p.locator('#events').inner_text()
    p.locator('#logging').uncheck()
    key('W6')
    p.reload()
    p.locator('#logButton').click()
    assert not p.locator('#logging').is_checked()
    assert 'W6' not in p.locator('#events').inner_text()
    p.locator('#clearLog').click()
    p.reload()
    assert p.locator('#export').is_disabled()
    assert p.locator('#events li').count()==0
    if persistent:
        assert not p.locator('#memory').inner_text()
        assert p.evaluate("JSON.parse(localStorage.getItem('shroom.011.core.v1')).slots.some(Boolean)")
    # Denied storage must leave the panel playable and visibly warn before reload.
    p.add_init_script("""for (const k of ['localStorage','sessionStorage'])
        Object.defineProperty(window,k,{get(){throw Error('disabled')}})""")
    p.reload()
    p.locator('#logButton').click();p.locator('#logging').check()
    key('SAVE');assert 'RAM' in p.locator('#memory').inner_text()
    assert p.locator('#logWarning').is_visible()
    p.locator('#logButton').click()
    assert p.locator('#export').is_enabled()
    for w in [360,390,760,820,1280]:
        p.set_viewport_size(dict(width=w,height=850))
        assert p.evaluate('document.body.scrollWidth <= innerWidth'),w
    # Fresh start, rapid computer keyboard route. Verify actual energy at
    # C2 in the output, not just oscillator creation while another key sounds.
    p.reload()
    p.keyboard.press('4');p.keyboard.press('t')
    check('T3 Sound / play')
    clean=lcd()
    p.keyboard.press('Space+s');check('T3 Harmony / play')
    p.keyboard.press('4')
    p.wait_for_function("""() => {
        const bins=new Float32Array(probe.frequencyBinCount)
        probe.getFloatFrequencyData(bins)
        const i=Math.round(65.406*probe.fftSize/probe.context.sampleRate)
        return bins[i]>-54 && bins[i]>bins[i+4]+10
    }""")
    p.keyboard.press('Space');check('T3 Sound / play')
    assert lcd()==clean
    print(name,'fresh K4, EDIT, Space+S, 4, Space / C2 in output spectrum and identical filter OK',flush=True)
    assert not errors,errors
    print(name,browser.version,'localStorage' if persistent else 'RAM', 'file:// panel, LCD, audio context, recording, slots, shortcuts, SEL release, reload log, reset, RAM fallback, no network requests OK',flush=True)
    ctx.close()
with sync_playwright() as pw:
    for name in ['chromium','webkit'] if '--webkit' in sys.argv else ['chromium']:
        b=getattr(pw,name).launch()
        try:run(b,name,'--pictures' in sys.argv and name=='chromium')
        finally:b.close()
