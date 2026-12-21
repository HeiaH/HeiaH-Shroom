#!/usr/bin/env python3
"""Size probe helper (Claude, 0.4.61 visual identity): every NUL-terminated printable string in .text/.data
outside functions, with its section, address, length and the object symbol around it (if any)."""
import sys, bisect
from elftools.elf.elffile import ELFFile
from elftools.elf.sections import SymbolTableSection
f = ELFFile(open(sys.argv[1], 'rb'))
funcs, objs = [], []
for s in f.iter_sections():
    if isinstance(s, SymbolTableSection):
        for y in s.iter_symbols():
            t = y['st_info']['type']; a = y['st_value'] & ~1 if t == 'STT_FUNC' else y['st_value']; z = y['st_size']
            if z <= 0: continue
            (funcs if t == 'STT_FUNC' else objs if t == 'STT_OBJECT' else []).append((a, a + z, y.name))
funcs.sort(); objs.sort()
fs = [a for a, _, _ in funcs]; os_ = [a for a, _, _ in objs]
def within(lst, keys, addr):
    i = bisect.bisect_right(keys, addr) - 1
    if i >= 0 and lst[i][0] <= addr < lst[i][1]: return lst[i]
    return None
print("STRINGS-BEGIN")
for sec in ('.text', '.data'):
    s = f.get_section_by_name(sec); d = s.data(); base = s['sh_addr']
    i = 0; n = len(d)
    while i < n:
        j = i
        while j < n and (32 <= d[j] < 127): j += 1
        if j < n and d[j] == 0 and j - i >= 2:
            a = base + i
            if not within(funcs, fs, a):
                o = within(objs, os_, a)
                txt = d[i:j].decode('ascii').replace('\t', ' ')
                print(f"{sec}\t{a:08x}\t{j - i + 1}\t{o[2] if o else '-'}\t{txt}")
            i = j + 1
        else:
            i = max(j, i + 1)
print("STRINGS-END")
