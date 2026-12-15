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
    match = re.search(rf"uint8_t {name}\[\d+\](?:\[4\])? = (.*?);", text)
    assert match, name
    return bytes(map(int, re.findall(r"\d+", match[1])))


count = 0
for spec in gen_font.SIZES:
    prefix = "LFONT_" + spec[0]
    if spec[0] == "M":
        assert "LFONT_M_DATA" not in text
        assert "LFONT_M = {" in text
        continue
    adv, box = table(prefix + "_ADV"), table(prefix + "_BOX")
    widths, boxes = gen_font.face(*spec)[6:8]
    assert adv == bytes(widths)
    assert box == bytes(v for b in boxes for v in b)
    count += len(adv)
print(count, "glyph metrics and scaled M OK")
