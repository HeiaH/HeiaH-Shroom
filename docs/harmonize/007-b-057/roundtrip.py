# SPDX-License-Identifier: MPL-2.0
"""Run in the checkout with HARMONIZE B, supplying the 0.4.56 and candidate host executables."""
import os
import hashlib
import subprocess as sp
import sys
import tempfile
from pathlib import Path
old, new = [Path(p).resolve() for p in sys.argv[1:]]
env = dict(os.environ, LOOM_LOAD='0', LOOM_WORK='1')
case = Path('tests/scenarios/shroom_harmonize.xy').read_text()
setup = case.split('tap SEL',1)[0]
with tempfile.TemporaryDirectory() as work:
    root = Path(work)

    def run(host, name, script):
        path = root/(name+'.xy')
        path.write_text(script)
        proc = sp.run([host, path, root], cwd=root, env=env, stdout=sp.PIPE, stderr=sp.STDOUT, text=True)
        if proc.returncode:
            raise SystemExit(name+' failed\n'+proc.stdout[-700:])

    def equal(a,b):
        x,y = [(root/n).read_bytes() for n in (a,b)]
        if not x or x != y:
            print(a,b,[(i,v,w) for i,(v,w) in enumerate(zip(x,y)) if v!=w][:16])
            raise SystemExit(f'mismatch {a} {b}: {len(x)} {len(y)}')
        print(a,b,'identical',len(x),hashlib.sha256(x).hexdigest())

    run(old,'old-create',setup+'projdump old.raw\nstoresave old.bin\n')
    read = 'wait 380\nstoreload old.bin\nprojload 1\nwait 500\n'
    run(old,'old-reload',read+'projdump old-loaded.raw\n')
    run(new,'new-load',read+'projdump loaded.raw\n')
    equal('old-loaded.raw','loaded.raw')
    fresh=(root/'old.raw').read_bytes()
    reloaded=(root/'old-loaded.raw').read_bytes()
    print('0.4.56 fresh versus first reload, changed bytes', sum(a!=b for a,b in zip(fresh,reloaded)))
    run(new,'new-create',setup+'projdump fresh-b.raw\nstoresave fresh-b.bin\n')
    run(new,'new-check',read.replace('old.bin','fresh-b.bin')+'projdump fresh-b-reload.raw\n')
    equal('old.raw','fresh-b.raw')
    equal('old-loaded.raw','fresh-b-reload.raw')
    run(new,'cancel',setup+'''projdump before.raw
tap SEL
row HARMONIZE
turn ALGO 1
tap PLAY
wait 210
expect hnotes 1
tap HOME
wait 2150
expect hnotes 0
tap PLAY
wait 380
expect wireon 0
expect dirty 0
projdump cancel.raw
''')
    equal('before.raw','cancel.raw')
    run(new,'commit',case.split('projnew\nprojload 1',1)[0]+'''projdump accepted.raw
storesave new.bin
''')
    run(new,'reload-accepted',read.replace('old.bin','new.bin')+'projdump new-loaded.raw\n')
    verify = """press HOME
tapkey w1
release HOME
expect hdraft 21601
expect note 9 1 1 69
tap HOME
wait 500
"""
    for mode, actions in [('direct', ''), ('after-keys', verify)]:
        for host, version in [(old, '56'), (new, '57')]:
            tag = version+'-'+mode
            run(host, tag, read.replace('old.bin','new.bin') +
                f'projdump {tag}-load.raw\n' + actions +
                f'projsave 1\nstoresave {tag}.bin\n')
            equal('new-loaded.raw', tag+'-load.raw')
            run(new, 'reopen-'+tag, read.replace('old.bin',tag+'.bin') +
                f'projdump {tag}-reopen.raw\n' + verify)
        equal('56-'+mode+'-reopen.raw','57-'+mode+'-reopen.raw')
    equal('new-loaded.raw','56-direct-reopen.raw')
    a = (root/'56-direct-reopen.raw').read_bytes()
    b = (root/'56-after-keys-reopen.raw').read_bytes()
    print('Direct save versus HOME W1 then save, offset/old/new',
          [(i,x,y) for i,(x,y) in enumerate(zip(a,b)) if x!=y][:16])
