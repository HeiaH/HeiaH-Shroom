# SPDX-License-Identifier: MPL-2.0
# Compile isolated extracts of the original solver with and without trace hooks.
import subprocess
from pathlib import Path
# In an isolated test directory with the two versions of the C file.
if not __debug__:
    raise RuntimeError('Assertions must be enabled')
src=Path('src')
cc=['gcc','-O2','-fdata-sections','-ffunction-sections','-Isrc/app','-Isrc/app/seq']
subprocess.run(cc+['-c','src/app/seq/seq.c','-o','seq.o'],check=True)
for v in ['B','tie']:
 code=Path(v+'.c').read_text().split('/* Never silently')[0]
 for trace in [0,1]:
    fn=v+str(trace)
    c=code
    if trace:
        for old,new in [
          ('        int total=0, end=left+span;', '        int maxw[12]={0}; int total=0, end=left+span;'),
          ('            total+=weight;', '            if (weight>maxw[s->note[0]%12]) maxw[s->note[0]%12]=weight;\n            total+=weight;'),
          ('            /* '+'B:', '            int before=fit[bar][i];\n            /* '+'B:'),
          ('\n        }\n    }\n    if (!any)', '''
            int m3=(root+3)%12, M3=(root+4)%12;
            printf("W %d %d %d %d %d %d %d %d %d %d %d %d\\n",style,bar,i+1,root,q,w[m3],w[M3],maxw[m3],maxw[M3],before,fit[bar][i],total);
        }
    }
    if (!any)'''),
          ('    return degrees;','    printf("S %d %d\\n",style,best);\n    return degrees;')]:
            assert c.count(old)==1,old
            c=c.replace(old,new)
    driver='''#include <stdio.h>
#include "harmony.h"
static step_t line[128];
static const step_t *ui_step(const tpat_t *p,int j){if(j<0 || j>=tp_len(p)) __builtin_trap();return line+j;}
'''+c+'''
int main(void){
 int n,root,minor,bass;
 while(scanf("%d%d%d%d",&n,&root,&minor,&bass)==4){
 tpat_t tp={.nst=n};
 for(int i=0;i<n;++i){int pitch,q;if(scanf("%d%d",&pitch,&q)!=2)return 2;
 line[i]=(step_t){.note={pitch},.len=step_len_code(q)};
 if(pitch && step_len_q(line[i].len)!=q)return 3;}
 for(int j=0;j<4;j++){
    int color[]={0,5,2,4};
    hm_block_t key={minor?2:0,root,color[j],n<32?1:2,0};
    key.degrees=hz_solve(&tp,key,bass,j);
    printf("P %d %u ",j,key.degrees);
    for(unsigned b=0;b<sizeof key;b++)printf("%02x",((unsigned char*)&key)[b]);
    unsigned prev=0;
    for(unsigned k=0;k<8 && (key.degrees>>(4*k));k++){
       int ch=hm_chord(key,k);prev=hm_voicing(ch,prev,HV_AUTO);printf(" %d:%08x",ch,prev);
    }
    puts("");
 }
 puts("END");
 }
}
'''
    Path(fn+'.c').write_text(driver)
    subprocess.run(cc+['-Wall','-Wextra','-Werror',fn+'.c','seq.o','-Wl,--gc-sections','-lm','-o',fn],check=True)

import json
C=json.load(open('out/cases.json'))
def frame(c):
 t=[0]*c['n']*2
 for j,d,p in c['events']:t[j*2:j*2+2]=[p,d*4]
 return ' '.join(map(str,[c['n'],9*c['minor'],c['minor'],c['bass']]+t))+'\n'
def solve(exe,cases):
 lines=subprocess.check_output(['./'+exe],input=''.join(map(frame,cases)),text=True)
 return [x.strip().splitlines() for x in lines.split('END')[:-1]]
def values(z):
 a=[int(x.split()[2]) for x in z if x.startswith('P ')]
 if a[2]==a[0]:a[2]=0
 return a
if __name__=='__main__':
 O=json.load(open('out/offers.json'));old={k:v for ver,k,v in O if ver=='B'}
 new=[]
 for c,b,t,bt,tt in zip(C,solve('B0',C),solve('tie0',C),solve('B1',C),solve('tie1',C),strict=True):
    assert [l for l in tt if l.startswith('P ')]==t
    assert values(b)==old[c['id']]
    if '07-loop-tie' in c['id']:
        print(c['id'],values(b),'->',values(t))
        for s in range(4):
            rows=[l.split() for l in tt if l.startswith('W '+str(s)+' ')]
            assert set(int(l[-1]) for l in rows if l[2]=='0')=={16}
            assert set(int(l[-1]) for l in rows if l[2]=='1')=={0}
    else:assert t==b and bt==tt,c['id']
    new.append(['tie',c['id'],values(t)])
 Path('out/offers.json').write_text(json.dumps([r for r in O if r[0]!='tie']+new))
 print('84 unaffected cases x four styles identical including trace, four cases now assigned to window 1')

# SPDX-License-Identifier: MPL-2.0
from itertools import product
from collections import Counter
cases=[]
for n,delta,length,minor,bass in product(range(16,129,16),(1,2),(1,2,3,4,5,8,12),range(2), range(2)):
    pc=72 if minor else 76
    cases.append(dict(events=[[n-delta,length,pc-(36 if bass else 0)]],n=n,bass=bass,minor=minor))
counts=Counter()
for case,old,new in zip(cases,solve('B1',cases),solve('tie1',cases),strict=True):
    n=case['n'];span=8 if n==16 else 16
    j,gate,_=case['events'][0];delta=n-j
    if gate<=delta:
        assert old==new
        counts['ends at or before beat one']+=1
        continue
    for style in range(4):
        rows=[l.split() for l in new if l.startswith('W '+str(style)+' ')]
        assert len(rows)==7*n//span
        for row in rows:
            window=int(row[2])
            expected= (min(span+delta,gate)*2+6 if not window else
                       max(gate-delta-span,0)*2+6 if window==1 and gate>span+delta else 0)
            assert int(row[-1])==expected,(case,row,expected)
        assert not any(int(l.split()[-1]) for l in old if l.startswith('W '+str(style)+' '))
    counts['tied over beat one']+=1
print(len(cases),'mono inputs x 4 styles, 16..128 steps, C major and A minor, melody and bass')
for k,v in sorted(counts.items()):print(k,v)
print('All edge weights agree. Non-crossing inputs unchanged.')

def run(e,chunk):
    f=''
    for n,delta,length in chunk:
        line=['0 0']*n
        line[-delta]='76 '+str(length)
        f+=f'{n} 0 0 0 '+' '.join(line)+'\n'
    return subprocess.check_output(['./'+e],input=f,text=True).split('END')[:-1]
cases=list(product(range(16,129,16),(1,2),(-1,0,1)))
cases=[(n,d,4*d+k) for n,d,k in cases]
for case,old,new in zip(cases,run('B1',cases),run('tie1',cases),strict=True):
    n,d,q=case
    if q<=4*d:
        assert old==new
    else:
        first=[l.split() for l in new.splitlines() if l.startswith('W ') and l.split()[2]=='0']
        assert len(first)==28 and all(int(row[-1])==2*(d+1)+6 for row in first)
print(len(cases),'quarter-step boundaries, 4 styles: ending one quarter-step before, on and after the downbeat passed')
