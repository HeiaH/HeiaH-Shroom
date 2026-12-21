# SPDX-License-Identifier: MPL-2.0
"""From the repository root, pass the build directory (or an archive with .dis and .opt.ll)."""
import functools,inspect,re,sys,tarfile
from pathlib import Path
sys.path.insert(0,str(Path('base/tools').resolve()))
import stack_depth as sd, stack_ir
root=Path(sys.argv[1])
if root.is_dir():
    data={f.name:f.read_text() for f in root.rglob('*.opt.ll')}
    d=(root/Path(sys.argv[2]).with_suffix('.dis').name).read_text()
else:
    with tarfile.open(root) as f:
        data={m.name:f.extractfile(m).read().decode() for m in f if m.name.endswith(('.opt.ll','.dis'))}
    d=data.pop(Path(sys.argv[2]).with_suffix('.dis').name)
irs=list(data.values())
# Recognise this compiler's masked four-way jump in tp_info_par only.
# Validate the mask, the load, the table address and every target.
def check_tp(text):
    body=text.split('\ntp_info_par:\n')[1].split('\nslot_info:\n')[0]
    seq=[m for ln in body.splitlines() if (m:=sd.INS.match(ln))]
    targets={int(m[1],16) for m in seq}
    for i,m in enumerate(seq):
        if m[3].strip()!='goto r0': continue
        if seq[i-3][3].strip()!='r0 = r0 & 0x3': continue
        assert seq[i-1][3].strip()=='r0 = [r1+r0<<2]'
        start=int(seq[i-2][3].strip().split()[2])
        assert seq[i-2][3].strip().startswith('r1 = ')
        assert start==int(m[1],16)+len(bytes.fromhex(m[2]))
        assert start+16 in targets
        data=b''.join(bytes.fromhex(t[2]) for t in seq if start<=int(t[1],16)<start+16)
        assert len(data)==16
        entries=[int.from_bytes(data[o:o+4],'little') for o in range(0,16,4)]
        assert start+16 in entries and set(entries)<=targets
        assert all(v<start or v>=start+16 for v in entries)
        print('tp_info_par, r0 & 3, 4 validated word targets at',hex(start),[hex(v) for v in entries])
        real=sd.word_table_end
        def masked(last,load,at):
            if at==int(m[1],16):return start+16
            return real(last,load,at)
        sd.word_table_end=masked
        return
check_tp(d)

print('Without ordering, functions with no decoded instruction:',sum(v['addr'] is None for v in sd.parse(d).values()))
text,ram=d.split("Disassembly of section .ram_text:")
d=ram+"\n"+text
fn=sd.parse(d)
print("After ordering, functions with no decoded instruction:",sum(v["addr"] is None for v in fn.values()))
block=d.split('\ns_note_on:\n')[1].split('\n\n')[0]
ops=[ln.split('\t')[-1].strip() for ln in block.splitlines() if '\t' in ln]
idx=next(i for i,v in enumerate(ops) if '<synth_note_on :' in v)
assert int(ops[idx].split(' = ')[1].split()[0])==fn['synth_note_on']['addr']
assert ops[idx].startswith('r3 = ') and ops[idx+1:idx+3]==['[sp+8] = r3','r6 = [sp+8]']
assert ops[idx+3:idx+5]==['[sp+4] = r1','[sp] = r0'] and ops[idx+8]=='call r6'
assert all(re.match(r'r[0-5] = ',v) for v in ops[idx+5:idx+8]) and [v for v in ops if re.search(r'^(call|goto) r',v)]==['call r6']
body=data['unity.opt.ll'].split('define internal void @s_note_on(')[1].split('\n}')[0]
assert 'store volatile ptr @synth_note_on,' in body and len(re.findall(r'call void %',body))==1
print('s_note_on, verified indirect call target in ELF disassembly and IR')
print('\n'.join(ops[idx:idx+9]))
raw=stack_ir.targets
def exact(irs):
    targets,stats=raw(irs)
    print('Original targets',sorted(targets['s_note_on']))
    assert 'synth_note_on' in targets['s_note_on']
    targets['s_note_on']={'synth_note_on'}
    return targets,stats
stack_ir.targets=exact
r=sd.analyse(d,sd.elf_words(sys.argv[2]),irs,{'action_run':2})
print('notes',r['notes'],'cycles',r['cycles'],'table overlaps',sd.STRADDLE)
assert not r['cycles'] and not sd.STRADDLE and not any(r['notes'].values()) and not r['ir_calls']['any']
depth=inspect.getclosurevars(r['depth']).nonlocals['depth']
callers=inspect.getclosurevars(depth).nonlocals['callees']
def through(target):
    # Restrict the search to paths that actually reach this entry.
    parents={}
    for f in fn:
        for c in callers(f):parents.setdefault(c,set()).add(f)
    todo,keep=[target],{target}
    while todo:
        for f in parents.get(todo.pop(),()):
            if f not in keep:keep.add(f);todo.append(f)
    @functools.lru_cache(None)
    def reach(f):
        if f==target:return r['depth'](f)
        nxt=callers(f)
        children=[reach(g) for g in sorted(nxt) if g!=f and g in keep]
        best,path=max(children,default=(0,[]))
        if not best:return 0,[]
        levels=1 if f not in nxt else {**sd.BOUNDS,'action_run':2}[f]
        return best+levels*r['frames'][f],[f]+path
    return reach('_start')
def report(what,result):
    print(what,result[0],'>'.join(result[1]))
report('main',r['main'])
print('irq',r['irq_total'])
for lvl,d,p in r['irq']:report(lvl,(d,p))
print('cpu1 dispatch frame',r['frames']['fm1_cpu1_main'])
print('core2_job plus fm1_cpu1_main frame',r['depth']('core2_job')[0]+r['frames']['fm1_cpu1_main'])
for k in ['hz_offer','hz_solve']:
    print('frame',k,r['frames'][k])
    report('via '+k,through(k))
    assert 0<through(k)[0]<=r['main'][0]
