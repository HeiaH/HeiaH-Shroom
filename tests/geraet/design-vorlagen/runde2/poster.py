import runde2 as r
from PIL import Image
pairs=[(2,3),(5,6),(9,10)]
frames=[(r.screen(a),r.screen(b)) for a,b in pairs]
r.frame(526,793,r.cap)
r.label(13,14,'MYCEL   /   FADEN',r.white,r.cap,4,'l')
r.label(512,18,'01   >   02',r.white,r.cap,2,'r')
for i,(a,b) in enumerate(frames):
 y=41+i*250
 r.pic.paste(a,(12,y))
 r.pic.paste(b,(274,y))
 for x in (257,263):r.line(r.accent,x,y+114,x+5,y+119,x,y+124,w=2)
im=r.finalize().resize((1052,1586),Image.Resampling.NEAREST)
p=im.convert('P',palette=Image.Palette.ADAPTIVE,colors=16)
assert p.convert('RGB').tobytes()==im.tobytes()
p.save(r.ROOT / 'MYCEL-Wechsel.png',bits=4,optimize=True)
