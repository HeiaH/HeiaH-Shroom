#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Exercise the Baukasten with the real panel/engine and simulated storage."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

from PIL import Image, ImageChops

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--host', type=Path, default=ROOT/'app/build/host/mycel_host')
parser.add_argument('--from061', type=Path, help='0.4.61 Standard host for the no-autosave test')
parser.add_argument('--classic', type=Path, help='0.4.64 Standard host for the format 200 round trip')
parser.add_argument('--legacy', type=Path, help='0.4.63 Standard host for import and refusal tests')
args = parser.parse_args()
host = args.host.resolve()
out = ROOT/'app/build/baukasten'
out.mkdir(exist_ok=True, parents=True)


def run(name, steps, exe=host):
    folder = out/name
    folder.mkdir(exist_ok=True)
    commands = folder/'test.xy'
    commands.write_text(steps.strip()+'\n')
    with (folder/'host.log').open('w') as f:
        result = subprocess.run([exe, commands, folder], stdout=f, stderr=subprocess.STDOUT,
                                cwd=folder, env={**os.environ, 'SHROOM_START':'1'})
    data = (folder/'host.log').read_text()
    if result.returncode or 'LAYOUT' in data or 'FAILED' in data:
        print('\n'.join(line[:150] for line in data.splitlines() if '  ok ' not in line)[:1200])
        raise SystemExit(f'{name} failed')
    print(f'{name}: {data.count("  ok ")} checks OK')


for path in sorted(Path(__file__).parent.glob('*.xy')):
    run(path.stem, path.read_text())
run('f2', (ROOT/'docs/auftraege/012-probe/haengende-note.xy').read_text())
sound = out/'harmony'
before, after = (Image.open(sound/n).convert('RGB') for n in ('03-sound.png', '06-back.png'))
changed = ImageChops.difference(before, after).getbbox()
assert changed is None or (changed[1] >= 146 and changed[3] <= 180), changed   # (the small keyboard shows the chord's keys now)
print('Sound page before and after preview: identical but for the keys that fit')

shortcut = 'press HOME\ntapkey w1\nrelease HOME\n'
taken = shortcut+'tap SEL\ntap HOME\nwait 1500\n'+shortcut      # (HOME lets a proposal go: taken first, then the keys lent)
trial = ['wait 350','turn K4 1','tap EDIT',taken,'expect bkmode 4']
for degree in range(1,9):
    for slot in range(1,9):
        trial.extend([f'key w{degree-1} down',f'tapkey w{slot+7}',f'key w{degree-1} up',
                      f'expect bkpos{slot} {degree}','expect bkdegree 1','expect bkheld 0'])
trial.extend(['tap HOME','tap HOME','tap HOME','expect bkpage 1','expect bkdegree 1',
              'expect bktrial 0','expect nsteps 3 0','expect tkmiss 0','wait 1200','expect keysheld 0'])
run('degree-slot-64','\n'.join(trial))

keys = [f'w{i}' for i in range(16)]+[f'b{i}' for i in range(11)]
paths = ['wait 350','tap SEL']
for track in range(8):
    paths.extend(['press HOME',f'tapkey b{track}','release HOME',f'expect trk {track+1}'])
    for route in ['tap EDIT','tap SEQ','tap GLO',shortcut]:
        paths.extend([route,'expect bkmode 0',f'expect trk {track+1}'])
        paths.extend('tapkey '+k for k in keys)
        paths.extend(['tap HOME']*(1 if route==shortcut else 2)+['expect homecard 0','expect bkpage 1',f'expect nsteps {track+1} 0','expect bktrial 0'])
paths.extend(['wait 1500','expect keysheld 0','expect wireon 0','expect tkmiss 0'])
run('play-8x4x27','\n'.join(paths))

variants = ['wait 350','turn K4 1','tap EDIT',taken]
for key in range(24):
    if key:
        variants.append('turn K1 1')
    for color in range(5):
        if color:
            variants.append('turn K3 1')
        variants.extend(f'tapkey w{i}' for i in range(8))
    variants.append('turn K3 -4')
variants.extend(['tap HOME','tap HOME','expect bktrial 0','expect bkdegree 1','wait 1200',
                 'expect tkmiss 0','expect keysheld 0'])
run('chord-labels-24x5x8','\n'.join(variants))

if args.from061:
    with tempfile.TemporaryDirectory() as temp:
        dest = Path(temp)
        run('make-061',f'''wait 350
bpm 111
wait 250
hits 1 1 1 x...x...x...x...
projsave 1
storesave {dest}/before''', args.from061.resolve())
        run('no-auto-061',f'''storeload {dest}/before
reboot
wait 450
expect nsteps 1 4
expect bktempo 1110
turn K4 1
tap EDIT
turn K1 -3
{shortcut}
tap SEL
tap HOME
tap SEL
tap SEL
tap HOME
tap PLAY
wait 2100
tap PLAY
wait 6000
expect dirty 1
expect bkband 2
expect bkdegree 1
storesave {dest}/after''')
        assert (dest/'before').read_bytes() == (dest/'after').read_bytes()
        print('0.4.61 storage byte-identical after edits, playing and six seconds stopped')

if args.classic:
    classic = args.classic.resolve()
    with tempfile.TemporaryDirectory() as temp:
        dest = Path(temp)
        source = args.legacy.resolve() if args.legacy else classic
        run('make-classic',f'''wait 350
bpm 111
wait 250
hits 1 1 1 x...x...x...x...
expect nsteps 1 4
projsave 1
storesave {dest}/classic''',source)
        run('load-classic',f'''storeload {dest}/classic
reboot
wait 350
expect nsteps 1 4
expect bktempo 1110
storesave {dest}/untouched
turn K4 1
tap EDIT
turn K1 -3
{shortcut}
tap SEL
tap HOME
tap SEL
tap SEL
{shortcut}
key w1 down
tapkey w8
key w1 up
tap SEL
tap HOME
tap SAVE
expect dirty 0
storesave {dest}/new
reboot
wait 350
expect bkcut 107
expect bkband 2
expect bkdegree 2
projdump {dest}/via-new''')
        assert (dest/'classic').read_bytes()==(dest/'untouched').read_bytes()
        run('read-back',f'''storeload {dest}/new
reboot
wait 350
expect hbtrack 2
expect nsteps 1 4
projdump {dest}/via-old''',classic)
        if args.legacy:
            run('old-guard',f'''storeload {dest}/new
reboot
wait 350
expect hbtrack 0
expect nsteps 1 4
storesave {dest}/unchanged''',source)
            assert (dest/'new').read_bytes()==(dest/'unchanged').read_bytes()
            print('0.4.63 sees four hits but loses Band settings in RAM. Stored bytes unchanged after boot.')
        assert (dest/'via-new').read_bytes()==(dest/'via-old').read_bytes()
        print('Reloaded project: identical pattern, project and parameter bytes in both hosts')
