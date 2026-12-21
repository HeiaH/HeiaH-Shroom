# SPDX-License-Identifier: MPL-2.0
"""Compare all seven relocated tables. Usage: python3 compare.py before.elf after.elf"""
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



def canon(img,name,n,where):
    addr,length = img.syms[name]
    assert n==length
    data=img.read(addr,n,where)
    if name not in ("FIXED","DRUMP"):
        return data
    # Compare each scalar, each parameter name and the complete named
    # choice lists at the two relocated addresses, including embedded NULs.
    out=bytearray()
    for pos in range(0,n,12):
        label, fields, options=struct.unpack_from("<I4sI",data,pos)
        out.extend(fields)
        if label:
            raw=bytearray()
            while not raw or raw[-1]:
                assert len(raw)<256
                raw.extend(img.read(label+len(raw),1))
            out.extend(raw)
        else:
            out.extend(b"\0")
        if options:
            refs=[(k,z) for k,(a,z) in img.syms.items() if a==options and z and not k.startswith(".")]
            assert len(refs)==1, refs
            key,sz=refs[0]
            out.extend(key.encode()+b"\0"+struct.pack("<I",sz)+img.read(options,sz))
        else:
            out.extend(b"\0")
    return bytes(out)


if __name__=="__main__":
    a,b=map(Image,sys.argv[1:])
    tables=dict(FIXED=624,DRUMP=240,dk_word=240,SPEC=360,GT_PAT=192,GROOVE_V=176,GROOVE_T=176)
    assert sum(tables.values())==2008
    for name,n in tables.items():
        data=canon(a,name,n,".text")
        assert data==canon(b,name,n,".data"),name
        print(name,n,hex(a.syms[name][0]),hex(b.syms[name][0]),hashlib.sha256(data).hexdigest())
    print('All seven equal after pointer resolution, including 72 parameter records.')
