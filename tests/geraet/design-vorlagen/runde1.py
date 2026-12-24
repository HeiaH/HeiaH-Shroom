#!/usr/bin/env python3
"""MYCEL · Entwürfe 01–03. Offline mit Python 3 und Pillow ausführen.
Alle Koordinaten in Displaypixeln. Keine Einlesefunktion für fremde Bilder.
Als PNG mit exakt den aus RGB565 expandierten Kanalwerten ausgegeben.
"""
from pathlib import Path
from math import pi, sin, cos
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parent
KEYS = (1,2,3,5,6,8,9,10,12,13,15)   # Anzahl weißer Tasten links von jeder schwarzen
TRACK = ('drum','bass','chord','cloud','notes','keys','pluck','spark')
DRUM = ('kick','drum','closed','open','clap','tom','short','conga','shaker','string','bell')
VIEWS = ('A02','A03','A05','A06')
HITS = ((0,4,8,12),(4,12),(),(),(),())
KNOB = ((144,212,255),(115,240,162),(255,209,42),(255,109,40))
# Eigene 5x7-Schrift, zeilenweise in den unteren fünf Bits, Seitenlager entfernt.
BITS = {
'A':'0e11111f111111','B':'1e11111e11111e','C':'0f10101010100f','D':'1e11111111111e',
'E':'1f10101e10101f','F':'1f10101e101010','G':'0f10101311110f','H':'1111111f111111',
'I':'07020202020207','J':'0701010111110e','K':'11121418141211','L':'1010101010101f',
'M':'111b1515111111','N':'11191915131311','O':'0e11111111110e','P':'1e11111e101010',
'Q':'0e11111115120d','R':'1e11111e141211','S':'0f10100e01011e','T':'1f040404040404',
'U':'1111111111110e','V':'11111111110a04','W':'1111111515150a','X':'11110a040a1111',
'Y':'11110a04040404','Z':'1f01020408101f','0':'0e11111111110e','1':'02060202020207',
'2':'0e11010204081f','3':'1e01010601011e','4':'02060a121f0202','5':'1f10101e01011e',
'6':'0e10101e11110e','7':'1f010202040808','8':'0e11110e11110e','9':'0e11110f01010e',
'+':'0004041f040400','-':'0000000f000000','/':'01010204081010','.':'00000000000303',
':':'00030300030300',' ':'00000000000000','>':'00040201020400','|':'01010101010101',
}
FONT = {k:bytes.fromhex(v) for k,v in BITS.items()}
contrast_checks = []
def rgb(c):
    return tuple(bytes.fromhex(c)) if isinstance(c,str) else c

def expand(v,n):
    q=v>>(8-n)
    return (q<<(8-n)) | (q>>(2*n-8))

def quant(c):
    return tuple(expand(a,b) for a,b in zip(rgb(c),(5,6,5)))

def light(c):
    def linear(v):
        s=v/255
        return s/12.92 if s<=.04045 else ((s+.055)/1.055)**2.4
    return sum(v*linear(u) for v,u in zip((.2126,.7152,.0722),quant(c)))

def frame(w,h,c):
    global pic,pen
    pic=Image.new('RGB',(w,h),rgb(c))
    pen=ImageDraw.Draw(pic)

def finalize():
    table=[expand(v,n) for n in (5,6,5) for v in range(256)]
    out=pic.point(table)
    assert all(quant(c)==c for _,c in out.getcolors(65536))
    return out

def box(x,y,w,h,c,r=0):
    if w<1 or h<1: return
    p=(x,y,x+w-1,y+h-1)
    if r: pen.rounded_rectangle(p,r,fill=rgb(c))
    else: pen.rectangle(p,fill=rgb(c))

def line(c,*xy,w=1):
    pen.line(xy,fill=rgb(c),width=w)

def poly(c,*xy):
    pen.polygon(xy,fill=rgb(c))

def dot(x,y,r,c,h=None):
    h=r if h is None else h
    pen.ellipse((x-r,y-h,x+r,y+h),fill=rgb(c))

def circle(x,y,r,c,width=1):
    pen.ellipse((x-r,y-r,x+r,y+r),outline=rgb(c),width=width)

def label(x,y,s,fg,bg,size=1,anchor='m',pad=1):
    # Vier Schnitte derselben schmalen Schrift, mit Kontrastprotokoll.
    sx,sy,fat={1:(1,1,0),2:(1,1,1),3:(1,2,1),4:(2,2,0)}[size]
    a,b=sorted((light(fg),light(bg)))
    ratio=(b+.05)/(a+.05)
    contrast_checks.append(ratio)
    assert ratio>=4.5,(s,fg,bg,ratio)
    def wid(ch):
        return max(FONT[ch]).bit_length() or 3
    gap=pad+fat
    width=sum(wid(ch)*sx+gap for ch in s)-pad
    x-={'m':width//2,'l':0,'r':width-1}[anchor]
    assert 0<=x and x+width<=pic.width and 0<=y and y+sy*7<=pic.height,(x,y,s,width)
    for ch in s:
        ww=wid(ch)
        for i,row in enumerate(FONT[ch]):
            for j in range(ww):
                if row & (1<<(ww-1-j)): box(x+j*sx,y+i*sy,sx+fat,sy,fg)
        x+=ww*sx+gap

# Reglerfarben ausschließlich für die vier Felder am unteren Rand.
def inks(variant):
    global style,bg,panel,ink,muted,edge,ghost,accent,on,cap,white,guide,shade
    style=variant
    bg,panel,ink,muted,edge,ghost,accent,on,cap,white,guide,shade={
        1:('e6e8df','fffef6','101e20','405653','b5bdb1','d4d6c9','006756','ffffff','193436','fffef6','73928b','9ba8a0'),
        2:('14182a','222a43','faf5e8','c3c9dc','48506c','303952','e9adff','261438','0d1021','fffaf2','9c9ecd','090d1e'),
        3:('dfe1e1','fafafa','111422','383e51','a4aab3','c5c9cd','4331b9','ffffff','151722','fafafa','73758b','a0a2ad')
    }[variant]

def mark(x,y,kind,c,back,s=1):
    """Eigene Piktogramme im 15er Raster, Mittelpunkt x,y."""
    def b(X,Y,W,H,col=c,r=0): box(x+X*s,y+Y*s,W*s,H*s,col,r*s)
    def l(*xy,w=1,col=c): line(col,*[(x if i%2==0 else y)+v*s for i,v in enumerate(xy)],w=w*s)
    def d(X,Y,R,col=c,H=None): dot(x+X*s,y+Y*s,R*s,col,None if H is None else H*s)
    if kind=='drum':
        l(-7,-7,-2,-4, w=2); l(7,-7,2,-4,w=2)
        b(-7,-2,15,10,r=3); b(-5,1,11,4,back)
        b(-3,1,1,4);b(2,1,1,4);b(-5,-1,11,1,back)
    elif kind=='bass':
        l(-7,2,-6,-2,-4,-5,-2,-5,0,0,2,5,4,5,6,2,7,-2,w=2)
    elif kind=='chord':
        for i in range(3):
            X=-5+i*5
            b(X-1,-6,2,11);d(X-2,5,2)
        b(-6,-7,12,2)
    elif kind=='cloud':
        d(-4,2,3);d(0,-1,5);d(4,1,3);b(-4,1,9,5)
        d(-4,2,1,back);d(0,-1,3,back);d(4,1,1,back);b(-4,1,9,3,back)
    elif kind=='notes':
        b(-4,-4,2,10);b(5,-6,2,10);l(-4,-4,6,-6,w=3);d(-5,5,2);d(4,3,2)
    elif kind=='keys':
        b(-7,-6,15,13,r=1)
        for X in [-3,1,4]: b(X,-5,1,11,back)
        for X in [-4,3]: b(X,-5,3,6,back)
    elif kind=='pluck':
        l(-7,6,2,6,7,-6,-7,-3,-7,6,w=2)
        for i in (0,3,6): b(-5+i,-3,1,9)
    elif kind=='spark':
        for X,Y,R in [(-2,1,6),(5,-5,2),(5,5,2)]:
            for j in range(-R,R+1):
                a=round(R*(1-abs(j)/R)**3)
                b(X-a,Y+j,2*a+1,1)
    elif kind=='kick':
        d(0,-1,6);d(0,-1,4,back);d(0,-1,2)
        b(-6,3,2,3);b(5,3,2,3);b(-7,5,3,2);b(5,5,3,2)
    elif kind in ('closed','open'):
        top=-3 if kind=='closed' else -6
        b(0,top-1,1,12-top-8)
        for Y in (top,0):
            b(-5,Y,11,1);b(-7,Y+1,15,1)
        l(-4,6,0,3,4,6)
    elif kind in ('clap','hand'):
        b(-5,-1,10,9,r=3)
        for j,Y in enumerate((-5,-7,-5,-3) if kind=='clap' else (-7,-1,0,1)):
            b(-5+j*3,Y,2,4-Y,r=1)
        l(3,5,7,0,w=2)
        if kind=='clap':b(-7,-7,1,2);b(4,-7,1,2);b(6,-5,2,1)
    elif kind in ('tom','short','conga'):
        H=8 if kind=='short' else 12
        b(-6,-6,13,H,r=3);b(-4,-4,9,H-4,back); b(-5,-3,11,1)
        if kind=='tom':b(-5,4,2,4);b(4,4,2,4)
        if kind=='conga':b(-3,4,7,4);b(-1,4,3,2,back)
    elif kind=='shaker':
        l(-6,7,1,0,w=3);d(2,-2,5);l(-1,-5,5,1,w=2,col=back)
    elif kind=='string':
        b(-7,-6,2,13);b(6,-6,2,13);b(-5,4,11,2);l(-4,-5,4,2,w=2)
    elif kind=='bell':
        b(-1,-7,3,3);l(-6,5,-2,-4,2,-4,6,5,-6,5,w=2);b(-1,6,3,2)
    elif kind=='metro':
        l(-6,6,-2,-6,1,-6,5,6,-6,6,w=2);l(-1,2,6,-5,w=2);d(6,-5,1)
    elif kind=='level':
        b(-7,-2,4,5);l(-4,-2,0,-6,0,6,-4,2,-4,-2,w=2)
        b(3,-2,1,5);b(6,-5,2,11)
    elif kind=='length':
        b(-7,-4,15,2);b(-7,-6,2,6);b(6,-6,2,6)
        for i in range(4): b(-7+4*i,2,3,4)
    elif kind=='swing':
        for i in range(3):d(-6+i*6,2 if i!=1 else -3,2)
        b(-3,-1,1,1);b(3,-1,1,1)
    elif kind in ('pattern','groove'):
        for j in range(4):
            for i in range(4):
                if kind=='pattern' or i in ((0,2),(1,),(0,3),(2,))[j]:
                    b(-7+i*4,-7+j*4,3,3)
    elif kind=='speed':
        for j,h in enumerate([4,7,11,15]):b(-7+j*4,7-h+1,3,h)
    elif kind=='force':
        for j in (-1,1):l(6*j,-1,0,-6,-6*j,-1,w=2)
        b(-1,-4,3,10);b(-6,6,13,2)
    elif kind=='chance':
        b(-7,-7,15,15,r=3);b(-5,-5,11,11,back,1)
        for j in [-3,0,3]:d(j,j,1)
    elif kind=='pitch':
        l(-4,-3,0,-7,4,-3,w=2);l(-4,3,0,7,4,3,w=2);b(-1,-6,2,13)
        b(-7,-1,15,2)
    elif kind=='fx':
        l(-6,5,-6,-6,6,-6,6,6,-2,6,-2,-2,2,-2,2,2,w=2)
    elif kind=='arp':
        for j in range(3):b(-7+5*j,4-5*j,5,3)
    elif kind=='menu':
        for j in range(3):b(-7,j*5-6,3,3);b(-2,j*5-6,10,3)
    else: raise ValueError(kind)

def fungus(x,y,s=1,fill=None,flesh=None,cut=None):
    """MYCEL. Kontur, Lamellen, Spots, Augen und Fuß als kurze Pixelspannen."""
    a=fill or accent
    f=flesh or ink
    e=cut or bg
    def px(X,Y,W,H,col,r=0):box(x+s*X,y+s*Y,s*W,s*H,col,s*r)
    px(-4,-12,9,12,f,3);px(-5,-4,11,4,f,2)
    for u in (-2,2):px(u,-7,1,3,e)
    px(-1,-3,3,1,e)
    px(-9,-10,19,2,e,1)
    for j,r in enumerate((3,5,6,7,8,9,9,10,10,10,9)):
        px(-r,j-19,2*r+1,1,a)
    if style==2 and s>1:
        for i,offset in enumerate((6,5,4,2,0,-2)):
            px(offset,-16+i, (7,8,9,9,10,10)[i]-offset+1,1,'cb8cec')
        px(-8,-11,17,1,'bb7bd5')
    for u,v,z in [(-6,-14,3),(-2,-18,2),(3,-16,3),(0,-12,2)]:
        px(u,v,z,z,e if f==a else (white if style==3 else f),1)
    px(-8,-10,17,1,e)
    for u in (-6,-3,0,3,6):px(u,-10,1,1,a)
    if style==2 and s>1:
        px(-3,-8,7,1,'c3c9dc')
        px(-3,-3,1,1,a);px(3,-3,1,1,a)
        px(-2,-3,1,1,e);px(2,-3,1,1,e);px(-1,-3,3,1,f);px(-1,-2,3,1,e)

def button(x,y,word,w=42,h=18):
    left=x-w//2; top=y-h//2
    if style==2:box(left-1,top-1,w+2,h+1,edge,7)
    box(left,top,w,h-1,cap,(6,6,2)[style-1])
    label(x,y-4,word,white,cap,2)

def status(view):
    seq=view in ('A05','A06')
    second=view in ('A03','A06')
    running=view=='A05'
    surface=bg
    if style==3:box(0,26,240,1,ink)
    if style==2:line(ghost,7,26,232,26)
    box(6,4,35,19,accent,(6,10,2)[style-1])
    mark(15,13,'drum',on,accent)
    label(31,10,'T1',on,accent)
    button(66,14,'SEQ' if seq else 'HOME',42,19)
    # Stapel aus zwei Karten als sichtbarer zweiter Zustand
    if second:
        for i in (92,99):
            line(ink,i,8,i+5,13,i,18,w=2)
    else:line(muted,93,8,98,13,93,18,w=2)
    dot(115,16,3,ink,2);box(117,7,2,10,ink);line(ink,118,8,122,10,w=2)
    label(138,7,'120',ink,surface,3)
    label(174,5,'1/4',ink,surface,1)
    for j in range(4):
        x=159+8*j
        box(x,15,6,5,ink if j==(2 if running else 0) else edge,1)
    if running: poly(ink,201,6,212,13,201,20)
    else: box(201,8,11,11,ink,1)
    circle(227,13,6,muted,2)

def knobs(view):
    if view=='A03':
        # Nichts zu drehen auf der HOME-Karte
        for i in range(4):
            x=30+60*i
            circle(x,211,10,edge,2)
            box(x-1,203,3,4,edge)
        return
    items={
        'A02':('metro length swing level','Tempo Length Swing Level',None),
        'A05':('pattern length speed swing','Pattern Length Speed Swing',None),
        'A06':('force length chance pitch','Force Length Chance Pitch',('80','0','100','0'))
    }
    symbols,words,values=items[view]
    for i,(name,short,c) in enumerate(zip(symbols.split(),words.upper().split(),KNOB)):
        x=30+i*60
        if style==1:
            dot(x,201,16,ink)
            dot(x,201,15,c)
            if values:label(x,195,values[i],ink,c,3)
            else:mark(x,201,name,ink,c,1)
            label(x,223,short,ink,bg,2)
        if style==2:
            if i:line(edge,x-30,191,x-30,231)
            circle(x,203,16,c,2)
            box(x-6,216,13,4,bg)
            dot(x,217,1,c)
            if values: label(x,196,values[i],white,bg,3)
            else:mark(x,203,name,c,bg)
            label(x,224,short,ink,bg)
        if style==3:
            box(x-28,184,57,53,cap,2)
            box(x-24,188,49,30,c,1)
            if values:
                mark(x-13,203,name,cap,c)
                label(x+10,197,values[i],cap,c,3)
            else: mark(x,202,name,cap,c,1)
            label(x,224,short,white,cap)

def playkeys(top=144):
    # Die Hand spielt die Tastatur. Beim zweiten Druck wird diese Legende ersetzt.
    y=top
    box(4,y+1,232,34,cap if style!=2 else panel,(7,8,2)[style-1])
    mark(15,y+19,'hand',white,cap)
    mark(31,y+12,'notes',white,cap)
    for i in range(16):
        x=40+12*i
        box(x,y+6,11,24,white,1)
    for i in KEYS:
        box(36+i*12,y+4,8,16,cap,1)

def pads(x,y,w,selected=False):
    # 16 Noten, darunter die acht Patternplätze
    for j in range(16):
        box(x+(j%4)*w,y+(j//4)*w,w-1,w-1,
            ('49958b','ac74c7','8076d5')[style-1] if selected else edge,1 if w>4 else 0)
    for j in range(8):
        box(x+(j%4)*w,y+4*w+3+(j//4)*w,w-1,w-1,
            (on if selected else ink) if j==0 else
            ('49958b','ac74c7','8076d5')[style-1] if selected else edge)

def home_1():
    # Ein Instrument im Fokus. Rechts bleiben alle acht Noten- und Patternfelder sichtbar.
    box(6,30,95,109,accent,12)
    label(17,40,'01',white,accent,2,'l')
    for j in range(3):box(78+4*j,44-j*2,2,3+j*2,white)
    # Pilz mit Trommel, zwei Sticks und Spannböckchen
    fungus(53,86,2,white,white,accent)
    for u in (-1,1):
        line(white,53+19*u,84,53+29*u,72,w=3)
        dot(53+29*u,71,2,white)
    box(29,84,49,25,white,5)
    box(32,87,43,3,accent,1); box(32,94,43,11,accent,2)
    for i in range(4):
        l=34+10*i
        line(white,l,95,l+5,103,l+10,95,w=2)
    label(53,119,'DRUMS',white,accent,2,pad=2)
    for i in range(8):
        x=106+(i%2)*65
        y=30+(i//2)*28
        c=accent if not i else panel
        fg=on if not i else ink
        box(x,y,62,25,c,6)
        mark(x+12,y+12,TRACK[i],fg,c)
        for j in range(16):
            a=x+26+4*(j%4); b=y+5+4*(j//4)
            box(a,b,3,3,'59a192' if not i else edge,1)
        for j in range(8):
            box(x+49+4*(j%2),y+5+4*(j//2),3,3,fg if j==0 else ('59a192' if not i else edge))
    playkeys()

def home_2():
    # Vier Paare an einem Myzel. Die Spur ist mit dem Stiel verbunden.
    for flip in (False,True):
        def pt(x): return 239-x if flip else x
        for j in range(4):
            x=pt(8);y=32+j*27
            focus=(not flip and not j)
            col=accent if focus else guide
            i=j+(4 if flip else 0)
            line(col,pt(52),y+11,pt(62+4*j),y+11,pt(94),96+4*j,pt(108),97)
            dot(pt(60+4*j),y+11,2,col)
            if j in (0,3):dot(pt(66),y+6,1,col)
            face=accent if focus else panel
            box(186 if flip else 6,y,48,24,face,12)
            mark(pt(19),y+11,TRACK[i],on if focus else ink,face)
            pads(pt(48) if flip else 32,y+2,3,focus)
    for j in range(10):
        end=79+9*j
        line(guide,120,95,end,122,end-6+j,133)
        dot(end-6+j,133,1+j%2,guide)
    for x,y,r in ((102,39,1),(134,38,2),(120,34,1),(81,50,1),(154,52,1),(166,39,2),(91,124,1)):
        dot(x,y,r,guide)
    mark(83,39,'spark',ink,bg)
    mark(152,40,'spark',ink,bg)
    fungus(119,103,3,accent,ink,bg)
    for x in (81,158):fungus(x,112,1,guide,ink,bg)
    playkeys()

def home_3():
    # Rücken eines Leporellos. Eine geöffnete Spur ist am Einschnitt erkennbar.
    label(7,37,'DRUMS',ink,bg,4,'l',2)
    fungus(221,54,1,accent,ink,bg)
    for i in range(16):
        x=88+7*i+i//4*3
        box(x,38 if i%4==0 else 43,4,11 if i%4==0 else 2,ink if i%4==0 else guide,1)
    for i,k in enumerate(TRACK):
        x=5+29*i
        face=accent if i==0 else panel
        fg=on if i==0 else ink
        box(x,61,26,76,face,2)
        label(x+13,67,str(i+1),fg,face,2)
        mark(x+13,88,k,fg,face)
        pads(x+5,105,4,i==0)
        if i==0: poly(face,x+7,136,x+18,136,x+12,142)
    playkeys()

def shortcuts(y):
    for i,k in enumerate(('menu','arp','fx')):
        x=27+79*i
        button(x,y,('SEL','ARP','FX')[i],40,20)
        mark(x+33,y-1,k,ink,bg)

def keybed(y,bh,wh,home=False):
    """Oben 3+2+3+2+1. Jeder Zeiger trifft das Zentrum einer schwarzen Taste."""
    # Schwarze Tasten entzerrt. Kein Zeichen steht auf dem Rand seines Nachbarn.
    signs=(15,34,53,76,95,118,137,156,179,198,222)
    bottom=y+bh
    for i in range(16):
        x=8+i*14
        body=white if not home or i<2 else (edge if style==2 else ghost)
        box(x,bottom-7,13,wh+7,shade,2)
        box(x,bottom-7,13,wh+6,body,2)
        if home:
            if i<2:box(x+3,bottom+wh-7,7,3,cap,1)
        elif not i%4:
            box(x+2,bottom+2,9,wh-5,accent if style!=2 else cap,2)
            if not i:dot(x+6,bottom+wh//2,2,on if style!=2 else white)
        else:box(x+5,bottom+wh-8,3,3,guide)
    for i,k in enumerate(KEYS):
        end=7+k*14
        X=signs[i]
        active=not home or i<8
        face=accent if not i else cap
        if not active:face=ghost if style==2 else edge
        fg=on if not i else white
        Y=y+9
        radius=4 if style==1 else 1
        if style==2 and home:
            # Acht Satelliten mit einzeln verfolgbaren Wurzeln.
            X=(14,39,63,87,112,136,160,184,201,215,226)[i]
            Y+= (18,6,0,6,18,6,0,6,24,24,24)[i]
        if style==2:
            if active:
                line(guide if i else accent,X,Y+5,X,Y+11,end,bottom-12,end,bottom-3)
                dot(X,Y,9,accent if not i else edge)
                if i:dot(X,Y,8,cap)
                mark(X,Y,TRACK[i] if home else DRUM[i],fg,face)
        else:
            if active:
                height=bh-14
                line(face,X,y+height-1,end,bottom-9,w=2)
                box(X-9,y,18,height,face,radius)
                mark(X-1,y+height//2,TRACK[i] if home else DRUM[i],fg,face)
            elif style==1:
                box(X-8,y,16,bh-14,edge,4)
                line(edge,X,y+bh-14,end,bottom-9,w=2)
        box(end-5,bottom-10,11,11,bg,2)
        box(end-4,bottom-10,9,10,face,2)
        if not i:box(end-2,bottom-6,5,3,fg,1)

def targets(y,feet):
    # Zwei aktive Ziele, der Rest der weißen Reihe bleibt unbeschriftet.
    for i,(k,name) in enumerate((('groove','GROOVE'),('chord','HARMONY'))):
        x=14+14*i; left=7+115*i; end=left+12
        line(ink,x,feet,x,feet+3,end,feet+3,end,y,w=2)
        dot(x,feet,1,ink)
        box(left,y,110,24,panel,(6,12,1)[style-1])
        mark(left+15,y+11,k,ink,panel)
        label(left+31,y+8,name,ink,panel,2,'l')

def mapview():
    if style==1:
        keybed(33,51,21,True)
        targets(113,104)
        shortcuts(160)
    elif style==2:
        fungus(218,60,1,accent,ink,bg)
        keybed(33,57,20,True)
        targets(119,109)
        shortcuts(163)
    else:
        shortcuts(45)
        keybed(62,42,21,True)
        targets(140,124)
    line(edge,6,180,233,180)

def grid(first,top,dy):
    # Sechs sichtbare Instrumente. Die gesetzten Steps entsprechen der Vorlage.
    for j in range(6):
        y=top+j*dy
        if not j:
            box(3,y-dy//2,234,dy,accent,(6,8,1)[style-1])
        mark(12,y,DRUM[j],ink if j else on,bg if j else accent)
        if style==3:line(edge if j else on,26,y,231,y)
        for i in range(16):
            x=28+13*i+(i//4)*2
            hit=i in HITS[j]
            face=ink if j else on
            faint=edge if j else ('458e81','ae70c6','9084e5')[style-1]
            if style==1:
                box(x-5,y-(dy-4)//2,11,dy-4,face if hit else
                    (faint if j==0 or not i%4 else ghost),3)
            elif style==2:
                if hit: dot(x,y,5,face)
                else:circle(x,y,3,faint,1)
            else:
                if hit:box(x-4,y-5,9,11,face,1)
                elif not i%4:box(x-2,y-3,5,7,faint)
                else:dot(x,y,1,faint)
            if not first and not j and not i:
                dot(x,y,2,accent)
    if first:
        x=28+13*11+2*2
        for j in range(6):
            y=top+j*dy
            box(x-3,y-dy//2,7,dy,on if not j else ink,1)
        poly(ink,x-4,top-dy//2-5,x+4,top-dy//2-5,x,top-dy//2-1)


def wheel():
    # Dieselben 16 Schritte ab 12 Uhr, im Uhrzeigersinn. Rechts die sechs Zeilen.
    x=60;y=85
    circle(x,y,45,edge,1)
    for i in range(16):
        a=2*pi*i/16
        X=x+round(45*sin(a));Y=y-round(45*cos(a))
        if i%4==0:
            dot(X,Y,7,accent);dot(X,Y,2,on)
        elif i==11:dot(X,Y,5,ink)
        else:circle(X,Y,4,guide,2)
    poly(ink,56,29,64,29,60,33)
    circle(x,y,29,ghost,2)
    mark(x,y-6,'kick',ink,bg,2)
    label(x,y+13,'KICK',ink,bg,2)
    for i in range(4):
        box(118+i*9,31,7,5,ink if not i else edge,2)
    fungus(221,45,1,accent,ink,bg)
    for j in range(6):
        Y=52+16*j
        if not j:box(115,Y-8,122,16,accent,8)
        mark(125,Y,DRUM[j],ink if j else on,bg if j else accent)
        for i in range(16):
            X=139+i*6
            if i==11:box(X-1,Y-6,3,13,on if not j else ink)
            elif i in HITS[j]:box(X-2,Y-4,5,9,on if not j else ink,1)
            else:dot(X,Y,1 if i%4 else 2,edge if j else 'aa6abf')

def seqview(first):
    if first:
        if style==2:
            wheel()
        else:
            for i in range(4):
                box(6+i*10,32,8,6,ink if i==0 else edge,2)
            label(230,31,'KICK',ink,bg,2,'r')
            if style==3:
                for j in range(4):
                    box(67+28*j,34,22,3,edge,1)
            grid(True,50,16)
            poly(ink,9,137,15,137,12,140)
        playkeys()
    else:
        # Statt der Spielhand steht hier die Zuordnung aller 27 Tasten.
        if style==3:
            keybed(31,38,18)
            grid(False,97,15)
        else:
            grid(False,36,15)
            keybed(122,38,18)

def draw_view(n,v):
    inks(n)
    frame(240,240,bg)
    status(v)
    if v=='A02':(home_1,home_2,home_3)[n-1]()
    elif v=='A03':mapview()
    else:seqview(v=='A05')
    knobs(v)
    return finalize()

def sheet(n,images):
    # Beschriftung außerhalb der 240 Pixel. Die vier Panels werden nie neu abgetastet.
    frame(1010,295,'242630')
    label(10,8,'MYCEL  /  0'+str(n)+'   '+('KIESEL','SPOREN','FALTWERK')[n-1],
          'fffaf1','242630',4,'l',2)
    label(999,12,'FM-1   /   240 X 240   /   RGB565','cbd0df','242630',1,'r')
    for j,im in enumerate(images):
        x=10+250*j
        label(x,33,VIEWS[j]+'   '+('HOME','HOME  X2','SEQ','SEQ  X2')[j],
            'faf8f2','242630',2,'l')
        label(x+239,33,('PLAY','TRACKS','PLAY','STEPS')[j],'cbd0df','242630',1,'r')
        pic.paste(im,(x,45))
    return pic.resize((3030,885),Image.Resampling.NEAREST)

def main():
    for n in range(1,4):
        imgs=[]
        for v in VIEWS:
            image=draw_view(n,v)
            assert image.mode=='RGB' and image.size==(240,240)
            image.save(ROOT/f'r{n}-{v}.png',optimize=True)
            imgs.append(image)
        board=sheet(n,imgs)
        for j,im in enumerate(imgs):
            x=(10+250*j)*3
            assert board.crop((x,135,x+720,855)).tobytes()==im.resize((720,720),Image.Resampling.NEAREST).tobytes()
        board.save(ROOT/f'richtung-{n}.png',optimize=True)
    print('12 Panels, 3 Blaetter. Kleinster Textkontrast %.2f : 1.' % min(contrast_checks))

if __name__=='__main__': main()
