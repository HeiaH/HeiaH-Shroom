# SPDX-License-Identifier: MPL-2.0
"""Compare the release ELFs with the exact constants in the device pass IR.
python3 audit.py reference.elf candidate.elf unity.pass.ll o2/*.pass.ll
Only the candidate IR is needed. Use corresponding Standard or card files.
"""
from pathlib import Path
import struct
import re
import hashlib
import sys
import subprocess


class Image:
    def __init__(self, path):
        raw = Path(path).read_bytes()
        assert raw[:6] == b'\x7fELF\1\1'
        self.sections = {}
        for sec, addr, off, size in re.findall(
                r'\]\s+(\.text|\.data)\s+PROGBITS\s+(\w+)\s+(\w+)\s+(\w+)',
                subprocess.check_output(['readelf', '-SW', path], text=True)):
            self.sections[sec] = int(addr, 16), raw[int(off, 16):int(off, 16)+int(size, 16)]
        self.syms = {}
        for line in subprocess.check_output(['nm', '-S', path], text=True).splitlines():
            v = line.split()
            if len(v) == 4:
                self.syms[v[3]] = int(v[0], 16), int(v[1], 16)

    def read(self, addr, count, sec=None):
        for name, (start, raw) in self.sections.items():
            pos = addr-start
            if (not sec or name == sec) and 0 <= pos <= len(raw)-count:
                return raw[pos:pos+count]
        raise ValueError(f'not mapped in {sec}: {addr:08X}+{count}')

    def check(self, name, entries, section):
        addr, size = self.syms[name]
        assert size == len(entries)*4 and addr % 4 == 0, name
        pointers = struct.unpack('<%dI' % len(entries), self.read(addr, size, section))
        for i, (ptr, value) in enumerate(zip(pointers, entries)):
            if value is None:
                assert ptr == 0, (name, i)
            else:
                assert self.read(ptr, len(value)) == value, (name, i, hex(ptr))
        return addr


def literals(ir):
    for name, n, value in re.findall(
            r'^@([.\w]+) = (?:private unnamed_addr|internal) constant '
            r'\[(\d+) x i8\] (zeroinitializer|c".*?"),', ir, re.M):
        data = bytes(int(n)) if value == 'zeroinitializer' else re.sub(
            rb'\\([0-9A-Fa-f]{2}|\\)', lambda m: b'\\' if m[1] == b'\\' else bytes([int(m[1], 16)]),
            value[2:-1].encode())
        assert len(data) == int(n), name
        yield name, data


def main(before, after, *paths):
    old, new = Image(before), Image(after)
    moved = {}
    print("table,count,nulls,from,to,sha256_length_prefixed_bytes")
    for path in paths:
        ir = Path(path).read_text()
        text = dict(literals(ir))
        for line in ir.splitlines():
            if 'section ".data.shroom_nameptr"' not in line:
                continue
            name = line[1:].split()[0]
            if name not in old.syms and name not in new.syms:
                continue  # optimized away on both sides
            values = [None if v == 'null' else text[v[1:]]
                      for v in re.findall(r'ptr (null|@[.\w]+)', line)]
            assert values and name not in moved, name
            assert all(v is None or v.endswith(b'\0') for v in values)
            # The unbounded experiment separated a duplicate of the panel labels.
            source = 'B_NAME' if name == 'BTN_LABEL' and name not in old.syms else name
            a = old.check(source, values, '.text')
            b = new.check(name, values, '.data')
            moved[name] = len(values)
            data = b''.join(struct.pack('<I', len(v or b'')) + (v or b'') for v in values)
            print(f"{name},{len(values)},{values.count(None)},{a:08x},{b:08x},{hashlib.sha256(data).hexdigest()}")
    assert moved and 'EG_KNOB' in moved and 'ACTION_ROWS' in moved
    print(len(moved), "tables,", sum(moved.values()), "pointers, complete label bytes and null entries matched", file=sys.stderr)


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('enable assertions')
    main(*sys.argv[1:])
