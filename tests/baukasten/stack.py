#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Run from the root with app/build/loom[-card].elf, .dis and FM1B_OPT_IR=1."""
import sys
import re
from pathlib import Path

sys.path.insert(0, str(Path('base/tools').resolve()))
import stack_depth as sd
import stack_ir

elf = Path(sys.argv[1])
dis = elf.with_suffix('.dis').read_text()
units = [f.read_text() for f in sorted(elf.parent.rglob('*.opt.ll'))]
# The generated RAM code has lower addresses than the flash section.
flash, ram = dis.split('Disassembly of section .ram_text:')
dis = ram + '\n' + flash
functions = sd.parse(dis)
assert all(f['addr'] is not None for f in functions.values())

# The generic signature matcher also marks s_note_on as a possible target
# of its own DSP_FAR call. Narrow that edge only after checking both the
# final machine instructions and the optimized IR, failing on codegen changes.
block = dis.split('\ns_note_on:\n')[1].split('\n\n')[0]
ops = [line.split('\t')[-1].strip() for line in block.splitlines() if '\t' in line]
i = next(i for i, op in enumerate(ops) if '<synth_note_on :' in op)
assert int(ops[i].split(' = ')[1].split()[0]) == functions['synth_note_on']['addr']
assert ops[i].startswith('r3 = ') and ops[i+1:i+5] == [
    '[sp+8] = r3', 'r6 = [sp+8]', '[sp+4] = r1', '[sp] = r0']
assert all(re.match(r'r[0-5] = ', op) for op in ops[i+5:i+8])
assert ops[i+8] == 'call r6' and [op for op in ops if re.match(r'(call|goto) r', op)] == ['call r6']
body = (elf.parent/'unity.opt.ll').read_text().split('define internal void @s_note_on(')[1].split('\n}')[0]
assert 'store volatile ptr @synth_note_on,' in body and len(re.findall(r'call void %', body)) == 1
print('Verified DSP_FAR s_note_on -> synth_note_on in optimized IR and disassembly')
print('\n'.join(ops[i:i+9]))
original = stack_ir.targets


def confirmed(irs):
    targets, stats = original(irs)
    assert 'synth_note_on' in targets['s_note_on']
    targets['s_note_on'] = {'synth_note_on'}
    return targets, stats


stack_ir.targets = confirmed
r = sd.analyse(dis, sd.elf_words(str(elf)), units, {})
print('Notes', r['notes'], 'cycles', r['cycles'], 'overlaps', sd.STRADDLE)
assert not r['cycles'] and not sd.STRADDLE and not any(r['notes'].values()) and not r['ir_calls']['any']
print('main', r['main'][0], ' > '.join(r['main'][1]))
for lvl, n, path in r['irq']:
    print(lvl, n, ' > '.join(path))
second, path = r['depth']('core2_job')
second += r['frames']['fm1_cpu1_main']
print('core2_job with dispatch', second, ' > '.join(path))
print('nested IRQ', r['irq_total'])
assert r['main'][0] < 12288 and second < 4096 and r['irq_total'] < 7936
