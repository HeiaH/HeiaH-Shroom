#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Compare the call, the full response, and the next downbeat across live prints."""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

SETUP = (Path(__file__).resolve().parents[1] / 'scenarios' / 'shroom_melody.xy').read_text().split('row GROOVE')[0]


def render(host, variant, commit):
    bars = 2 << (variant // 3)
    # A tap runs the host for 40 + 40 ms. Keep both boundaries identical
    # in the control run to avoid changing the block in which PLAY arrives.
    def gesture(at):
        return 'tap SEL\n' if commit == at else 'wait 40\nwait 40\n'

    script = SETUP + 'row MELODY\n' + 'turn ALGO 1\n' * variant
    script += f'expect rhhear {21 + variant}\nwait 340\nprojdump before\n'
    script += gesture(0) + 'wait 400\nwav full.wav\ntap PLAY\nwait 400\n'
    for b in range(1, bars+1):
        script += gesture(b) + 'wait 1920\n'
    script += 'wavstop\ntap PLAY\nwait 460\nexpect wireon 0\n'
    if commit is None:
        script += 'tap HOME\nexpect rhhear 0\nprojdump after\n'
    else:
        script += f'expect spat1.5 2\nexpect plen5 {bars*16}\nexpect note 5 1 1 72\n'
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)
        (path/'run.xy').write_text(script)
        run = subprocess.run([host, 'run.xy', '.'], cwd=path, text=True, stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, env={**os.environ, 'LOOM_LOAD': '0', 'LOOM_WORK': '1'})
        if run.returncode:
            raise RuntimeError(run.stdout)
        if commit is None:
            assert (path/'before').read_bytes() == (path/'after').read_bytes(), 'Preview changed project'
        audio = (path/'full.wav').read_bytes()
        midi = (path/'midi_out.txt').read_text()
    events = [(int(t), int(n, 16), int(v, 16)) for t, n, v in
              re.findall(r'(\d+) ms: 94 (..) (..) -> USB', midi)]
    assert len(events) == bars*4+1 and any(audio[44:]), (variant, events)
    notes = [n for _, n, _ in events]
    assert notes[:4] == [72, 76, 76, 79] and notes[-1] == 72
    if variant % 3 == 0:
        assert notes[4:8] == notes[:4] and events[4][2] < events[0][2]
    elif variant % 3 == 1:
        assert notes[4:7] == [74, 77, 77] and notes[-2] == 79
    else:
        assert notes[4:8] == [79, 76, 76, 72]
        assert abs(events[4][0]-events[0][0]-2250) < 12
    return audio, events


def queued(host, accept):
    """Choose Lift in the middle of Echo's answer. SEL must respect NEXT BAR."""
    script = SETUP + """row MELODY
wait 500
wav check.wav
tap PLAY
wait 2240
turn ALGO 1
expect rhplay 21
expect rhhear 22
"""
    script += 'tap SEL\n' if accept else 'wait 40\nwait 40\n'
    script += 'wait 5800\nwavstop\ntap PLAY\nwait 450\nexpect wireon 0\n'
    script += f'expect spat1.5 {2 if accept else 1}\n'
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)
        (path/'run.xy').write_text(script)
        subprocess.run([host, 'run.xy', '.'], cwd=path, check=True, stdout=subprocess.DEVNULL,
                       env={**os.environ, 'LOOM_LOAD': '0', 'LOOM_WORK': '1'})
        pitches = [int(n, 16) for n in re.findall(r'ms: 94 (..) .. -> USB', (path/'midi_out.txt').read_text())]
        assert pitches[4:8] == [72, 76, 76, 79] and pitches[12:16] == [74, 77, 77, 79], pitches
        return (path/'check.wav').read_bytes()


if __name__ == '__main__':
    host = Path(sys.argv[1]).resolve()
    assert queued(host, False) == queued(host, True), 'SEL cut the audible answer short'
    for variant in range(9):
        audio, events = render(host, variant, None)
        for commit in (0, (2 << (variant // 3))-1):
            saved, midi = render(host, variant, commit)
            assert midi == events, (variant, commit, 'MIDI changed')
            assert saved == audio, (variant, commit, 'audio changed')
    print('MELODY: all nine phrases match on USB MIDI and audio before PLAY and after live commits.')
