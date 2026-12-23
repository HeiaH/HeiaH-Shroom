#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""0.4.64 m-card -> kit -> 0.4.64 m-card on an isolated FAT32 image."""
from pathlib import Path
import os, struct, subprocess, sys, tempfile, wave, zlib

root = Path(__file__).resolve().parents[2]
kit, classic = (Path(p).resolve() for p in sys.argv[1:])


def play(exe, lines):
    Path('run.xy').write_text(lines.strip()+'\n')
    log = subprocess.run([exe, 'run.xy', '.'], text=True, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, env={**os.environ, 'SHROOM_START':'1'})
    if log.returncode or 'FAIL' in log.stdout or 'LAYOUT' in log.stdout:
        sys.exit(log.stdout)
    return log.stdout


def slot():
    data = subprocess.check_output(['mcopy','-i','card.img','::/FM1/SHROOM/PROJ/S1K0','-'])
    assert data[4:12] == b'SHRM'+struct.pack('<I',200)
    assert zlib.crc32(data[4:]) == int.from_bytes(data[:4],'little')
    return data


with tempfile.TemporaryDirectory() as folder:
    os.chdir(folder)
    subprocess.run([sys.executable,root/'tests/card/make_image.py','card.img'],check=True)
    mount = 'sd card.img\ncardin\nwait 500\n'
    play(classic, mount+'''projnew
bpm 111
wait 200
hits 2 1 1 x...x...x...x...
projsave 1
wait 1000
storesave old.bin''')
    before = slot()
    boot = '''sd card.img
storeload old.bin
reboot
wait 800
expect sd_present 1
expect nsteps 2 4
expect bktempo 1110
turn K4 1
press HOME
tapkey w1
release HOME
turn K4 1
tap HOME
expect bkdegree 1
expect bkband 2
'''
    play(kit, boot+'''wait 6100
expect dirty 1
storesave unsaved.bin''')
    assert slot() == before
    print('PASS 0.4.64 m-card storage loaded, no automatic write to S1K0')
    play(kit, boot+'''tap SAVE
wait 5000
expect dirty 0
storesave saved.bin
reboot
wait 800
expect sd_present 1
expect bkband 2
expect bkdegree 1
expect nsteps 2 4
projdump via-kit''')
    assert slot() != before
    # Start with a blank internal store. The card alone must reproduce the song.
    play(kit,mount+'''projload 1
expect bkband 2
expect bkdegree 1
expect nsteps 2 4
expect bktempo 1110''')
    print('PASS SAVE, SHRM/200+CRC, reboot and reload from card alone')
    play(classic,'''sd card.img
storeload saved.bin
reboot
wait 800
expect sd_present 1
expect hbtrack 2
expect nsteps 2 4
projdump via-064''')
    assert Path('via-kit').read_bytes() == Path('via-064').read_bytes()
    print('PASS project dump identical in 0.4.64 m-card and Baukasten')
    play(kit,'''storeload saved.bin
reboot
wait 800
expect sd_present 0
expect bkdegree 1
expect bkband 2
expect nsteps 2 4''')
    print('PASS no card, internal project still loads')
    factory = (root/'tests/card/factory.xy').read_text().split('wavstop')[0]+'wavstop\n'
    play(kit, factory.replace('build/gen/card.img','card.img').replace('spin ALGO 2',
              'press HOME\ntapkey b2\nrelease HOME'))
    with wave.open('card_factory.wav') as wav:
        samples = wav.readframes(wav.getnframes())
        assert wav.getsampwidth() == 2 and max(memoryview(samples).cast('h')) > 100
    print('PASS FACTORY piano on T3, 23662 frames, audible WAV')
