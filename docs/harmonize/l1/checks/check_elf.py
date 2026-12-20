#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Audit the two unstripped pi32v2 ELF files. Python standard library only."""
import csv
import hashlib
from pathlib import Path
import struct
import sys


class Image:
    def __init__(self, path):
        self.raw = buf = Path(path).read_bytes()
        if buf[:6] != b'\x7fELF\x01\x01':
            raise ValueError('expected ELF32 LE')
        pos = struct.unpack_from('<I', buf, 32)[0]
        stride, count = struct.unpack_from('<HH', buf, 46)
        sections = [struct.unpack_from('<10I',buf,pos+i*stride) for i in range(count)]
        self.loaded = [(s[3], s[4], s[5]) for s in sections if s[1] == 1 and s[2]&2]
        self.syms = {}
        for sec in sections:
            if sec[1] != 2:
                continue
            strings = sections[sec[6]][4]
            for i in range(sec[4],sec[4]+sec[5],sec[9]):
                name,addr,size,info,_,_ = struct.unpack_from('<3IBBH',buf,i)
                if info & 15 != 1 or not size:
                    continue
                start = strings + name
                key = buf[start:buf.index(b'\0',start)].decode()
                # This function has two local arrays named L. LLVM gives
                # only the second a translation-unit dependent number.
                if key.startswith("log_frame.L.") and key[12:].isdigit():
                    key="log_frame.L.2"
                if key in self.syms and key=="log_frame.L.2":
                    raise ValueError('ambiguous log labels')
                self.syms[key] = (addr,size)
        if not self.syms:
            raise ValueError('missing symbol table')

    def read(self,ptr,n):
        for addr,base,length in self.loaded:
            if addr <= ptr < addr+length:
                start = base + ptr-addr
                return self.raw[start:min(start+n,base+length)]
        raise ValueError(hex(ptr))

    def ptr(self,addr):
        return struct.unpack('<I',self.read(addr,4))[0]

    def word(self,addr):
        if not addr:
            return None
        text = self.read(addr,512)
        text = text[:text.index(b'\0')]
        if not text.decode('ascii').isprintable():
            raise ValueError(text)
        return text

    def tables(self):
        for key,(a,n) in sorted(self.syms.items()):
            if n < 8 or n%4 or a%4:
                continue
            try:
                labels = [self.word(self.ptr(a+i)) for i in range(0,n,4)]
                if any(labels):
                    yield key, labels
            except (ValueError,struct.error):
                continue


def check(old,new):
    a,b = Image(old),Image(new)
    original,remaining = dict(a.tables()),dict(b.tables())
    in_scope = {k:t for k,t in original.items() if len(t)>=4}
    print('>=4:',len(in_scope),'tables,',4*sum(map(len,in_scope.values())),'pointer bytes')
    manifest = Path(__file__).with_name('labels.csv')
    converted = set()
    total = 0
    with manifest.open(newline='') as fh:
        for row in csv.DictReader(fh):
            key = row['symbol']
            t = original[key]
            if key=='EF_N':  # use the first member (name) of each effect record
                addr,size = b.syms['EFX']
                if size%len(t):
                    raise ValueError('EFX stride')
                new_t=[b.word(b.ptr(addr+i*size//len(t))) for i in range(len(t))]
            else:
                data = b.read(*b.syms[key])
                if not data.endswith(b'\0'):
                    raise ValueError(key)
                if key=='GKIT_NAME':
                    if not data.endswith(b'\0\0'):
                        raise ValueError(key)
                    data=data[:-1]  # generator appends a separator after the last kit
                new_t = data[:-1].split(b'\0')
            hashed = hashlib.sha256(b''.join(s+b'\0' for s in t)).hexdigest()
            if t!=new_t or hashed!=row['same_SHA256_NUL_separated'] or len(t)!=int(row['count']):
                raise ValueError(('changed list',key))
            converted.add(key)
            total+=len(t)
    unconverted = set(original)-converted
    changed = [key for key in unconverted if original[key]!=remaining.get(key)]
    if changed:
        raise ValueError(('other labels changed',sorted(changed)))
    print('exact:',len(converted),'converted lists,',total,'names;',len(unconverted),'unchanged lists')
    print('of the >=4 tables:',len(converted & set(in_scope)),'converted,',
          len(set(in_scope)-converted),'retained')
    print('longest bounded scan (bytes):',
          max(sum(len(s)+1 for s in original[k][:-1]) for k in converted if k!='EF_N'))


if __name__ == '__main__':
    check(*sys.argv[1:])
