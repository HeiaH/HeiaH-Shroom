#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""tools/fm1_lab.py without an FM-1: what the comparison must notice and must let pass, and the FM-1's side against
stand-ins for its MIDI and its audio input.   python3 tests/geraet/test_lab.py app/build/host/mycel-card_host"""
import contextlib
import io
import json
import shutil
import sys
import tempfile
import types
import wave
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import fm1_lab as L  # noqa: E402

HERE = Path(__file__).parent


def lab(*args):
    text = io.StringIO()
    with contextlib.redirect_stdout(text):
        rc = L.main([str(a) for a in args])
    return rc, text.getvalue()


def changed(src, dst, fn):
    """src's run again as dst, its sound through fn"""
    shutil.copytree(src, dst)
    x = L.read_wav(src / "audio.wav").astype(float) * 32768
    with wave.open(str(dst / "audio.wav"), "wb") as w:
        w.setnchannels(x.shape[1])
        w.setsampwidth(2)
        w.setframerate(L.RATE)
        w.writeframes(np.clip(np.round(fn(x)), -32768, 32767).astype("<i2").tobytes())
    return dst


def refused(text, folder):
    p = folder / "bad.xy"
    p.write_text(text)
    try:
        L.load_scenario(p)
    except SystemExit:
        return True
    return False


def late(x):                                        # the recording began 1.23 s earlier, with a little noise
    x = np.vstack([np.zeros((int(1.23 * L.RATE), x.shape[1])), x])
    return x + np.random.default_rng(1).normal(0, 0.5, x.shape)


def louder(x):
    x[:, 5] *= 2
    return x


def gone(x):
    x[:, 4] = 0
    return x


def duller(x):                                      # each sample averaged with the seven before it: the highs gone
    x[:, 4] = np.convolve(x[:, 4], np.ones(8) / 8)[: len(x)]
    return x


def slower(x):
    x[:, 6] = np.roll(x[:, 6], int(0.1 * L.RATE))
    return x


def restless(x):                                    # what a drum differs by from hit to hit, on one track
    x[:, 5] *= 1.3
    return x


def comparing(a, t):
    rc, text = lab("compare", a, changed(a, t / "late", late))
    assert rc == 0, text
    for fn, row, word in ((louder, "track 4", "level_db"), (gone, "track 3", "silent now"),
                          (duller, "track 3", "band_db"), (slower, "track 5", "start_ms")):
        rc, text = lab("compare", a, changed(a, t / fn.__name__, fn))
        line = next(ln for ln in text.splitlines() if ln.startswith(f"| {row} "))
        assert rc == 1 and word in line, text
    # a track that differs from itself may differ as much again after a change, the others may not
    again = changed(a, t / "restless", restless)
    rc, text = lab("compare", a, again)
    assert rc == 1, text
    rc, text = lab("compare", a, again, "--again", again)
    assert rc == 0, text
    rc, text = lab("compare", a, t / "gone", "--again", again)
    assert rc == 1, text


def pictures(host, t):
    a = t / "pages"
    lab("run", HERE / "anzeige.xy", a, "--host", host)
    rc, text = lab("compare", a, a)
    assert rc == 0, text
    shutil.copytree(a, t / "page")                  # a picture of another page
    shutil.copy(a / "sound.png", t / "page/uebersicht.png")
    rc, text = lab("compare", a, t / "page")
    assert rc == 1 and "LOOK AT IT" in text, text


def device(t):
    """what is sent and recorded, on a build without the mirror"""
    sent, streams = [], []

    class FM1:
        name = "stand-in"

        def __init__(self, port):
            pass

        def run(self, args):
            sent.append(args)

    class Stream:
        def __init__(self, callback, channels, **kw):
            self.cb, self.ch = callback, channels
            streams.append(self)

        def start(self):
            self.cb(b"\1\0" * self.ch * 441, 441, None, types.SimpleNamespace(input_overflow=False))

        def stop(self):
            pass

        close = stop

    sys.modules["fm1_remote"] = types.SimpleNamespace(FM1=FM1)
    sys.modules["sounddevice"] = types.SimpleNamespace(
        query_devices=lambda: [{"name": "Mic", "max_input_channels": 1},
                               {"name": "LOOM-8 SD FM-1", "max_input_channels": 10}], RawInputStream=Stream)
    L.grab_screen = lambda port, path: False
    rc, text = lab("run", HERE / "anzeige.xy", t / "dev", "--skip-tutorial")
    run = json.loads((t / "dev/run.json").read_text())
    assert rc == 0 and run["shots"] == [] and "sound" in run["shots_skipped"] and "no pictures" in text, text
    assert sent[:4] == [["press", b] for b in ("OCT-", "OCT+", "GLO", "EDIT")] and sent[5] == ["release-all"]
    assert ["tap", "EDIT"] in sent and sent[-1] == ["release-all"] and len(streams) == 1
    assert L.read_wav(t / "dev/audio.wav").shape == (441, 10)


def main():
    t = Path(tempfile.mkdtemp(prefix="fm1-lab-"))
    lab("run", HERE / "klang.xy", t / "a", "--host", Path(sys.argv[1]).resolve())
    comparing(t / "a", t)
    pictures(Path(sys.argv[1]).resolve(), t)
    for bad in ("tap SAVE", "press SAVE", "reboot", "key 27 down", "tapkey -1", "shot ../x"):
        assert refused(bad + "\n", t), bad
    device(t)
    print("ok", t)


if __name__ == "__main__":
    main()
