#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Two-bar listening test using the real host, including its rhythm picker and USB stems."""
import argparse
import array
import base64
import json
import sys
import wave
import subprocess
from pathlib import Path

BPM = 100
KICKS = ((1, 4, 7, 10, 15), (1, 5, 9, 13))
# Independent expectations for T2. Check the printed pattern, not a copy of rh_pair.
BASS = (((1, 4, 7, 10, 15), (1, 10), (1, 3, 9, 12)),
        ((1, 5, 9, 13), (1, 9), (1, 3, 7, 11, 15)))
MODES = ('Kick', 'Space', 'Answer')


def picker(prev, new):
    moves = (new - prev + 9) % 18 - 9
    return ['tap SEL', 'row RHYTHM'] + ['turn ALGO ' + ('1' if moves > 0 else '-1')] * abs(moves) + [
        f'expect rhythm {new}', 'tap SEL', 'wait 450']


def scenario(beat, mode):
    # The kick and snare may share a step. Use the white keys to add layers.
    cmds = ['wait 450', 'projnew', 'master 4096', f'bpm {BPM}', 'track 1', 'tap SEQ', 'wait 450']
    for step in KICKS[beat]:
        cmds.append(f'step 1 1 {step} 1 110')
    snare, hats = (5, 13), (3, 7, 11, 15)
    for key, hits in [(1, snare), (2, hats)]:
        cmds.append(f'tapkey b{key}')
        cmds += [f'tapkey w{i-1}' for i in hits]
    for i in range(1, 17):
        bits = int(i in KICKS[beat]) + 2 * (i in snare) + 4 * (i in hats)
        cmds.append(f'expect smask 1 {i} {bits}')
    cmds += ['preset 2 round_sub knit', 'param 2 oct 2', 'knob 2 level 105',
             'notes 2 1 1 2 110 A2', 'notes 2 1 9 1.5 99 E3', 'track 2']
    cmds += picker(1, 15 + mode)
    hits = BASS[beat][mode]
    cmds += ['expect pat2 2', f'expect nsteps 2 {2 * len(hits)}']
    for i, step in enumerate(hits + tuple(x + 16 for x in hits)):
        cmds.append(f'expect note 2 2 {step} {45 if i % 2 == 0 else 52}')
    # Undo and redo select the old/new pattern without overwriting the original.
    cmds += ['press HOME', 'tap REC', 'release HOME', 'expect pat2 1',
             'expect nsteps 2 2', 'press HOME', 'tap PLAY', 'release HOME',
             'expect pat2 2', 'expect note 2 1 9 52', 'expect playing 0']
    cmds += ['track 3', 'preset 3 house_stab knit', 'knob 3 level 80',
             'notes 3 1 1 2.5 84 A3 C4 E4 G4', 'notes 3 1 9 2 78 G3 B3 D4 E4']
    cmds += picker(15 + mode, 5)
    cmds += ['expect spat1.3 2', 'expect nsteps 3 5', 'expect noteat 3 2 5 2 60',
             'expect note 3 2 9 55', 'expect note 3 2 15 57', 'expect note 3 2 23 55',
             'expect note 3 2 29 57', 'track 5', 'preset 5 dusty_pad knit', 'knob 5 level 82',
             'pat 5 1 32', 'notes 5 1 1 1.5 98 A4', 'notes 5 1 5 1.5 92 C5',
             'notes 5 1 9 1.5 89 E5', 'notes 5 1 13 2 95 C5', 'notes 5 1 25 2 99 G4']
    cmds += picker(5, 18)
    cmds += ['expect spat1.5 2', 'expect nsteps 5 8', 'expect note 5 2 3 71',
             'expect note 5 2 7 74', 'expect note 5 2 11 74', 'expect note 5 2 15 0',
             'expect note 5 1 3 0', 'track 6', 'preset 6 glass_bell rayon', 'knob 6 level 70',
             'tap ARP', 'turn K1 1', 'turn K2 -20', 'turn K2 4', 'turn SELECT 3',
             'expect page Hold', 'turn K3 7', 'expect arprhythm 7', 'pat 6 1 32',
             'notes 6 1 1 32 89 A4 C5 E5 G5', 'wait 600', 'usbwav mix.wav',
             'tap PLAY', 'expect playing 1', 'wait 9900', 'usbwavstop', 'tap PLAY',
             'expect playing 0', 'expect tkmiss 0']
    return '\n'.join(cmds) + '\n'


def stems(path):
    # USB channels 1/2 are the stereo master, 3..10 are T1..T8. Align to
    # the kick because PLAY may land a render block after usbwav starts.
    with wave.open(str(path)) as wav:
        if (wav.getframerate(), wav.getnchannels(), wav.getsampwidth()) != (44100, 10, 2):
            raise ValueError('Expected 10-channel, 44.1 kHz, 16-bit USB audio')
        data = array.array('h', wav.readframes(wav.getnframes()))
    if sys.byteorder != 'little':
        data.byteswap()
    start = next(i for i, v in enumerate(data[2::10]) if abs(v) > 5)
    n = 44100 * 8 * 60 // BPM
    if start > 512 or len(data) < (start + 2*n)*10:
        raise ValueError(f'{path}: missing downbeat or short loop')
    for track in range(1, 9):
        pcm = data[(start+n)*10+1+track:(start+2*n)*10:10]
        if track in (4, 7, 8):
            if any(pcm):
                raise ValueError(f'{path}: unexpected T{track}')
        elif max(pcm) < 100 or len(pcm) != n:
            raise ValueError(f'{path}: missing T{track}')
        else:
            yield track, pcm


def encode(pcm):
    # FLAC preserves the exact number of samples at the loop point.
    if sys.byteorder != 'little':
        pcm.byteswap()
    result = subprocess.run(['ffmpeg', '-v', 'error', '-f', 's16le', '-ar', '44100', '-ac', '1',
                             '-i', '-', '-f', 'flac', '-'], input=pcm.tobytes(), stdout=subprocess.PIPE, check=True)
    return base64.b64encode(result.stdout).decode('ascii')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('host', type=Path)
    parser.add_argument('out', type=Path)
    parser.add_argument('--html', type=Path, help='also build a self-contained Chrome listening test (needs ffmpeg)')
    args = parser.parse_args()
    audio = {}
    for beat in range(len(KICKS)):
        for mode, name in enumerate(MODES):
            out = args.out.resolve() / f'{beat}-{name}'
            out.mkdir(parents=True, exist_ok=True)
            (out / 'loop.xy').write_text(scenario(beat, mode))
            subprocess.run([args.host.resolve(), 'loop.xy', '.'], cwd=out, check=True)
            for track, pcm in stems(out / 'mix.wav'):
                if not args.html:
                    continue
                # Freeze every non-bass part across A/B comparisons.
                if track == 2:
                    audio[f'b{beat}{mode}'] = encode(pcm)
                elif mode == 2 and (track == 1 or beat == 0):
                    audio[f'd{beat}' if track == 1 else f't{track}'] = encode(pcm)
    if args.html:
        tpl = Path(__file__).with_suffix('.html').read_text(encoding='utf-8')
        payload = dict(audio=audio, kicks=KICKS, bass=BASS, bpm=BPM, modes=MODES)
        args.html.write_text(tpl.replace('/*DATA*/null', json.dumps(payload)), encoding='utf-8')


if __name__ == '__main__':
    main()
