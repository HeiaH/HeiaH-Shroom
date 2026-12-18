#!/usr/bin/env python3
"""Size probe helper (Claude): pointer-to-string tables, duplicate objects, duplicate strings."""
import sys, hashlib, collections
from elftools.elf.elffile import ELFFile
from elftools.elf.sections import SymbolTableSection
f = ELFFile(open(sys.argv[1], 'rb'))
secs = [s for s in f.iter_sections() if s['sh_flags'] & 2 and s['sh_type'] == 'SHT_PROGBITS']
def read(addr, n):
    for s in secs:
        a = s['sh_addr']
        if a <= addr and addr + n <= a + s['sh_size']:
            d = s.data(); o = addr - a
            return d[o:o + n]
    return None
def cstr(addr):
    out = b''
    while len(out) < 80:
        b = read(addr + len(out), 1)
        if b is None: return None
        if b == b'\0': return out
        if not (32 <= b[0] < 127): return None
        out += b
    return None
syms = []
for s in f.iter_sections():
    if isinstance(s, SymbolTableSection):
        for y in s.iter_symbols():
            if y['st_info']['type'] == 'STT_OBJECT' and y['st_size'] > 0:
                syms.append((y.name, y['st_value'], y['st_size']))
seen = set(); objs = []
for n, a, z in syms:
    if (a, z) in seen: continue
    seen.add((a, z)); d = read(a, z)
    if d is not None: objs.append((n, a, z, d))
print("=== POINTER TABLES (name entries table_bytes string_bytes)")
tot = 0; rows = []
for n, a, z, d in objs:
    if z % 4 or z < 16: continue
    ws = [int.from_bytes(d[i:i+4], 'little') for i in range(0, z, 4)]
    strs = [cstr(w) for w in ws]
    good = sum(1 for s in strs if s is not None)
    if good >= 0.9 * len(ws):
        sb = sum(len(s) + 1 for s in strs if s)
        rows.append((z, n, len(ws), sb)); tot += z
for z, n, k, sb in sorted(rows, reverse=True)[:60]:
    print(f"{n} {k} {z} {sb}")
print(f"TOTAL pointer table bytes {tot} in {len(rows)} tables")
print("=== DUPLICATE OBJECTS (bytes names)")
h = collections.defaultdict(list)
for n, a, z, d in objs:
    if z >= 32: h[hashlib.sha1(d).hexdigest()].append((n, z))
dup = 0
for k, v in sorted(h.items(), key=lambda kv: -kv[1][0][1]):
    if len(v) > 1:
        print(v[0][1], [x[0] for x in v]); dup += v[0][1] * (len(v) - 1)
print("TOTAL duplicate object bytes", dup)
print("=== DUPLICATE STRINGS")
cnt = collections.Counter()
for s in secs:
    if s.name in ('.text', '.rodata', '.rodata.str1.1') or 'rodata' in s.name:
        d = s.data()
        for part in d.split(b'\0'):
            if 4 <= len(part) <= 60 and all(32 <= c < 127 for c in part):
                cnt[part] += 1
waste = sum((c - 1) * (len(p) + 1) for p, c in cnt.items() if c > 1)
for p, c in cnt.most_common(25):
    if c > 1: print(c, p[:40])
print("TOTAL duplicate string bytes (approx)", waste)
