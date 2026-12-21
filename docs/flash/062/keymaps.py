# SPDX-License-Identifier: MPL-2.0
"""Check all keyboard passes and columns against the old pitch-class formula."""
from pathlib import Path
import re
s=Path('app/pages.c').read_text()
def row(name):
    m=re.search(rf'\b{name}_K\[\d+\] = \{{([^}}]+)\}};',s)
    return list(map(int,m[1].split(',')))
white,black=row('WHITE'),row('BLACK')
assert len(white)==16 and len(black)==11
assert sorted(white+black)==list(range(27))
for octv in range(-4,5):
    old=[]
    wi=0
    for k in range(27):
        blk=(0x54a>>((53+12*octv+k)%12))&1
        old.append((blk,k,6+wi*13+2-4*blk))
        wi+=1-blk
    new=[(0,k,8+13*i) for i,k in enumerate(white)]+[(1,k,4+13*(k-i)) for i,k in enumerate(black)]
    assert new==sorted(old)
    print(f'oct {octv:+d}  27 matching keys, draw order and x coordinates')
