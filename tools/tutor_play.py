#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""MYCEL's wordless tutorial played by GPT and Gemini: they see what a child sees, the panel with its lights and the
screen, say what they would press, and the FM-1 (or the simulator) does it. No manual, no code, no list of steps: where
they get stuck, the pictures say too little (docs/GERAETETEST.md, in German).

  tools/tutor_play.py OUT --player codex|gemini|FILE [--host NAME_host] [--port NAME] [--turns 60]

codex and gemini are the programs signed in on this computer; FILE: one turn's actions a line (a test's player). The
FM-1 has to have just been switched on, with a build that mirrors its screen (./build.sh --mycel --card --dev); the
simulator's is FM1B_MIRROR=1 ./build.sh --mycel --card --host --no-ble.

Every turn is kept: OUT/NNN.png (what the player saw) and OUT/log.jsonl (what it understood and did). SAVE is never
pressed on the FM-1: a player that gets as far as SAVE has finished. Needs Pillow; mido and python-rtmidi for the FM-1."""
import argparse
import json
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "base/tools"))
sys.path.insert(0, str(ROOT / "tools"))
import fm1_backup as B  # noqa: E402
import fm1_lab as L  # noqa: E402
import fm1_mirror as M  # noqa: E402

KNOBS = {"SELECT": (215, 100, 24), "PRESETS": (105, 205, 24), "ALGORITHM": (215, 205, 24),
         "KNOB1": (610, 100, 22), "KNOB2": (714, 100, 22), "KNOB3": (818, 100, 22), "KNOB4": (922, 100, 22)}
ENC = {"SELECT": "SELECT", "PRESETS": "PRESET", "ALGORITHM": "ALGO", "KNOB1": "K1", "KNOB2": "K2", "KNOB3": "K3",
       "KNOB4": "K4"}
WHEN = (0, 0.2, 0.4, 1.6)                           # the moments shown: a blinking light is on and off in the first three
ACTIONS = 4                                         # at most this many a turn: the next hint shows after each
PROMPT = """You are holding a small electronic music toy for the first time. Nobody explained it to you and there is \
no manual. The attached picture shows it at four moments of the same two seconds (top left, top right, bottom left, \
bottom right): some of its lights blink and its little screen moves. Find out what it wants from you and do it.

Its controls: buttons with a name printed on them, round knobs with a name printed above them, and piano keys. The \
small grey numbers on the keys are not on the toy, they are only there so that you can tell me which one you mean.

Answer with up to {n} actions, one per line in "actions", written exactly like these (the names are only examples):
tap ARP
tap key 12
hold key 12
hold FX
hold FX tap key 20
let go
turn ALGORITHM right 3
turn ALGORITHM left 1
wait

A tap is short. "hold key 12" is one long press. "hold FX" alone keeps the button down, also while you look at the next \
picture, until you "let go".

In "sees" say in one or two sentences what you think the toy is showing you. In "unclear" say what confused you, or \
leave it empty. Use only the picture and what you did before. Do not look for files, code or documentation.
{past}"""
SCHEMA = {"type": "object", "additionalProperties": False, "required": ["sees", "unclear", "actions"],
          "properties": {"sees": {"type": "string"}, "unclear": {"type": "string"},
                         "actions": {"type": "array", "items": {"type": "string"}}}}


# ----------------------------------------------------------- what is done ---
def parse(line, held=None):
    """an action, with this button held -> the simulator's and fm1_remote's commands, what is held after them;
    ValueError: not one. One button is held at most: the tutorial's way out (four at once) can't happen."""
    s = " ".join(line.strip().split())
    up = [["release", held]] if held else []
    if s.lower() == "wait":
        return [["wait", "1000"]], held
    if s.lower() == "let go":
        return up, None
    m = re.fullmatch(r"hold key (\d+)", s, re.I)
    if m and 1 <= int(m[1]) <= 27:                  # (a long press)
        k = str(int(m[1]) - 1)
        return [["key", k, "down"], ["wait", "900"], ["key", k, "up"]], held
    m = re.fullmatch(r"hold (\S+)", s, re.I)
    if m and m[1].upper() in L.BUTTONS:
        b = m[1].upper()
        return ([], held) if b == held else ([*up, ["press", b]], b)
    m = re.fullmatch(r"(?:hold (\S+) )?tap (?:key (\d+)|(\S+))", s, re.I)
    if m:
        hold, key, button = m.groups()
        if hold and hold.upper() not in L.BUTTONS or button and button.upper() not in L.BUTTONS:
            raise ValueError(line)
        if key and not 1 <= int(key) <= 27:
            raise ValueError(line)
        do = [["tapkey", str(int(key) - 1)] if key else ["tap", button.upper()]]
        if hold and hold.upper() != held:
            do = [*up, ["press", hold.upper()], ["wait", "200"], *do, ["wait", "100"], ["release", hold.upper()]]
            return do, None
        if button and button.upper() == held:       # (let go of it and tap it)
            return [*up, *do], None
        return do, held
    m = re.fullmatch(r"turn (\S+) (left|right) (\d+)", s, re.I)
    if m and m[1].upper() in ENC and 1 <= int(m[3]) <= 30:
        return [["turn", ENC[m[1].upper()], m[3] if m[2].lower() == "right" else "-" + m[3]]], held
    raise ValueError(line)


# ------------------------------------------------------------ what is seen ---
class Eye:
    """the mirror's frames -> the screen and the lights"""

    def __init__(self):
        self.screen = M.Screen()
        self.lights = []                            # every report: (lit buttons, lit keys, dim buttons, dim keys)

    def frame(self, pkt):
        f = B.parse_frame(pkt)
        if self.screen.frame(pkt) == M.MR_INPUT and f and len(f[1]) >= 27:
            b = f[1]
            self.lights.append((int.from_bytes(b[15:17], "little") & 0x3FFF, int.from_bytes(b[17:21], "little"),
                                int.from_bytes(b[21:23], "little"), int.from_bytes(b[23:27], "little")))

    def picture(self):
        im = Image.new("RGB", (M.W, M.H))
        im.putdata([((v >> 11) * 255 // 31, (v >> 5 & 63) * 255 // 63, (v & 31) * 255 // 31) for v in self.screen.px])
        return im

    def now(self):
        """the screen and the lights as they are"""
        return self.picture(), self.lights[-1] if self.lights else (0, 0, 0, 0)


def font(size):
    try:
        return ImageFont.load_default(size)
    except TypeError:                               # (an old Pillow: one size)
        return ImageFont.load_default()


def panel(screen, lights):
    """the FM-1 from above (base/web/fm1panel.js's places and colours)"""
    lit_b, lit_k, dim_b, dim_k = lights
    im = Image.new("RGB", (1000, 640), "#808080")
    d = ImageDraw.Draw(im)
    d.rounded_rectangle((4, 4, 996, 636), 44, "#3a3d42")
    for name, (x, y, r) in {"MASTER": (105, 100, 24), **KNOBS}.items():
        d.ellipse((x - r - 5, y - r - 5, x + r + 5, y + r + 5), "#26282c")
        d.ellipse((x - r, y - r, x + r, y + r), "#1f2124", "#55585e", 2)
        d.line((x, y - r + 5, x, y - r + 15), "#e8e8ea", 3)
        d.text((x, y - r - 17), name, "#e8e8ea", font(16), "mm")
    places = {"OCT-": (72, 268, 82, 38), "OCT+": (170, 268, 82, 38)}
    for row, names in enumerate((["FX", "SEL", "ENV", "LFO", "EDIT", "GLO"], ["HOME", "SAVE", "ARP", "SEQ", "PLAY", "REC"])):
        for i, n in enumerate(names):
            places[n] = (582 + i * 63, 174 + 62 * row, 54, 48)
    for n, (x, y, w, h) in places.items():
        bit = 1 << L.BUTTONS.index(n)
        lit = lit_b & bit
        d.rounded_rectangle((x, y, x + w, y + h), 9, "#ff9a5c" if lit else "#6e4636" if dim_b & bit else "#2e3135", "#4a4d52")
        d.text((x + w / 2, y + h / 2), n, "#2a140a" if lit else "#e8e8ea", font(15), "mm")
    im.paste(screen.resize((228, 228), Image.LANCZOS), (304, 48))
    d.rounded_rectangle((36, 340, 964, 610), 18, "#26282c")
    pitch = (928 - 24) / 16
    kw = pitch * 0.78
    for i, k in enumerate(L.WHITE):
        x, y, h = 48 + i * pitch + (pitch - kw) / 2, 340 + 270 * 0.43, 270 * 0.52
        c = "#ff9a5c" if lit_k >> k & 1 else "#e8c9b6" if dim_k >> k & 1 else "#d9dadc"
        d.rounded_rectangle((x, y, x + kw, y + h), kw / 2, c)
        d.text((x + kw / 2, y + h - 22), str(k + 1), "#85888e", font(13), "mm")
    for k, a in zip(L.BLACK, (0, 1, 2, 4, 5, 7, 8, 9, 11, 12, 14)):
        x, y, h = 48 + (a + 1) * pitch - kw / 2, 340 + 270 * 0.06, 270 * 0.33
        c = "#19c9b4" if lit_k >> k & 1 else "#8ac6bf" if dim_k >> k & 1 else "#c9cacd"
        d.rounded_rectangle((x, y, x + kw, y + h), kw / 2, c)
        d.text((x + kw / 2, y + h - 18), str(k + 1), "#85888e", font(13), "mm")
    return im


def moments(seen):
    """what was seen at WHEN, one picture: from left to right, then the row below"""
    im = Image.new("RGB", (2020, 1300), "#808080")
    for i, (screen, lights) in enumerate(seen):
        im.paste(panel(screen, lights), (i % 2 * 1020, i // 2 * 660))
    return im


def chapter(seen):
    """the tutorial's chapter by its row at the top (app/baukasten_tutor_view.c tu_garden), 1..: a mushroom for each one
    done, then the white dot; None: no row (a reward, the end)"""
    for screen, _ in seen:
        white = [x for x in range(M.W) if min(screen.getpixel((x, 22))) > 225]
        if white and white[-1] - white[0] <= 10:
            row = [max(screen.getpixel((x, 18))) > 100 for x in range(white[0] - 4)]
            return 1 + sum(b and not a for a, b in zip([False, *row], row))
    return None


# ------------------------------------------------------------- the FM-1's ---
class Device:
    def __init__(self, port):
        import fm1_install as I
        import fm1_remote
        self.hands = fm1_remote.FM1(port)
        self.link = B.find(I.MidoBackend(), port, B.ANY).link

    def do(self, commands):
        for c in commands:
            self.hands.run(c)

    def look(self):
        for _ in range(3):
            seen, bad = self.once()
            if not bad:
                return seen
        raise SystemExit(f"the screen came damaged three times ({bad} frames)")

    def once(self):
        eye = Eye()
        self.link.drain()
        self.link.send(B.frame(M.MR_REQ, b"\2"))    # on, and the whole screen
        seen, t0 = [], time.monotonic()
        while len(seen) < len(WHEN):
            pkt = self.link.read(0.02)
            if pkt:
                eye.frame(pkt)
            if time.monotonic() - t0 > 2.4 + WHEN[len(seen)]:   # (the whole screen is there by then)
                if not eye.screen.frames:
                    raise SystemExit("no screen came: a build without the mirror?")
                seen.append(eye.now())
        self.link.send(B.frame(M.MR_REQ, b"\0"))
        return seen, eye.screen.bad

    def close(self):
        self.hands.run(["release-all"])
        self.link.close()


def blank_card():
    """an empty FAT32 card of 64 MB, clusters of 512 bytes, for the simulator"""
    total, spare = 131072, 32
    fat = (total - spare + 2 * 2) * 4 // (512 + 8) + 1
    boot = struct.pack("<3s8sHBHBHHBHHHIIIHHIHH12xBBBI11s8s", b"\xeb\x58\x90", b"MYCEL   ", 512, 1, spare, 2, 0, 0, 0xF8, 0,
                       63, 255, 0, total, fat, 0, 0, 2, 1, 6, 0x80, 0, 0x29, 0x4D59434C, b"MYCEL      ", b"FAT32   ")
    boot = boot.ljust(510, b"\0") + b"\x55\xaa"
    info = struct.pack("<I480xIII12xI", 0x41615252, 0x61417272, total - spare - 2 * fat - 1, 3, 0xAA550000)
    im = bytearray(total * 512)
    for at in (0, 6):
        im[at * 512:(at + 2) * 512] = boot + info
    for at in (spare, spare + fat):                 # (cluster 2: the empty root)
        im[at * 512:at * 512 + 12] = struct.pack("<III", 0x0FFFFFF8, 0x0FFFFFFF, 0x0FFFFFFF)
    return bytes(im)


class Simulator:
    """every look plays all of it again from the power-on: it is quick, and always the same"""

    def __init__(self, host, out, card=False):
        self.host, self.out, self.script = Path(host).resolve(), out, ["wait 1500"]
        self.card = blank_card() if card else None

    def do(self, commands):
        self.script += [" ".join(c) for c in commands] + ["wait 60"]

    def look(self):
        env, seen = {"MYCEL_TUTOR": "1"}, []
        for t in WHEN:
            script = [*self.script, "mirror sim.syx", "wait 2400", *([f"wait {t * 1000:.0f}"] if t else []), "mirror off"]
            (self.out / "sim.xy").write_text("\n".join(script) + "\n")
            if self.card:                           # (as it was at the power-on, each time)
                (self.out / "card.img").write_bytes(self.card)
                env["FM1B_SD_IMAGE"] = str(self.out / "card.img")
            subprocess.run([str(self.host), str(self.out / "sim.xy"), str(self.out)], cwd=self.out, check=True,
                           env=env, stdout=subprocess.DEVNULL)
            eye = Eye()
            for pkt in M.split((self.out / "sim.syx").read_bytes()):
                eye.frame(pkt)
            seen.append(eye.now())
        self.script.append("wait 4000")
        return seen

    def close(self):
        pass


# ------------------------------------------------------------ the players ---
def program(name, inside):
    p = shutil.which(name) or inside
    if not Path(p).exists():
        raise SystemExit(f"{name} is not on this computer")
    return p


def ask(player, prompt, picture, model):
    """the player's answer, in an empty folder of its own: nothing to look things up in"""
    room = Path(tempfile.mkdtemp(prefix="tutor-"))
    shutil.copy(picture, room / "toy.png")
    if player == "codex":
        (room / "answer.json").write_text(json.dumps(SCHEMA))
        cmd = [program("codex", "/Applications/ChatGPT.app/Contents/Resources/codex-cli/bin/codex"), "exec",
               "--sandbox", "read-only", "--ephemeral", "--skip-git-repo-check", "--effort", "low",
               "--output-schema", "answer.json", "--output-last-message", "said.json", "--image", "toy.png",
               *(["--model", model] if model else []), "-"]
        r = subprocess.run(cmd, cwd=room, input=prompt, text=True, capture_output=True, timeout=300)
        said = (room / "said.json").read_text() if (room / "said.json").exists() else ""
    else:
        cmd = [program("agy", "/Applications/Gemini.app/Contents/Helpers/agy"), "-p",
               "Look at the picture toy.png in this folder.\n" + prompt, "--sandbox", "--output-format", "json",
               "--json-schema", json.dumps(SCHEMA), "--print-timeout", "5m", *(["--model", model] if model else [])]
        r = subprocess.run(cmd, cwd=room, stdin=subprocess.DEVNULL, text=True, capture_output=True, timeout=330)
        try:                                        # (the answer is one field of agy's report)
            said = json.dumps(json.loads(r.stdout).get("structured_output") or "")
        except ValueError:
            said = ""
    m = re.search(r"\{.*\}", said, re.S)
    if r.returncode or not m:
        raise SystemExit(f"{player} gave no answer ({r.returncode}): {(r.stderr or r.stdout)[-800:]}")
    return json.loads(m[0])


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out")
    ap.add_argument("--player", required=True)
    ap.add_argument("--model")
    ap.add_argument("--host")
    ap.add_argument("--card", action="store_true", help="the simulator with an empty memory card: without one no SAVE chapter")
    ap.add_argument("--port")
    ap.add_argument("--turns", type=int, default=60)
    a = ap.parse_args(argv)
    out = Path(a.out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    if any(out.iterdir()):
        raise SystemExit(f"{out}: not empty")
    lines = None if a.player in ("codex", "gemini") else Path(a.player).read_text().splitlines()
    toy = Simulator(a.host, out, a.card) if a.host else Device(a.port)
    past, end, held, best, gone = [], "the turns are used up", None, 0, 0
    try:
        for turn in range(1, a.turns + 1):
            picture = out / f"{turn:03d}.png"
            seen = toy.look()
            moments(seen).save(picture)
            at = chapter(seen)
            best, gone = max(best, at or 0), 0 if at else gone + 1
            if best >= 12 and gone >= 3:            # (a reward shows no row for a moment)
                end = "the tutorial is over"
                break
            if lines is not None:
                if turn > len(lines):
                    end = "the file is played"
                    break
                said = {"sees": "", "unclear": "", "actions": [x.strip() for x in lines[turn - 1].split(",") if x.strip()]}
            else:
                told = "\nWhat you did so far:\n" + "\n".join(past[-15:]) if past else ""
                told += f"\nYou are still holding {held}." if held else ""
                said = ask(a.player, PROMPT.format(n=ACTIONS, past=told), picture, a.model)
            done, wrong, saved = [], [], False
            for act in said["actions"][:ACTIONS if lines is None else None]:
                try:
                    do, held_then = parse(act, held)
                except ValueError:
                    wrong.append(act)
                    continue
                if any(c[1] == "SAVE" for c in do if c[0] != "release") and not a.host:
                    saved = True
                    break
                toy.do(do)
                held = held_then
                done.append(act)
            with (out / "log.jsonl").open("a") as f:
                f.write(json.dumps({"turn": turn, "chapter": at, **said, "done": done, "not_understood": wrong}, ensure_ascii=False) + "\n")
            past.append(f"{turn}. " + (", ".join(done) or "nothing"))
            print(f"{turn:3d} [{at or '-'}] {', '.join(done) or '-'}   {said['sees'][:110]}", flush=True)
            if saved:
                end = "SAVE asked for: the end on the FM-1"
                break
    finally:
        toy.close()
    print(f"{out}: {end}; chapter {best} reached")
    return 0


if __name__ == "__main__":
    sys.exit(main())
