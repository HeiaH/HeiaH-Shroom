#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""SAVE/SEL on a fresh FAT32 image. Pass a MYCEL card host. Requires mtools.
All writes go to a temporary directory, never to a physical card.
"""
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import zlib

host = Path(sys.argv[1]).resolve()


def play(name, script):
    steps = Path(name + '.xy')
    steps.write_text(script.strip() + '\n')
    p = subprocess.run([host, steps, '.'], text=True, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, env={**os.environ, 'SHROOM_START': '1'})
    if p.returncode or 'FAIL' in p.stdout or 'LAYOUT' in p.stdout:
        raise SystemExit(f'{name}\n{p.stdout}')
    print(f'{name}: {p.stdout.count("  ok ")} checks OK')


def slot(n):
    path = f'::/FM1/MYCEL/PROJ/S{n}K0'
    data = subprocess.check_output(['mcopy', '-i', 'card.img', path, '-'])
    crc, magic, version = struct.unpack_from('<I4sI', data)
    assert magic == b'MYCL' and version == 200 and zlib.crc32(data[4:]) == crc
    return data


with tempfile.TemporaryDirectory() as work:
    os.chdir(work)
    with open('card.img', 'wb') as f:
        f.truncate(64 << 20)
    subprocess.run(['mformat', '-i', 'card.img', '-F', '-v', 'MYCELTEST', '::'], check=True)
    subprocess.run(['mmd', '-i', 'card.img', '::/FM1'], check=True)
    fresh = 'sd card.img\ncardin\nwait 1500\nexpect sd_present 1\n'
    play('save-twice', fresh + '''tap SEL
turn K1 2
expect dirty 1
storesave before
tap SAVE
tap SAVE
wait 6100
expect dirty 1
expect bkpage 5
storesave after''')
    assert Path('before').read_bytes() == Path('after').read_bytes()
    assert b'S1K0' not in subprocess.check_output(['mdir', '-b', '-i', 'card.img', '::/FM1/MYCEL/PROJ'])
    play('confirm', fresh + '''tap SEL
turn K1 2
tap SAVE
tap SEL
wait 5000
expect openslot 1
expect dirty 0
expect bktempo 1220
tap HOME
turn K1 2
tap SAVE
tapkey w1
expect bkmenu 2
tap SEL
wait 5000
expect openslot 2
expect dirty 0
expect bktempo 1240
storesave internal''')
    first, second = slot(1), slot(2)
    play('cancel', '''sd card.img
storeload internal
reboot
wait 1500
expect sd_present 1
expect openslot 2
tap SEL
turn K1 2
tap SAVE
tapkey w0
turn SELECT 1
tap SEL
expect ask 1
tap SAVE
expect ask 1
tap HOME
wait 5100
expect ask 0
expect openslot 2
expect dirty 1''')
    assert first == slot(1) and second == slot(2)
    play('without-card', '''storeload internal
reboot
wait 800
expect sd_present 0
expect openslot 2
expect bktempo 1240
tap SEL
turn K1 2
storesave offline-before
tap SAVE
tapkey w0
turn SELECT 1
tap SEL
expect ask 0
expect dirty 1
expect openslot 2
storesave offline-after''')
    assert Path('offline-before').read_bytes() == Path('offline-after').read_bytes()
    # No medium: a forced failure while writing internal flash must clear
    # the target. A subsequent SEL cannot bypass the occupied-slot prompt.
    play('failed-internal', (Path(__file__).resolve().parent/'save_failed.xy').read_text()
         .replace('flash_fail 0', 'expect openslot 0\nflash_fail 0'))
    # Fresh simulated flash, corresponding to booting another firmware slot.
    play('reopen', fresh + '''expect openslot 2
expect bktempo 1240
tap SAVE
tapkey w0
tap SEL
wait 500
expect openslot 1
expect bktempo 1220''')
    print('PASS explicit SAVE/SEL, two MYCL projects, no writes on cancel or absent card, clean re-open')
