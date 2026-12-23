#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Seeded physical key release stress. No SAVE, no user data, no hardware."""
import os, random, subprocess, sys, tempfile
from pathlib import Path

host = Path(sys.argv[1]).resolve()
keys = [f'w{i}' for i in range(16)]+[f'b{i}' for i in range(11)]
with tempfile.TemporaryDirectory() as work:
    os.chdir(work)
    for seed in range(36):
        rnd = random.Random(seed)
        active = set()
        cmd = ['wait 350','turn K4 1','tap EDIT','tap PLAY']
        for _ in range(180):
            op = rnd.randrange(10)
            if op < 6:
                k = rnd.choice(keys)
                cmd.append(f'key {k} '+('up' if k in active else 'down'))
                active.symmetric_difference_update({k})
            elif op < 8:
                cmd.append('tap '+rnd.choice(['OCT+','OCT-']))
            elif op == 8:
                cmd.append('turn ALGO '+rnd.choice(['1','-1']))
            else:
                cmd.append(rnd.choice(['tap EDIT','tap GLO','tap HOME','tap SEQ']))
        cmd.extend('key '+k+' up' for k in sorted(active))
        cmd.extend(['tap PLAY','wait 2400','expect playing 0','expect voices 0',
                    'expect keysheld 0','expect wireon 0'])
        Path('case.xy').write_text('\n'.join(cmd)+'\n')
        result = subprocess.run([host,'case.xy','.'], text=True, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, env={**os.environ, 'SHROOM_START':'1'})
        if result.returncode or 'FAIL' in result.stdout:
            sys.exit(f'seed {seed}\n{result.stdout[-600:]}')
    print('PASS 36 seeds x 180 panel events, stopped without stuck voices, keys or MIDI')
