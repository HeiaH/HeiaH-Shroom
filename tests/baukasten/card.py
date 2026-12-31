#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""MYCEL beside classic SHROOM on one card (docs/MYCEL.md), on an isolated FAT32 image: each firmware installed over the
other keeps its own projects, by Slots (a clean install: the flash's projects gone) and from the browser (the flash kept).
  tests/baukasten/card.py MYCEL_CARD_HOST CLASSIC_CARD_HOST     (the classic one: a published SHROOM, 0.4.64 on)"""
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


def slot(folder, n):
    data = subprocess.check_output(['mcopy','-i','card.img',f'::/FM1/{folder}/PROJ/S{n}K0','-'])
    magic = b'MYCL' if folder == 'MYCEL' else b'SHRM'
    assert data[4:8] in (magic, b'SHRM') and data[8:12] == struct.pack('<I',200)
    assert zlib.crc32(data[4:]) == int.from_bytes(data[:4],'little')
    return data


def shroom():
    return [slot('SHROOM',n) for n in (1,2)]


with tempfile.TemporaryDirectory() as folder:
    os.chdir(folder)
    subprocess.run([sys.executable,root/'tests/card/make_image.py','card.img'],check=True)
    clean = 'sd card.img\ncardin\nwait 1500\n'
    play(classic, clean+'''projnew
bpm 111
wait 200
hits 4 1 1 x...x...x...x...
projsave 1
wait 1000
bpm 112
wait 200
projsave 2
wait 1000
projload 1
wait 500
storesave shroom.bin''')
    before = shroom()
    # From the browser: SHROOM's open project is still in the flash.
    over = lambda store: f'sd card.img\nstoreload {store}\nreboot\nwait 1500\nexpect sd_present 1\n'
    play(kit, over('shroom.bin')+'''expect bktempo 1110
expect nsteps 4 4
turn K4 1
press HOME
tapkey w1
release HOME
turn SELECT 1
tap SEL
tap HOME
tap HOME
expect bkdegree 1
expect bkband 2
tap SAVE
expect bkpage 5
tap SAVE
wait 6100
expect dirty 1''')
    assert slot('MYCEL',1)[4:] == before[0][4:] and shroom() == before
    print('PASS first start opens a copy of SHROOM\'s project, even two SAVE taps do not write')
    play(kit, over('shroom.bin')+'''bpm 130
turn K4 1
press HOME
tapkey w1
release HOME
turn SELECT 1
tap SEL
tap HOME
tap HOME
tap SAVE
expect dirty 1
tap SEL
wait 5000
expect dirty 0
storesave mycel.bin
reboot
wait 1500
expect bktempo 1300
expect bkband 2
expect bkdegree 1
expect nsteps 4 4''')
    assert slot('MYCEL',1)[4:8] == b'MYCL' and shroom() == before
    print('PASS SAVE goes to /FM1/MYCEL alone')
    play(classic, over('mycel.bin')+'''expect tempo 111
expect nsteps 4 4
expect hbtrack 0
bpm 115
wait 200
projsave 1
wait 1500
projload 2
wait 500
expect tempo 112
projload 1
wait 500
storesave shroom.bin''')
    mine, after = slot('MYCEL',1), shroom()
    assert after[0] != before[0] and mine[4:8] == b'MYCL'
    print('PASS back to SHROOM from the browser: its own projects, MYCEL\'s not written over them')
    for store in ('shroom.bin', None):
        play(kit, (over(store) if store else clean)+'expect bktempo 1300\nexpect bkband 2\nexpect nsteps 4 4\nprojload 2\nwait 500\nexpect bktempo 1120\nprojload 1\nwait 500\nexpect bktempo 1300')
        now = slot('MYCEL',1)             # (opening a project counts it as the last one: bytes 40 on, and the CRC)
        assert now[4:40]+now[44:] == mine[4:40]+mine[44:] and shroom() == after
    play(classic, clean+'expect tempo 115')
    print('PASS back to MYCEL, from the browser and by Slots, then SHROOM by Slots')
    play(kit,'''storeload mycel.bin
reboot
wait 800
expect sd_present 0
expect bkdegree 1
expect bkband 2
expect nsteps 4 4
expect openslot 1
storesave offline-before.bin
turn K4 1
turn K1 2
expect dirty 1
tap SAVE
tapkey w1
expect bkmenu 2
turn SELECT 1
tap SEL
expect ask 0
expect dirty 1
expect openslot 1
storesave offline-after.bin''')
    assert Path('offline-before.bin').read_bytes() == Path('offline-after.bin').read_bytes()
    print('PASS no card, internal project still loads, unavailable slot cannot be overwritten')
    factory = (root/'tests/card/factory.xy').read_text().split('wavstop')[0]+'wavstop\n'
    play(kit, factory.replace('build/gen/card.img','card.img').replace('cardcheck','cardin').replace('spin ALGO 2',
              'press HOME\ntapkey b2\nrelease HOME').replace('cardin\n','cardin\nprojnew\n'))
    with wave.open('card_factory.wav') as wav:
        samples = wav.readframes(wav.getnframes())
        assert wav.getsampwidth() == 2 and max(memoryview(samples).cast('h')) > 100
    assert b'FACTORY' not in subprocess.check_output(['mdir','-b','-i','card.img','::/FM1/MYCEL'])
    print('PASS factory piano on T3 from /FM1/SHROOM/FACTORY, audible WAV')
