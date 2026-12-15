"""Check every generated glyph against its source face, including tall ink boxes."""
import re
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import gen_font

with tempfile.TemporaryDirectory() as tmp:
    header = Path(tmp) / "loom_font.h"
    gen_font.main(header)
    text = header.read_text()


def table(name):
    match = re.search(rf"uint8_t {name}\[\] = \{{([^}}]+)\}};", text)
    assert match, name
    return bytes(map(int, match[1].split(",")))


count = 0
for spec in gen_font.SIZES:
    prefix = "LFONT_" + spec[0]
    adv, box = table(prefix + "_ADV"), table(prefix + "_BOX")
    widths, boxes = gen_font.face(*spec)[6:8]
    assert len(adv) == len(widths) == len(boxes) == len(box) // 2
    for i, a in enumerate(adv):
        xy, wh = box[2*i:2*i+2]
        decoded = (xy & 7, xy >> 3, wh & 31, (wh >> 5) | ((a >> 5) << 3))
        assert decoded == tuple(boxes[i]) and (a & 31) == widths[i], (prefix, i)
        count += 1
print(count, "glyph metrics OK")
