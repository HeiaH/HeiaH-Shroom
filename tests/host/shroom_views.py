# SPDX-License-Identifier: MPL-2.0
"""Check the displayed notes as well as the sequencer data in the host scenarios."""
from pathlib import Path
import sys
from PIL import Image

root = Path(sys.argv[1])


def frame(case, name):
    return Image.open(root / ("shroom_" + case) / (name + ".png")).convert("RGB")


def bright(image, x, y):
    return min(image.getpixel((x, y))) > 180


for suffix, top, pitch in [("", 53, 8), ("-large", 50, 7)]:
    grid = frame("drumgrid", "drum-grid-all-eleven" + suffix)
    for row, col in enumerate([0, 4, 0, 6, 7, 9, 10, 11, 12, 13, 14]):
        y = top + row * pitch
        assert bright(grid, 57 + 11 * col, y), (suffix, row, col)
        assert not bright(grid, 57 + 11 * 15, y), (suffix, row)

poly = frame("drumgridpoly", "drum-grid-polyrhythm")
# The eighth sixteenth lands on the third cell of the five-step hat loop.
for y, col in [(62, 7), (90, 2)]:
    def green(x):
        r, g, b = poly.getpixel((57 + 11 * x, y))
        return g - b
    assert max(range(16), key=green) == col

roll = frame("pianoroll", "piano-roll")
assert [79 - row for row in range(27) if bright(roll, 40, 49 + 3 * row)] == [67, 64, 60]
print("SHROOM views OK")
