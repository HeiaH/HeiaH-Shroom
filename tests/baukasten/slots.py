#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Check both MYCEL packages against the FM-1 layout used by m-apps.
See github.com/jvitkauskas/m-apps/blob/main/apps/slots/slotfile.rs.
This tests files, not the physical installer. No USB or card access.
"""
from pathlib import Path
import struct
import sys

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root/'base/tools'))
from fm1pkg_make import crc16, enc


def check(path, identity, address):
    raw = path.read_bytes()
    # fm1-base writes a single identity marker per 47 bytes for 20 blocks.
    marks = raw[47:960:48]
    assert marks == bytes(ord(c)+i+1 for i,c in enumerate(identity)).ljust(20,b'}')
    image = b''.join(raw[i:i+47] for i in range(0,960,48)) + raw[960:]
    hdr = bytearray(image[:64])
    enc(hdr,0,len(hdr))
    hcrc,lcrc,total,count = struct.unpack_from('<HHIH',hdr)
    assert crc16(hdr[2:]) == hcrc and total == len(image) and 0 < count <= 16
    entries = image[64:64+80*count]
    assert crc16(entries) == lcrc
    regions = {}
    print(path.name, identity, len(raw), 'bytes')
    for i in range(count):
        e = bytearray(entries[i*80:i*80+80])
        enc(e,0,len(e))
        kind,idx,crc,_,off,n,_,at = struct.unpack_from('<4H4I',e)
        name = e[64:].split(b'\0',1)[0].decode()
        data = image[off:off+n]
        assert i == idx and n and len(data) == n and crc16(data) == crc
        print('  ',kind,name,hex(at),n,'CRC OK')
        if kind == 100:  # USB update loader, not a slot region
            assert name == 'ota.bin'
            continue
        assert kind in (0,101,102) and name not in regions
        start = at if kind else 0x4000
        end = at+n
        assert at%4096 == 0 and 0x4000 <= start < end <= 0xff000
        assert all(end <= a or start >= b for a,b in regions.values())
        regions[name] = (start,end)
    assert len(regions) <= 6 and regions['flash.bin'][0] == 0x4000
    assert regions['res.bin'][0] == address
    print('  PASS firmware and resources within FM-1 slot, no overlap, no region left out')


if __name__ == '__main__':
    std,card = map(Path,sys.argv[1:])
    number = ''.join('%02d' % int(n) for n in ((root/'MYCEL_VERSION').read_text().strip()+'.0').split('.')[:3])
    check(std, 'FM-1_1090'+number, 0xab000)
    check(card, 'FM-1_1690'+number, 0xb3000)
