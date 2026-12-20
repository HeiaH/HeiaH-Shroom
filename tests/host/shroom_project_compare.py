#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Compare groove projects across two Standard host builds.

Run with python3 tests/host/shroom_project_compare.py OLD_HOST NEW_HOST.
Both hosts must support the same RHYTHM gestures. Use builds with identical
host compiler and settings. Only the old host creates the source projects.
"""
import argparse
import os
import subprocess
import tempfile
from pathlib import Path

from shroom_groove import BASS, BPM, MODES, scenario


def run(directory, host, commands):
    (directory / 'run.xy').write_text(commands)
    # Fix the block load as in the demo renderer. LOOM_WORK=1 also makes
    # plat_cycles() return zero for individual voices. Otherwise scheduling
    # jitter can change the voice budget even on a repeat of the same host.
    # This is a content check, not a CPU-load or dropout benchmark.
    result = subprocess.run([host.resolve(), 'run.xy', '.'], cwd=directory,
                            env={**os.environ, 'LOOM_LOAD': '0', 'LOOM_WORK': '1'}, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if result.returncode:
        raise RuntimeError(f'{host}: {result.stdout}')


def compare(directory, old, new, beat, mode):
    setup, marker, _ = scenario(beat, mode).partition('usbwav mix.wav')
    if not marker:
        raise ValueError('Missing playback marker in demo scenario')
    run(directory, old, setup + 'projsave 1 Groove\nstoresave source.bin\n')
    label = f'{beat + 1}-{MODES[mode]}'
    for name, host in [('old', old), ('new', new)]:
        run(directory, host, f"""wait 380
storeload source.bin
projload 1
wait 400
expect pat2 2
projdump {name}.project
wav {name}.wav
tap PLAY
expect playing 1
wait {8 * 60000 // BPM + 120}
tap PLAY
wait 500
wavstop
expect wireon 0
projsave 1 Groove
storesave {name}.bin
""")
    for kind in ('project', 'wav', 'bin'):
        before = (directory / f'old.{kind}').read_bytes()
        after = (directory / f'new.{kind}').read_bytes()
        if not before or after != before:
            raise AssertionError(f'{label}: {kind} mismatch')
        if kind == 'wav' and not any(before[44:]):
            raise AssertionError(f'{label}: silent render')
    print(f'{label}: project, audio and re-save identical')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('old', type=Path)
    parser.add_argument('new', type=Path)
    args = parser.parse_args()
    for beat in range(len(BASS)):
        for mode in range(len(MODES)):
            with tempfile.TemporaryDirectory() as folder:
                compare(Path(folder), args.old, args.new, beat, mode)


if __name__ == '__main__':
    main()
