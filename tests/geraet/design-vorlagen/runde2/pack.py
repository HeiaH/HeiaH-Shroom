"""Build the Faden offline gallery from the 40 renders and three RGB565 palettes."""
import base64
import itertools
import json
import zlib
from pathlib import Path

from PIL import Image
from runde2 import KNOB, THEMES, quant

ROOT = Path(__file__).resolve().parent
PALETTES = [[quant(c) for c in theme + KNOB] for theme in THEMES]
ROLES = ("Grund", "Fläche", "Feld", "Trennlinie", "Inaktiv", "Sekundärtext",
         "Haupttext", "Auswahl", "Pilzschatten", "Taste", "Tastenaufdruck",
         "Aufnahme", "K1", "K2", "K3", "K4")


def pack(data):
    return base64.b64encode(zlib.compress(data, 9)).decode("ascii")


def pixels():
    colors = {color: i for i, color in enumerate(PALETTES[0])}
    assert len(colors) == 16
    for prefix, count in (("A", 28), ("T", 12)):
        for i in range(1, count + 1):
            with Image.open(ROOT / f"{prefix}{i:02}.png") as image:
                assert image.mode == "RGB" and image.size == (240, 240)
                for color in (image.get_flattened_data() if hasattr(image, "get_flattened_data")
                              else image.getdata()):
                    yield colors[color]


def runs():
    # High nibble stores length minus one. 15 adds a byte for runs of 16..271.
    for color, group in itertools.groupby(pixels()):
        n = sum(1 for _ in group)
        while n >= 271:
            yield 240 + color
            yield 255
            n -= 271
        if n >= 16:
            yield 240 + color
            yield n - 16
        elif n:
            yield (n - 1) * 16 + color


def build():
    table = "| Rolle | Dämmerung | Moos | Kalk |\n|---|---|---|---|\n"
    for j, role in enumerate(ROLES):
        values = [", ".join(map(str, theme[j])) for theme in PALETTES]
        table += "| " + role + " | " + " | ".join(values) + " |\n"
    spec = (ROOT / "regeln.md").read_text(encoding="utf-8").replace("%%TABLE%%", table)
    (ROOT / "Stilregeln.md").write_bytes(spec.encode())
    html = (ROOT / "gallery.in").read_text(encoding="utf-8")
    html = html.replace("%%GUIDE%%", pack(spec.encode())).replace("%%COLORS%%", json.dumps(PALETTES))
    html = html.replace("%%IMAGES%%", pack(bytes(runs())))
    html = html.replace("%%SOURCE%%", pack((ROOT / "runde2.py").read_bytes()))
    (ROOT / "MYCEL-Faden.html").write_bytes(html.encode())


if __name__ == "__main__":
    build()
