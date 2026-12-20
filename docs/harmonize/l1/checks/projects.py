# SPDX-License-Identifier: MPL-2.0
"""Run from an isolated checkout with the two host executables as arguments."""
from pathlib import Path
import hashlib, os, subprocess, sys, tempfile
sys.path.insert(0,'tests/host')
from shroom_groove import scenario
import shroom_band_test as band
import shroom_melody_test as lead
before, after=[Path(p).resolve() for p in sys.argv[1:]]
def run(d,host,script):
    (d/'run.xy').write_text(script)
    r=subprocess.run([host,'run.xy','.'],cwd=d,env={**os.environ,'LOOM_LOAD':'0','LOOM_WORK':'1'},stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    if r.returncode:raise RuntimeError(r.stdout.decode(errors='replace')[-1000:])
def digest(data):
    return hashlib.sha256(data).hexdigest()
def compare(d,name,suffix):
    a,b=[(d/(part+suffix)).read_bytes() for part in ('ref','l1')]
    if not a or a!=b:raise AssertionError((name,suffix,len(a),len(b),digest(a),digest(b)))
    if suffix.endswith('.wav') and not any(a[44:]):raise AssertionError('silent')
    print(name,suffix,len(a),digest(a),sep=',',flush=True)
def cases():
    for beat in range(2):
        for mode in range(3):
            yield f'layered-{beat+1}-{mode+1}',scenario(beat,mode).split('usbwav')[0],5500
    for i,ident in enumerate(band.IDS):
        yield f'groove-{ident}',band.SETUP+'row GROOVE\n'+'turn ALGO 1\n'*i+f'expect rhhear {ident}\ntap SEL\nwait 400\n',4500
    for i in range(9):
        yield f'melody-{i+1}',lead.SETUP+'row MELODY\n'+'turn ALGO 1\n'*i+f'expect rhhear {21+i}\nwait 340\ntap SEL\nwait 400\n',500+(2 << (i//3))*2000
print("case,kind,bytes,sha256_both")
with tempfile.TemporaryDirectory() as tmp:
    d=Path(tmp)
    for tag,h in [('ref',before),('l1',after)]:
        run(d,h,f'wait 450\nwebtables {tag}.web.json\nkitdata {tag}.kit.json\n')
    for s in ('.web.json','.kit.json'):compare(d,'catalog',s)
for name,setup,ms in cases():
    with tempfile.TemporaryDirectory() as tmp:
        d=Path(tmp)
        for tag,h in [('ref',before),('l1',after)]:
            run(d,h,setup+f'\nprojdump {tag}.created\nprojsave 1 Groove\nstoresave {tag}.store\n')
            run(d,h,f'''wait 380
storeload ref.store
projload 1
wait 400
projdump {tag}.loaded
wav {tag}.wav
tap PLAY
wait {ms}
tap PLAY
wait 500
wavstop
expect wireon 0
projsave 1 Groove
storesave {tag}.resaved
''')
        for s in ('.created','.store','.loaded','.wav','.resaved'):compare(d,name,s)
