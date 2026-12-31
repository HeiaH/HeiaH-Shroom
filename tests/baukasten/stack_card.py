#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Supplement to tests/baukasten/stack.py, for the linked m-card image only.
Run at the repo root: python3 tests/baukasten/stack_card.py app/build/mycel-card.elf
Requires matching *.dis, unity.opt.ll, o2/*.opt.ll, GNU readelf, FM1B_OPT_IR=1.
Fail closed when the verified code shape changes. No recursion bound is added.
"""
from pathlib import Path
import re
import runpy
import struct
import subprocess
import sys

if not __debug__:
    raise SystemExit('Python assertions must be enabled')
sys.path.insert(0, str(Path('base/tools').resolve()))
import stack_ir

elf = Path(sys.argv[1])
dis = elf.with_suffix('.dis').read_text()
units = [p.read_text() for p in sorted(elf.parent.rglob('*.opt.ll'))]
assert any(elf.parent.glob('o2/*.opt.ll')), 'supply optimized O2 units too'
ir = (elf.parent/'unity.opt.ll').read_text()
refs = lambda name: [ln.strip() for unit in units for ln in unit.splitlines()
                     if name in ln and re.search(r'@"?' + name + r'\b', ln)]
def body(name):
    bodies = re.findall(r'^define [^\n]*?@'+name+r'\([^\n]*?\{\n(.*?)^\}', ir, re.S|re.M)
    assert len(bodies) == 1, name
    return bodies[0]

# @erase_gap_fn never escapes, and the sole generic setter is dead after linking.
assert refs('erase_gap_fn') == [
    '@erase_gap_fn = internal unnamed_addr global ptr null, align 4',
    next(x.strip() for x in body('plat_erase_gap').splitlines() if 'store ptr %0, ptr @erase_gap_fn,' in x),
    next(x.strip() for x in body('app_loop').splitlines() if 'store ptr @card_gap_pump, ptr @erase_gap_fn,' in x),
    next(x.strip() for x in body('fls_erase').splitlines() if 'load ptr, ptr @erase_gap_fn,' in x)]
assert len(refs('plat_erase_gap')) == 1 and refs('plat_erase_gap')[0].startswith('define ')
assert len(refs('card_gap_pump')) == 2
fl = body('fls_erase')
reg, = re.findall(r'(%\w+) = load ptr, ptr @erase_gap_fn,', fl)
assert re.findall(r'\bcall [^@%\n]*?(%[\w.]+)\(', fl) == [reg]
assert 'icmp eq ptr '+reg+', null' in fl
assert re.search(r'store i1 true, ptr @erase_gap.in,.*\n  tail call void '+reg+r'\(\).*?store i1 false, ptr @erase_gap.in,',fl,re.S)
symbols = subprocess.check_output(['readelf', '-Ws', str(elf)], text=True)
def sym(name):
    row, = [l.split() for l in symbols.splitlines() if l.endswith(' '+name)]
    return int(row[1],16), int(row[2]), row[3], int(row[6])
assert 'plat_erase_gap' not in symbols and 'plat_erase_gap' not in dis
gap, size, kind, section = sym('erase_gap_fn')
pump = sym('card_gap_pump')[0]
assert (size, kind) == (4, 'OBJECT') and sym('erase_gap.in')[0] == gap+4
binary = elf.read_bytes()
assert binary[:6] == b'\x7fELF\x01\x01'
base, = struct.unpack_from('<I',binary,0x20)
stride, count = struct.unpack_from('<HH',binary,0x2e)
sections = [struct.unpack_from('<IIIIII',binary,base+i*stride) for i in range(count)]
assert sections[section][1] == 8   # zero-initialized storage (NOBITS)
def occurrences(value):
    out = []
    for _,typ,flags,addr,off,size in sections:
        if flags & 2 and typ != 8:
            out.extend(addr+m.start() for m in re.finditer(re.escape(struct.pack('<I',value)),binary[off:off+size]))
    return sorted(out)

# Tie the named disassembly to bytes of the actual linked ELF, including opcodes.
def machine(name):
    start, size, typ, section = sym(name)
    assert typ == 'FUNC'
    _,_,_,addr,off,_ = sections[section]
    block = dis.split('\n'+name+':\n')[1].split('\n\n')[0]
    ops = []
    for line in block.splitlines():
        if '\t' not in line: continue
        left, op = line.split('\t',1)
        pc, encoded = left.split(':')
        pc = int(pc,16)
        raw = bytes.fromhex(encoded)
        assert start <= pc < start+size and raw == binary[off+pc-addr:off+pc-addr+len(raw)]
        ops.append((op.strip(), pc, raw.hex()))
    return ops

def instruction(ops, needle):
    i, = [j for j,t in enumerate(ops) if needle in t[0]]
    return i

app = machine('app_loop')
i = instruction(app,'<card_gap_pump :')
pump_ref, gap_ref, write = app[i:i+3]
assert pump_ref[0].startswith('r0 = ') and pump_ref[2] == 'c0ff'+struct.pack('<I',pump).hex()
assert gap_ref[0].startswith('r1 = ') and gap_ref[2] == 'c1ff'+struct.pack('<I',gap).hex()
assert write[0] == '[r1+0] = r0' and write[2] == '9060'
assert [t[1] for t in (gap_ref,write)] == [pump_ref[1]+6,pump_ref[1]+12]
ops = machine('fls_erase')
i = instruction(ops, '<erase_gap_fn :')
src = ops[i]
assert src[0].startswith('r4 = ') and src[2] == 'c4ff'+struct.pack('<I',gap).hex()
assert occurrences(gap) == sorted([gap_ref[1]+2,src[1]+2])
assert occurrences(pump) == [pump_ref[1]+2]
assert [s for s,p,b in ops if re.match(r'(call|goto) r',s)] == ['call r0']
j = instruction(ops,'call r0')
# Exact machine sequence from gap load to indirect call: guarded, no reassignment of r0.
k = instruction(ops,'r0 = [r4+0]')
assert i < k < j and not any('r4 =' in op or 'call ' in op for op,_,_ in ops[i+1:k])
assert [x[2] for x in ops[k:j+1]] == ['4060','004c','4a44','52e80902','4262','911e','8ae90510','cd44','c000']
assert ops[k+1][0].startswith('if (r0 == 0) goto ') and ops[k+3][0].startswith('if ((r2 & 1) != 0) goto ')
assert ops[j-1][0] == 'b[r4+4] = r5' and ops[j+2][0] == 'b[r4+4] = r6'
assert any(o[0] == 'r5 = 1' for o in ops[i+1:k]) and any(o[0] == 'r6 = 0' for o in ops[:i])
print('ELF + IR: only app_loop writes erase_gap_fn; plat_erase_gap is absent after linking.')
for op, pc, code in [pump_ref, gap_ref, write] + [src] + ops[k:j+3]:
    print(f'{pc:08x} {code:12} {op}')

# The BLE stream's callbacks exist in generic base code. This particular ELF
# does not link the sole setter. Any new store, access or linked setter must
# invalidate the proof, rather than silently dropping a new BLE call edge.
own,size,kind,section = sym('own_stream')
assert (size,kind,sections[section][1]) == (4,'OBJECT',8)
assert [sym(name)[0]-own for name in ('oo_w','oo_r','own_from_stream')] == [4,8,12]
assert refs('own_stream') == [
    '@own_stream = internal global ptr null, align 4',
    next(x.strip() for x in body('plat_ble_stream').splitlines() if 'store volatile ptr ' in x and 'ptr @own_stream,' in x),
    next(x.strip() for x in body('ble_app_midi_peek').splitlines() if 'load volatile ptr, ptr @own_stream,' in x),
    next(x.strip() for x in body('ble_app_midi_pop').splitlines() if 'load volatile ptr, ptr @own_stream,' in x)]
assert len(refs('plat_ble_stream')) == 1 and refs('plat_ble_stream')[0].startswith('define ')
assert 'plat_ble_stream' not in symbols and 'plat_ble_stream' not in dis
pop = body('ble_app_midi_pop')
assert re.findall(r'\bcall [^@%\n]*?(%[\w.]+)\(',pop) == ['%5']
for check in ['%1 = load volatile ptr, ptr @own_stream,', 'icmp eq ptr %1, null',
              '%4 = getelementptr inbounds nuw i8, ptr %1, i32 4',
              '%5 = load ptr, ptr %4,', 'call void %5()']:
    assert check in pop,check
uses = []
for name, reg in [('ble_midi_send_many',1),('ble_app_midi_peek',7),('ble_app_midi_pop',0)]:
    ins = machine(name)
    idx = instruction(ins,'<own_stream :')
    op,pc,raw = ins[idx]
    assert raw == struct.pack('<HI',0xffc0+reg,own).hex()
    uses.append(pc+2)
    if name == 'ble_midi_send_many':
        # The merged base also addresses oo_w / oo_r. No store at offset zero.
        assert [o for o,_,_ in ins[idx+1:] if 'r1' in o] == [
            'r3 = [r1+4]','r7 = [r1+8]','r7 = [r1+4]','r7 = [r1+4]','[r1+4] += 1']
    elif name == 'ble_app_midi_peek':
        assert ins[idx+1][0] == 'r4 = [r7+0]'
        assert [o for o,_,_ in ins[idx+1:] if o.startswith(('[r7','b[r7','h[r7'))] == [
            'b[r7+12] = r6','b[r7+12] = r0']
    else:
        assert [s for s,p,b in ins if re.match(r'(call|goto) r',s)] == ['call r0']
        # The pointer read in r1 is null for this linked image. Branch goes
        # to return, never dereferences s->pop and never calls any function.
        assert [x[2] for x in ins[idx+1:idx+9]] == [
            '0160','0a4c','0246','4220','8a4c','0149','1061','c000']
        assert ins[idx+6][0].startswith('if (r1 == 0) goto ')
        assert int(ins[idx+6][0].split(' : ')[1].split()[0],16) == ins[-1][1]
        assert ins[-1][2] == '0004'
        print('ELF + IR: only null own_stream, no linked plat_ble_stream.')
        for op,pc,code in ins[idx:idx+9]:
            print(f'{pc:08x} {code:12} {op}')
assert occurrences(own) == sorted(uses)

# Preserve the stock s_note_on proof and all cycle, coverage, and budget checks.
original = stack_ir.targets
def verified(irs):
    assert irs == units
    targets, stats = original(irs)
    candidates = targets['fls_erase']
    print('Generic fls_erase candidates:', sorted(candidates))
    assert 'card_gap_pump' in candidates
    targets['fls_erase'] = {'card_gap_pump'}
    print('Generic ble_app_midi_pop candidates:', sorted(targets['ble_app_midi_pop']))
    targets['ble_app_midi_pop'] = set()
    return targets, stats

stack_ir.targets = verified
runpy.run_path('tests/baukasten/stack.py',run_name='__main__')
