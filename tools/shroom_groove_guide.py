# SPDX-License-Identifier: MPL-2.0
"""Capture the actual workshop detour, controls, MIDI onsets and loop audio."""
import base64
import json
import os
import re
import subprocess
import tempfile
from pathlib import Path


def capture(root, host, images, embed):
    scenarios = root / "tests/scenarios"
    workshop = (scenarios / "shroom_workshop.xy").read_text()
    demo = (scenarios / "shroom_groove.xy").read_text()
    assert "shot lead.png" in workshop and "row RHYTHM" in demo
    course = workshop.split("shot lead.png")[0] + """tap SEL
row RHYTHM
turn SELECT 1
expect rhhear 15
wait 400
shot course.png
tap PLAY
wait 540
turn ALGO 1
expect rhplay 15
wait 340
shot coursenext.png
wait 1450
expect rhplay 16
turn ALGO 1
wait 2100
expect rhplay 17
shot courseanswer.png
tap HOME
expect rhhear 0
tap PLAY
wait 340
expect wireon 0
expect pat2 1
tap GLO
turn ALGO -1
turn K4 -35
wait 700
tap HOME
expect page Arrange
"""
    source = """wait 380
projnew
turn ALGO 2
expect trk 3
preset 3 dusty_pad knit
knob 3 vmode poly
tap ARP
turn K1 2
wait 1200
expect grip 3
shot auto.png
turn K4 1
wait 420
shot scale.png
turn K4 1
wait 420
shot fixed.png
turn K1 -1
turn SELECT 3
expect page Hold
turn K2 1
wait 900
shot arpkeys.png
"""
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)

        def run(commands):
            (folder / "demo.xy").write_text(commands)
            result = subprocess.run([host.resolve(), "demo.xy", "."], cwd=folder,
                                    env={**os.environ, "LOOM_LOAD": "0", "LOOM_WORK": "1"},
                                    text=True, stderr=subprocess.STDOUT, stdout=subprocess.PIPE)
            if result.returncode:
                raise RuntimeError(result.stdout)
            for path in folder.glob("*.png"):
                images["group/" + path.stem] = embed(path)
                path.unlink()

        run(course)
        run(source)
        variants = []
        for i, name in enumerate(("kick", "space", "answer")):
            run(demo.split("row RHYTHM")[0] + "row GROOVE\n" + "turn ALGO 1\n" * i
                + f"expect rhhear {15+i}\nwait 400\nshot {name}.png\n"
                + "wav loop.wav\ntap PLAY\nwait 8090\nwavstop\ntap PLAY\nwait 500\nexpect wireon 0\n"
                + "tap SEL\nwait 220\nexpect pat2 2\nshot copy.png\n"
                + "press HOME\ntap REC\nrelease HOME\nexpect pat2 1\nwait 140\nshot undo.png\n")
            midi = (folder / "midi_out.txt").read_text()
            events = [(int(t), int(ch), int(key, 16)) for t, ch, key in
                      re.findall(r"(\d+) ms: 9([0-7]) (..) .. -> USB", midi)]
            first = next(t for t, ch, key in events if ch == 0 and key == 36)
            # Second pass, at 120 BPM. The grid and the audio share a downbeat.
            rows = [set() for _ in range(6)]
            for t, ch, key in events:
                step = round((t-first)/125)-32
                if 0 <= step < 32 and (ch or key == 36):
                    rows[ch].add(step)
            assert all(rows) and max(rows[4]) < 16 <= min(rows[5])
            # Four seconds. Leave headroom for the attack and the next loop.
            audio = subprocess.check_output(["ffmpeg", "-v", "error", "-i", str(folder / "loop.wav"),
                "-af", "silenceremove=start_periods=1:start_threshold=-52dB:detection=peak:window=0,"
                       "atrim=start_sample=176400:end_sample=352800,volume=15dB",
                "-ar", "44100", "-f", "flac", "-"])
            variants.append(dict(audio=base64.b64encode(audio).decode(), rows=[sorted(r) for r in rows]))
        return json.dumps(variants, separators=(",", ":"))
