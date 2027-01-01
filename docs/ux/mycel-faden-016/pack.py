# SPDX-License-Identifier: MPL-2.0
"""Pack a self-contained offline design study using MYCEL's own LCD masks."""
from pathlib import Path
import json,re
here = Path(__file__).resolve().parent
app = here.parents[2]/'app'
src = (app/'baukasten_faden.h').read_text()
signs = (app/'baukasten_signs.c').read_text()
nums = lambda line: [int(x,0) for x in line.split(',') if x.strip()]
icons = {k:nums(v) for k,v in re.findall(r'\[R3_(\w+)\]=\{([^}]+)\}',src) if k!='COUNT'}
chars = {chr(int(k)+32) if k.isnumeric() else k[1]:nums(v)
         for k,v in re.findall(r"\[(\d+|'.'-32)\]=\{([^}]+)\}",src.split("r3_letters[96][7]=",1)[1])}
def palette(name,n):
    part = signs.split('static const uint16_t '+name+'[',1)[1].split('};',1)[0]
    colors = ['#%02x%02x%02x'%tuple(map(int, a)) for a in re.findall(r'RGB\((\d+),(\d+),(\d+)\)',part)]
    assert len(colors)==n
    return colors
assert len(icons)==60 and len(chars)>=60
assert all(len(x)==15 for x in icons.values()) and all(len(x)==7 for x in chars.values())
hints = dict((k,[left,right,title,sign]) for k,left,right,title,sign in re.findall(
    r'\[TIP_(\w+)\]=\{"([^"]*)","([^"]*)","([^"]*)",R3_(\w+)\}', (app/'baukasten_hint.h').read_text()))
assert len(hints)==17 and all(h[3] in icons for h in hints.values())
pack = dict(hints=hints,icons=icons,chars=chars,tones=palette('ls_tone',30),degree=palette('bk_degree',9))
template=(here/'layout.in').read_text()
for key,file in [('STYLE','panel.css'),('RENDER','display.js'),('LOGIC','study.js')]:
    template=template.replace('/*'+key+'*/',(here/file).read_text().strip())
(here/'index.html').write_text(template.replace('/*ART*/',json.dumps(pack,separators=(',',':'))))
print('MYCEL Faden · %d signs, %d font masks, 3 tones, 17 hints' % (len(icons),len(chars)))
