# Claude, 0.4.61: sort the strings text_scan.py printed by kind (hint/toast/sentence/label/table/system).
# usage: python3 docs/flash/061-symbole/classify.py STRINGS.tsv OUT.tsv   (from the repository root)
import re,glob,collections,sys
src={}
files=glob.glob('app/*.c')+glob.glob('app/seq/*.c')+glob.glob('app/dsp/*.c')
for f in files:
    s=open(f,errors='ignore').read()
    s=re.sub(r'/\*.*?\*/',lambda m:' '*len(m.group(0)),s,flags=re.S); s=re.sub(r'//[^\n]*','',s)
    # join adjacent literals
    for m in re.finditer(r'(?:"(?:[^"\\\n]|\\.)*"\s*)+',s):
        lit=''.join(re.findall(r'"((?:[^"\\\n]|\\.)*)"',m.group(0)))
        try: lit=bytes(lit,'latin1').decode('unicode_escape')
        except Exception: pass
        pre=s[max(0,m.start()-60):m.start()]
        c=re.findall(r'(\w+)\s*\([^()]*$',pre)
        call=c[-1] if c else '='
        for part in lit.split('\0'):
            src.setdefault(part,set()).add((f.split('/')[-1],call))
rows=[l.rstrip('\n').split('\t',4) for l in open(sys.argv[1])]
def cat(t,o,calls):
    cs={c for _,c in calls}
    fs={f for f,_ in calls}
    if re.search(r'https?:|%[0-9.]*[dsxuc]|\.json|\.wav|\.fwsc|/',t): return 'system'
    if fs and fs<= {'host.c','web.c','lcard.c','sfz.c','lmulti.c','bt.c','midicc.c','engine.c','samples.c','project.c','lproj.c','plat_loom.c','res.c','cuts.c','lz.c','render.c'} and not cs&{'say','say_no','ui_say'}: return 'system'
    if '|' in t: return 'hint'
    if cs&{'say','say_no','say_as','ui_say','ask','sp_msg'}: return 'toast'
    if len(t)>=20 and ' ' in t: return 'sentence'
    if o!='-' and not o.startswith('.L'): return 'table'
    return 'label'
agg=collections.defaultdict(lambda:[0,0]); out=[]
for sec,a,n,o,t in rows:
    calls=src.get(t) or src.get(t.strip()) or set()
    if not calls and o=='-':
        # substring match
        pass
    k=cat(t,o,calls)
    if o!='-' and not o.startswith('.L') and not calls and not re.search(r'[a-z]{3}',t): k='binary?'
    agg[(sec,k)][0]+=int(n); agg[(sec,k)][1]+=1
    out.append((sec,k,int(n),o,t,','.join(sorted({f+':'+c for f,c in calls}))[:80]))
for k,v in sorted(agg.items()): print(k,v)
with open(sys.argv[2],'w') as w:
    for r in out: w.write('\t'.join(map(str,r))+'\n')
