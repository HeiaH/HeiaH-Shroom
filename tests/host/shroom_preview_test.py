#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Compare the three live previews with SEL copies on both SHROOM demo beats.

Run with python3 tests/host/shroom_preview_test.py app/build/host/loom_host
or pass the m-card host. All writes go to a temporary directory.
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from shroom_groove import BASS, BPM, MODES, scenario


def play(host, path, beat, variant, preview):
    mode = 15 + variant
    setup, marker, _ = scenario(beat, variant).partition(f'expect rhythm {mode}\n')
    if not marker:
        raise ValueError('Missing RHYTHM selection in demo')
    path.mkdir()
    script = path / 'listen.xy'
    # Stop between the last step and the next downbeat (allow for the PLAY tap).
    wait_ms = 8 * 60000 // BPM - 130
    script.write_text(setup + marker + 'projdump before\n'
                      + (f'expect rhhear {mode}\n' if preview else 'tap SEL\n')
                      + f'wait 450\nexpect pat2 {1 if preview else 2}\n'
                      + f'tap PLAY\nwait {wait_ms}\ntap PLAY\nwait 450\nexpect wireon 0\n'
                      + ('tap HOME\nexpect rhhear 0\nexpect pat2 1\nprojdump after\n'
                         if preview else 'expect pat2 2\n'))
    result = subprocess.run([host, script, path], cwd=path, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if result.returncode:
        raise RuntimeError(result.stdout)
    if preview and (path / 'before').read_bytes() != (path / 'after').read_bytes():
        raise AssertionError(f'{path.name}: preview changed project data')

    midi = (path / 'midi_out.txt').read_text()
    events = [(int(t), status, int(note, 16), int(vel, 16)) for t, status, note, vel
              in re.findall(r'(\d+) ms: ([89]1) (..) (..) -> USB', midi)]
    if not events:
        raise AssertionError(f'{path.name}: T2 silent')
    kick = re.search(r'(\d+) ms: 90 24 .. -> USB', midi)
    if not kick:
        raise AssertionError(f'{path.name}: missing downbeat on T1')
    first = int(kick[1])
    events = [(t - first, *msg) for t, *msg in events]
    hits = [i + bar * 16 for bar in range(2) for i in BASS[beat][variant]]
    want = [(step, (45, 52)[i % 2]) for i, step in enumerate(hits)]
    actual = [(round(t * BPM / 15000) + 1, key) for t, status, key, _ in events if status == '91']
    if actual != want:
        raise AssertionError(f'{path.name}: {actual} != {want}')
    return events


def main(host):
    with tempfile.TemporaryDirectory() as tmp:
        for beat in range(len(BASS)):
            for i, name in enumerate(MODES):
                label = f'{beat + 1}-{name}'
                heard = play(host, Path(tmp) / (label + '-hear'), beat, i, True)
                saved = play(host, Path(tmp) / (label + '-copy'), beat, i, False)
                if len(heard) != len(saved) or any(a[1:] != b[1:] or abs(a[0] - b[0]) > 6
                                                   for a, b in zip(heard, saved)):
                    raise AssertionError(f'{label}: MIDI mismatch {heard} vs {saved}')
                print(f'{label}: project unchanged, {len(heard)} matching T2 events')


if __name__ == '__main__':
    main(Path(sys.argv[1]).resolve())
