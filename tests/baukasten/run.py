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
parser.add_argument('--card-image', action='store_true', help='start each MYCEL scenario with a fresh FAT32 card (mtools)')
args = parser.parse_args()
host = args.host.resolve()
out = ROOT/'app/build/baukasten'
out.mkdir(exist_ok=True, parents=True)


def run(name, steps, exe=host):
    folder = out/name
    folder.mkdir(exist_ok=True)
    commands = folder/'test.xy'
    commands.write_text(steps.strip()+'\n')
    env = {**os.environ, 'SHROOM_START':'1'}
    with tempfile.TemporaryDirectory() as work, (folder/'host.log').open('w') as f:
        if args.card_image and exe == host:
            img = Path(work)/'card.img'
            with img.open('wb') as card:
                card.truncate(64 << 20)
            subprocess.run(['mformat','-i',str(img),'-F','-v','MYCELTEST','::'], check=True)
            subprocess.run(['mmd','-i',str(img),'::/FM1'], check=True)
            env['FM1B_SD_IMAGE'] = str(img)
        result = subprocess.run([exe, commands, folder], stdout=f, stderr=subprocess.STDOUT,
                                cwd=folder, env=env)
    data = (folder/'host.log').read_text()
    if result.returncode or 'LAYOUT' in data or 'FAILED' in data:
        print('\n'.join(line[:150] for line in data.splitlines() if '  ok ' not in line)[:1200])
        raise SystemExit(f'{name} failed')
    print(f'{name}: {data.count("  ok ")} checks OK')


for path in sorted(Path(__file__).parent.glob('*.xy')):
    run(path.stem, path.read_text())
with tempfile.TemporaryDirectory() as temp:
    dest = Path(temp)
    run('save-gate', f'''wait 350
tap SEL
turn K1 2
tap SAVE
tap SEL
expect openslot 1
expect dirty 0
storesave {dest}/before
tap HOME
turn K1 2
tap SAVE
tap SAVE
expect dirty 1
tap HOME
wait 6100
expect dirty 1
storesave {dest}/cancel
tap SAVE
tap SEL
expect dirty 0
storesave {dest}/kept
reboot
wait 500
expect bktempo 1240''')
    before = (dest/'before').read_bytes()
    assert before == (dest/'cancel').read_bytes() and before != (dest/'kept').read_bytes()
    print('SAVE twice and cancel leaves storage byte-identical. SEL writes the change.')

run('f2', (ROOT/'docs/auftraege/012-probe/haengende-note.xy').read_text())
sound = out/'harmony'
before, after = (Image.open(sound/n).convert('RGB') for n in ('03-sound.png', '06-back.png'))
changed = ImageChops.difference(before, after).getbbox()
assert changed is None or (changed[1] >= 146 and changed[3] <= 180), changed   # (the small keyboard shows the chord's keys now)
print('Sound page before and after preview: identical but for the keys that fit')

def panel(name, box=(0, 149, 240, 178)):
    with Image.open(out/'faden'/(name+'.png')) as im:
        assert im.size == (240,240)
        return im.convert('RGB').crop(box).tobytes()


assert len({panel(n) for n in ('02-home','tip-track','tip-cycle')}) == 3
assert len({panel(n) for n in ('07-seq','tip-steps','tip-return')}) == 3
assert panel('tip-grid') != panel('tip-clear')
assert panel('tip-turn-a') != panel('tip-turn-b')
assert panel('22-arp') == panel('keep') != panel('21-arrow-a')
assert panel('21-arrow-a',(76,51,190,140)) != panel('21-arrow-b',(76,51,190,140))
for a,b in [('09-glo','10-mute'), ('07-seq','08-steps'), ('05-seq','06-beat')]:
    assert panel(a,(46,0,115,27)) != panel(b,(46,0,115,27))
print('Faden strip, rotation, input, pending preview, directional arrows and second-level headers OK')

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

# The bin must either put the whole pattern in the one undo slot or do nothing.
# Seven controls across 256 steps can fill 26 lane pages. Try both ways to delete.
panel = ['wait 350', 'tap SEL']
pick = ['tap HOME','tapkey b2','expect trk 3']
trash = ['tap HOME','tapkey w15','expect homecard 0']
menu_bin = ['tap SEL','turn SELECT -1','turn SELECT -1','tap SEL','expect bkmenu 0']
locks = [f'lock 3 1 {s} {p} 20' for p in ('cut','res','e1','e2','p1','i1','i3')
         for s in (1,65,129,193)]
for n in (25,26):
    seq = panel + pick + ['pat 3 1 256', 'notes 3 1 1 0 100 60','notes 3 1 193 0 100 64'] + locks[:n]
    intact = ['expect nsteps 3 2'] + ['expect '+line for line in locks[:n]]
    # Keep an unrelated undo available to check it survives a refused delete.
    seq += ['tap EDIT','turn K1 -3','expect bkcut 107','tap HOME','tap HOME','expect bkpage 1']
    seq += intact
    for route in (trash,menu_bin):
        seq += route
        if n == 25:
            seq += ['expect nsteps 3 0','expect lock 3 1 1 cut -1','tap HOME','tap REC','expect rec 0']
        seq += intact
    if n == 26:
        seq += ['tap HOME','tap REC','expect bkcut 110','expect rec 0']
    run(f'bin-locks-{n}', '\n'.join(seq))

# Fill all 80 pattern pages. Neither a kit row nor the notes of a whole
# track may be removed when there's no page for the second half of a take.
pool = panel + ['pat 1 1 128','hits 1 1 1 x'+'.'*63+'x']
for t,p in [(t,p) for t in range(2,5) for p in range(1,9)][:20]:
    pool += [f'pat {t} {p} 256']
    pool += [f'notes {t} {p} {s} 0 100 60' for s in ((1,65) if (t,p)==(4,4) else (1,65,129,193))]
pool += ['expect pagesfree 0','tap HOME','tapkey b0','tap SEQ','tap SEQ',
         'tapkey b0','expect bkbin 2','expect nsteps 1 2']
pool += trash + ['expect nsteps 1 2','expect pagesfree 0','tap HOME','tap HOME']
pool += menu_bin + ['expect nsteps 1 2','expect pagesfree 0','expect rec 0']
run('bin-pages-full','\n'.join(pool))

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
tap SEL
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
