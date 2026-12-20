# SPDX-License-Identifier: MPL-2.0
"""Repeat two suspect cases on each host independently. No CPU timing assertions."""
from pathlib import Path
import tempfile,hashlib,subprocess,sys,os
sys.path.insert(0,'tests/host')
import shroom_melody_test as lead
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
setup=lead.SETUP+'row MELODY\n'+'turn ALGO 1\n'*5+'expect rhhear 26\nwait 340\ntap SEL\nwait 400\n'
print("clock,host,iteration,png,wav",flush=True)
for fixed in (False,True):
    for name,h in zip(['base','L1'],sys.argv[1:]):
        h=Path(h).resolve()
        env={k:v for k,v in os.environ.items() if k not in ('LOOM_LOAD','LOOM_WORK')}
        if fixed:env.update(LOOM_LOAD='0',LOOM_WORK='1')
        with tempfile.TemporaryDirectory() as tmp:
            d=Path(tmp)
            def run(xy):
                (d/'run.xy').write_text(xy)
                r=subprocess.run([h,'run.xy','.'],cwd=d,env={**env,'LOOM_LOAD':'0' if fixed else '20'},stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
                if r.returncode:raise RuntimeError(r.stdout[-500:])
            run(setup+'\nprojdump ref.created\nprojsave 1 Groove\nstoresave ref.store\n')
            for n in range(10):
                subprocess.run([h,'tests/scenarios/autosave_off.xy',d],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,check=True)
                run('''wait 380
storeload ref.store
projload 1
wait 400
projdump ref.loaded
wav ref.wav
tap PLAY
wait 8500
tap PLAY
wait 500
wavstop
expect wireon 0
projsave 1 Groove
storesave ref.resaved
''')
                print('fixed' if fixed else 'initial',name,n,digest(d/'aoff_after_reboot.png'),digest(d/'ref.wav'),sep=',',flush=True)
