#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""The same key presses on an attached FM-1 and in the simulator, and what came out of each compared: the sound (USB
audio: the master on channels 1 and 2, the eight tracks on 3..10) and the screen (docs/GERAETETEST.md, in German).

  tools/fm1_lab.py check                             the FM-1's MIDI port, its USB audio input, M-Flasher: read only
  tools/fm1_lab.py run SCENARIO OUT                  on the FM-1  -> OUT/audio.wav, OUT/NAME.png, OUT/run.json
  tools/fm1_lab.py run SCENARIO OUT --host NAME_host the same in the simulator (./build.sh --mycel --card --host)
  tools/fm1_lab.py compare BEFORE AFTER [--again BEFORE2] [--report FILE.md]
                                                     exit 1 when they differ more than the limits. BEFORE2: the same
                                                     firmware a second time, so how much the FM-1 differs from itself
  tools/fm1_lab.py flash PACKAGE.fwsc --backup-dir DIR --yes   M-Flasher's backup, the install, the check after it

Options of check, run and flash: --port NAME (MIDI), --audio NAME (the input), --flasher PATH. run on an FM-1 with
MYCEL 0.2 or later: --skip-tutorial, OCT- OCT+ GLO EDIT together before the recording starts.

A scenario is the simulator's script language (base/host/plat_host.c), only: wait press release tap key tapkey turn
master shot. SAVE is refused (a scenario must not touch the player's songs) unless --allow-save. Pictures from the
FM-1 need a test build (./build.sh --mycel --card --dev), its other builds record the sound and skip them.
Needs numpy to compare; mido, python-rtmidi and sounddevice for the FM-1."""
import argparse
import json
import math
import re
import shutil
import struct
import subprocess
import sys
import time
import wave
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "base/tools"))
RATE, CHANNELS = 44100, 10
NAMES = ["master L", "master R"] + [f"track {i}" for i in range(1, 9)]
AUDIO_RE = re.compile(r"loom|shroom|mycel|fm-?1", re.I)
FLASHERS = ["/Applications/M-Flasher.app/Contents/MacOS/M-Flasher", "m-flasher"]
WHITE = [0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26]          # F3 is key 0
BLACK = [k for k in range(27) if k not in WHITE]
BUTTONS = "FX SEL ENV LFO EDIT GLO HOME SAVE ARP SEQ PLAY REC OCT- OCT+".split()
ENCODERS = "SELECT ALGO PRESET K1 K2 K3 K4".split()
ARGS = {"wait": 1, "press": 1, "release": 1, "tap": 1, "key": 2, "tapkey": 1, "turn": 2, "master": 1, "shot": 1}
# the limits: level in dB, spectrum in dB (the mean over the bands that sound, and the worst
# of them), the start in ms, the screen's pixels in %
LIMITS = {"level_db": 1.5, "spectrum_db": 3.0, "band_db": 8.0, "start_ms": 40.0, "screen_pct": 1.0}
SILENT_DB = -70.0


def key_number(s):
    n = WHITE[int(s[1:])] if s[0] == "w" else BLACK[int(s[1:])] if s[0] == "b" else int(s)
    if not 0 <= n <= 26:
        raise ValueError(s)
    return n


def load_scenario(path, allow_save=False):
    """[[command, argument ...]], checked before anything is sent"""
    out = []
    for no, line in enumerate(Path(path).read_text().splitlines(), 1):
        w = line.split("#")[0].split()
        if not w:
            continue
        try:
            if len(w) - 1 != ARGS[w[0]]:
                raise ValueError(line)
            if w[0] in ("press", "release", "tap") and w[1] not in BUTTONS:
                raise ValueError(w[1])
            if w[0] in ("press", "tap") and w[1] == "SAVE" and not allow_save:
                raise SystemExit(f"{path}:{no}: SAVE could overwrite a song (--allow-save)")
            if w[0] in ("key", "tapkey"):
                key_number(w[1])
            if w[0] == "key" and w[2] not in ("down", "up"):
                raise ValueError(w[2])
            if w[0] == "turn":
                ENCODERS.index(w[1]), int(w[2])
            if w[0] in ("wait", "master") and int(w[1]) < 0:
                raise ValueError(w[1])
            if w[0] == "shot" and not re.fullmatch(r"[\w-]+", w[1]):
                raise ValueError(w[1])
        except (KeyError, ValueError, IndexError):
            raise SystemExit(f"{path}:{no}: not understood: {line.strip()}")
        out.append(w)
    return out


def write_run(out, scenario, where, shots, skipped, extra=None):
    d = {"scenario": Path(scenario).name, "where": where, "shots": shots, "shots_skipped": skipped, **(extra or {})}
    (out / "run.json").write_text(json.dumps(d, indent=1) + "\n")


# ------------------------------------------------------------ the simulator ---
def run_host(steps, scenario, out, host):
    script = ["usbwav audio.wav"]                        # (into the simulator's OUTDIR, as the pictures)
    script += [f"shot {w[1]}.png" if w[0] == "shot" else " ".join(w) for w in steps] + ["usbwavstop"]
    xy = out / "lab.xy"
    xy.write_text("\n".join(script) + "\n")
    subprocess.run([str(Path(host).resolve()), str(xy), str(out)], check=True, cwd=out, stdout=subprocess.DEVNULL)
    write_run(out, scenario, "simulator", [w[1] for w in steps if w[0] == "shot"], [])


# --------------------------------------------------------------- the FM-1 ---
def audio_input(name=None):
    """sounddevice's index of the FM-1's input, or None"""
    import sounddevice as sd
    for i, d in enumerate(sd.query_devices()):
        if d["max_input_channels"] >= 2 and (name.lower() in d["name"].lower() if name else AUDIO_RE.search(d["name"])):
            return i, d
    return None


class Recorder:
    """the USB audio input into memory, from start to stop; overflows counted: a gap there is the computer's"""

    def __init__(self, name):
        import sounddevice as sd
        got = audio_input(name)
        if not got:
            raise SystemExit("no USB audio input of the FM-1 (--audio NAME; System Settings > Privacy > Microphone)")
        self.parts, self.overflows = [], 0
        self.channels = min(CHANNELS, got[1]["max_input_channels"])
        self.stream = sd.RawInputStream(samplerate=RATE, channels=self.channels, dtype="int16", device=got[0],
                                        callback=self._take)

    def _take(self, data, frames, when, status):
        self.overflows += bool(status.input_overflow)
        self.parts.append(bytes(data))

    def save(self, path):
        self.stream.stop()
        self.stream.close()
        with wave.open(str(path), "wb") as w:
            w.setnchannels(self.channels)
            w.setsampwidth(2)
            w.setframerate(RATE)
            w.writeframes(b"".join(self.parts))


def grab_screen(port, path):
    """the screen as a PNG; False: this build has no mirror"""
    import fm1_backup as B
    import fm1_install as I
    import fm1_mirror as M
    dev = B.find(I.MidoBackend(), port, B.ANY)
    try:
        scr = M.grab(dev.link)
    except I.InstallError as e:
        if e.code == "stopped":
            return False
        raise
    finally:
        dev.link.close()
    if scr.bad:
        raise SystemExit(f"{path}: {scr.bad} damaged screen frames")
    scr.png(path)
    return True


def run_device(steps, scenario, out, port, audio, skip_tutorial=False):
    import fm1_remote
    fm1 = fm1_remote.FM1(port)
    if skip_tutorial:                               # (app/baukasten_tutor.c TU_SKIP)
        for b in ("OCT-", "OCT+", "GLO", "EDIT"):
            fm1.run(["press", b])
        fm1.run(["wait", "300"])
        fm1.run(["release-all"])
        fm1.run(["wait", "1500"])
    rec = Recorder(audio)
    shots, skipped, mirror = [], [], True
    rec.stream.start()
    try:
        for w in steps:
            if w[0] == "shot":
                mirror = mirror and grab_screen(port, out / f"{w[1]}.png")
                (shots if mirror else skipped).append(w[1])
            elif w[0] in ("key", "tapkey"):
                fm1.run([w[0], str(key_number(w[1])), *w[2:]])
            else:
                fm1.run(w)
    finally:
        fm1.run(["release-all"])
        rec.save(out / "audio.wav")
    write_run(out, scenario, "FM-1", shots, skipped, {"port": fm1.name, "channels": rec.channels,
                                                      "overflows": rec.overflows})
    if skipped:
        print("no pictures: this build does not mirror its screen (./build.sh --mycel --card --dev)")
    if rec.overflows:
        print(f"the computer lost audio {rec.overflows} times: run it again before judging the sound")


# ------------------------------------------------------------- comparing ---
def read_wav(path):
    import numpy as np
    with wave.open(str(path)) as w:
        if w.getframerate() != RATE or w.getsampwidth() != 2:
            raise SystemExit(f"{path}: 16 bits at 44.1 kHz expected")
        x = np.frombuffer(w.readframes(w.getnframes()), "<i2").reshape(-1, w.getnchannels())
    return x.astype(np.float32) / 32768


def db(v):
    return 20 * math.log10(max(float(v), 1e-7))


def envelope(x, hop=441):
    """loudness every 10 ms"""
    import numpy as np
    n = len(x) // hop
    return np.sqrt((x[: n * hop].reshape(n, hop) ** 2).mean(1))


def shift(a, b):
    """how many 10 ms steps b's sound comes after a's: the envelopes slid over each other"""
    import numpy as np
    n = len(a) + len(b)
    size = 1 << (n - 1).bit_length()
    c = np.fft.irfft(np.fft.rfft(b, size) * np.conj(np.fft.rfft(a, size)), size)
    k = int(c.argmax())
    return k - size if k > size // 2 else k


def bands(x, size=2048):
    """the mean power in 30 bands from 40 Hz to 16 kHz, dB"""
    import numpy as np
    n = len(x) // size
    if not n:
        return np.full(30, -140.0)
    p = (np.abs(np.fft.rfft(x[: n * size].reshape(n, size) * np.hanning(size), axis=1)) ** 2).mean(0) / size ** 2
    f = np.fft.rfftfreq(size, 1 / RATE)
    edge = np.geomspace(40, 16000, 31)
    # a band narrower than one bin takes the bin nearest to its middle
    pick = [(f >= lo) & (f < hi) for lo, hi in zip(edge, edge[1:])]
    mid = np.sqrt(edge[:-1] * edge[1:])
    return np.array([10 * np.log10(max(p[m].mean() if m.any() else p[np.abs(f - c).argmin()], 1e-14))
                     for m, c in zip(pick, mid)])


def compare_audio(a, b, limits=None):
    """a row for each channel; the two recordings started at different moments, so b is moved onto a first"""
    import numpy as np
    ch = min(a.shape[1], b.shape[1])
    lag = shift(envelope(a[:, :2].mean(1)), envelope(b[:, :2].mean(1)))
    if lag > 0:
        b = b[lag * 441:]
    elif lag < 0:
        a = a[-lag * 441:]
    n = min(len(a), len(b))
    a, b = a[:n], b[:n]
    rows = []
    for c in range(ch):
        la, lb = db(np.sqrt((a[:, c] ** 2).mean())), db(np.sqrt((b[:, c] ** 2).mean()))
        r = {"name": NAMES[c], "before_db": la, "after_db": lb, "level_db": lb - la, "spectrum_db": 0.0, "band_db": 0.0, "start_ms": 0.0,
             "clipped": int((np.abs(b[:, c]) >= 0.9999).sum()), "bad": []}
        if la < SILENT_DB and lb < SILENT_DB:
            r["level_db"] = 0.0
        elif la < SILENT_DB or lb < SILENT_DB:
            r["bad"].append("silent before" if la < SILENT_DB else "silent now")
        else:
            sa, sb = bands(a[:, c]), bands(b[:, c])
            loud = np.maximum(sa, sb) > max(sa.max(), sb.max()) - 50
            r["spectrum_db"] = float(np.abs(sa - sb)[loud].mean())
            r["band_db"] = float(np.abs(sa - sb)[loud].max())
            r["start_ms"] = 10.0 * shift(envelope(a[:, c]), envelope(b[:, c]))
            r["bad"] += [k for k in ("level_db", "spectrum_db", "band_db", "start_ms") if abs(r[k]) > (limits[c] if limits else LIMITS)[k]]
        rows.append(r)
    return rows


def read_png(path):
    """a PNG of 8-bit RGB without interlacing (the simulator's and the mirror's) -> (w, h, bytes)"""
    d = Path(path).read_bytes()
    i, idat, w = 8, b"", 0
    while i < len(d):
        n, kind = struct.unpack(">I4s", d[i:i + 8])
        body = d[i + 8:i + 8 + n]
        if kind == b"IHDR":
            w, h, depth, colour, _, _, lace = struct.unpack(">IIBBBBB", body)
            if (depth, colour, lace) != (8, 2, 0):
                raise SystemExit(f"{path}: 8-bit RGB expected")
        elif kind == b"IDAT":
            idat += body
        i += 12 + n
    raw, out, stride, prev = zlib.decompress(idat), bytearray(), w * 3, bytearray(w * 3)
    for y in range(h):
        f, row = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for x in range(stride):
            left, up, ul = (row[x - 3] if x > 2 else 0), prev[x], (prev[x - 3] if x > 2 else 0)
            if f == 1:
                row[x] = row[x] + left & 255
            elif f == 2:
                row[x] = row[x] + up & 255
            elif f == 3:
                row[x] = row[x] + (left + up) // 2 & 255
            elif f == 4:
                p = left + up - ul
                row[x] = row[x] + min((left, up, ul), key=lambda v: abs(p - v)) & 255
        out += row
        prev = row
    return w, h, bytes(out)


def compare_screens(a, b):
    """the share of pixels that differ clearly (the FM-1's colours are RGB565: small steps don't count), in %"""
    import numpy as np
    (wa, ha, pa), (wb, hb, pb) = read_png(a), read_png(b)
    if (wa, ha) != (wb, hb):
        return 100.0
    d = np.abs(np.frombuffer(pa, "u1").astype(int) - np.frombuffer(pb, "u1").astype(int)).reshape(-1, 3).max(1)
    return float((d > 24).mean() * 100)


def own_spread(before, again):
    """each channel's limits: the usual ones, or half as much again as the same firmware differed from itself"""
    return [{k: max(v, 1.5 * abs(r[k])) for k, v in LIMITS.items() if k in r}
            for r in compare_audio(read_wav(before / "audio.wav"), read_wav(again / "audio.wav"))]


def compare(before, after, again=None):
    """(the report's lines, True when all is within the limits)"""
    before, after = Path(before), Path(after)
    ja, jb = (json.loads((d / "run.json").read_text()) for d in (before, after))
    if ja["scenario"] != jb["scenario"]:
        raise SystemExit(f"two scenarios: {ja['scenario']} and {jb['scenario']}")
    lines = [f"# {ja['scenario']}: {before} ({ja['where']}) -> {after} ({jb['where']})", "",
             "| | before | after | level | spectrum (mean / worst) | start | |", "|---|---|---|---|---|---|---|"]
    ok = True
    limits = own_spread(before, Path(again)) if again else None
    for r in compare_audio(read_wav(before / "audio.wav"), read_wav(after / "audio.wav"), limits):
        note = ", ".join(r["bad"]) or "ok"
        if r["clipped"]:
            note += f", {r['clipped']} samples at full scale"
        ok &= not r["bad"]
        lines.append(f"| {r['name']} | {r['before_db']:.1f} dB | {r['after_db']:.1f} dB | {r['level_db']:+.1f} dB | "
                     f"{r['spectrum_db']:.1f} / {r['band_db']:.1f} dB | {r['start_ms']:+.0f} ms | {note} |")
    lines.append("")
    both = [s for s in ja["shots"] if s in jb["shots"]]
    for s in both:
        pct = compare_screens(before / f"{s}.png", after / f"{s}.png")
        good = pct <= LIMITS["screen_pct"]
        ok &= good
        lines.append(f"- screen {s}: {pct:.2f} % of the pixels differ, {'ok' if good else 'LOOK AT IT'}")
    missing = sorted(set(ja["shots"] + ja["shots_skipped"] + jb["shots"] + jb["shots_skipped"]) - set(both))
    if missing:
        lines.append(f"- screens not compared: {', '.join(missing)}")
    for d, j in ((before, ja), (after, jb)):
        if j.get("overflows"):
            lines.append(f"- {d}: the computer lost audio {j['overflows']} times: the sound is no evidence")
            ok = False
    lines += ["", "Within the limits." if ok else "Outside the limits: listen and look before it goes on."]
    return lines, ok


# --------------------------------------------------------------- flashing ---
def flasher(path=None):
    for p in [path] if path else FLASHERS:
        if shutil.which(p):
            return shutil.which(p)
    return None


def check(a):
    ok = True
    try:
        import fm1ports
        inp, out, name = fm1ports.connect(a.port)
        inp.close(), out.close()
        print(f"MIDI      {name}")
    except (ImportError, LookupError, OSError) as e:
        ok = False
        print(f"MIDI      no FM-1 ({e})")
    try:
        got = audio_input(a.audio)
        ok &= bool(got)
        print(f"audio     {got[1]['name']}, {got[1]['max_input_channels']} channels" if got else "audio     no input")
    except (ImportError, OSError) as e:
        ok = False
        print(f"audio     {e}")
    f = flasher(a.flasher)
    print(f"flasher   {subprocess.run([f, '--version'], capture_output=True, text=True).stdout.strip() or f}" if f
          else "flasher   M-Flasher not found (flash needs it for the backup)")
    return 0 if ok else 3


def flash(a):
    """the backup first (M-Flasher, the whole flash), then the update the web installer does, over MIDI: M-Flasher's own
    install would ask for the Mac's password a second time"""
    pkg, f = Path(a.package).resolve(), flasher(a.flasher)
    if not pkg.is_file():
        raise SystemExit(f"{pkg}: no such file")
    if not a.yes:
        raise SystemExit("this replaces the firmware on the FM-1: --yes")
    if not f:
        raise SystemExit("no M-Flasher, so no backup: nothing done")
    import fm1ports
    inp, out, name = fm1ports.connect(a.port)
    inp.close(), out.close()
    d = Path(a.backup_dir).resolve()
    d.mkdir(parents=True, exist_ok=True)
    had = set(d.glob("*.bin"))
    subprocess.run([f, "download-mode", "--port", name], check=True)
    try:
        subprocess.run([f, "backup", str(d)], check=True)
    finally:
        subprocess.run([f, "restart"], check=True)
    new = [p for p in d.glob("*.bin") if p not in had]
    if len(new) != 1 or new[0].stat().st_size != 1 << 20:
        raise SystemExit("no whole backup (1 MiB): nothing installed")
    print(f"backup    {new[0]}")
    for _ in range(40):
        try:
            inp, out, name = fm1ports.connect(a.port)
            inp.close(), out.close()
            break
        except (LookupError, OSError):
            time.sleep(1)
    else:
        raise SystemExit("the FM-1 did not come back after the backup: nothing installed")
    cmd = [sys.executable, str(ROOT / "base/tools/fm1_install.py"), str(pkg), "--yes", "--port", name]
    rc = subprocess.run(cmd).returncode
    if rc:
        print(f"install failed ({rc}). The way back: {f} restore {new[0]}")
    return rc


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    dev = argparse.ArgumentParser(add_help=False)
    dev.add_argument("--port")
    dev.add_argument("--audio")
    dev.add_argument("--flasher")
    sub.add_parser("check", parents=[dev])
    p = sub.add_parser("run", parents=[dev])
    p.add_argument("scenario")
    p.add_argument("out")
    p.add_argument("--host", metavar="NAME_host")
    p.add_argument("--allow-save", action="store_true")
    p.add_argument("--skip-tutorial", action="store_true")
    p = sub.add_parser("compare")
    p.add_argument("before")
    p.add_argument("after")
    p.add_argument("--again", metavar="BEFORE2")
    p.add_argument("--report", metavar="FILE.md")
    p = sub.add_parser("flash", parents=[dev])
    p.add_argument("package")
    p.add_argument("--backup-dir", required=True)
    p.add_argument("--yes", action="store_true")
    a = ap.parse_args(argv)
    if a.cmd == "check":
        return check(a)
    if a.cmd == "flash":
        return flash(a)
    if a.cmd == "compare":
        lines, ok = compare(a.before, a.after, a.again)
        print("\n".join(lines))
        if a.report:
            Path(a.report).write_text("\n".join(lines) + "\n")
        return 0 if ok else 1
    steps = load_scenario(a.scenario, a.allow_save)
    out = Path(a.out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    if any(out.iterdir()):
        raise SystemExit(f"{out}: not empty (a run keeps its own folder)")
    if a.host:
        run_host(steps, a.scenario, out, a.host)
    else:
        run_device(steps, a.scenario, out, a.port, a.audio, a.skip_tutorial)
    print(f"{out}: done")
    return 0


if __name__ == "__main__":
    sys.exit(main())
