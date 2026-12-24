#!/usr/bin/env python3
"""MYCEL · Faden · 28 Ansichten + 12 Tutorialbilder. Offline mit Python 3 und Pillow ausführen.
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
    for theme in THEMES[1:]:
        lookup=dict(zip(PALETTE.values(),theme))
        l,h=sorted(light(lookup.get(q,q)) for q in (fg,bg))
        contrast_checks.append((h+.05)/(l+.05))
        assert contrast_checks[-1]>=4.5,(s,fg,bg,contrast_checks[-1])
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
    if s>1 and a!=f:
        for i,offset in enumerate((6,5,4,2,0,-2)):
            px(offset,-16+i, (7,8,9,9,10,10)[i]-offset+1,1,under)
        px(-8,-11,17,1,under)
    for u,v,z in [(-6,-14,3),(-2,-18,2),(3,-16,3),(0,-12,2)]:
        px(u,v,z,z,e if f==a else f,1)
    px(-8,-10,17,1,e)
    for u in (-6,-3,0,3,6):px(u,-10,1,1,a)
    if s>1 and a!=f:
        px(-3,-8,7,1,soft)
        px(-3,-3,1,1,a);px(3,-3,1,1,a)
        px(-2,-3,1,1,e);px(2,-3,1,1,e);px(-1,-3,3,1,f);px(-1,-2,3,1,e)


# Gedämpfte Nachtfarben. Die Galerie kann dieselben Rollen in Papier zeigen.
PALETTE = {
 'bg':'192029','panel':'262f3a','deck':'333d4a','line':'49576a',
 'guide':'8292a4','soft':'bac4ce','ink':'fff8e9','accent':'c9b7ec',
 'under':'9685b4','cap':'10151c','white':'fffaf0','led':'ed8378',
}
PAPER = ('f2efe7','e1dfd6','d6d6ca','a8aea5','5a6869','39484e',
         '15242c','58447d','9789ac','141d28','fffbef','ac3937')
MOSS = ('132522','1d332d','30463e','465e57','829990','b5c6bd',
        'f5f2e5','c1cea1','82946e','101a18','fffaf0','ed8378')
THEMES=(tuple(PALETTE.values()),MOSS,PAPER)

bg,panel,deck,edge,guide,soft,ink,accent,under,cap,white,led=PALETTE.values()
dark='141b26'
# Reine Anzeigeebenen. Dunkle Knöpfe behalten auch im hellen Theme ihre Polarität.
def key(x,y,name,w=43,h=19,chosen=False):
    b=x-w//2;t=y-h//2
    box(b,t,w,h,accent if chosen else guide,5)
    box(b+1,t+1,w-2,h-2,cap,4)
    label(x,y-3,name,white,cap,2)

def sign(x,y,k,c=ink,plate=bg,s=1):
    if k in TRACK+DRUM+('hand','menu','arp','fx','groove','speed','pattern','chance','level','pitch','swing','length','force','metro'):
        mark(x,y,k,c,plate,s);return
    def l(*xy,w=2):
        line(c,*[(x if i%2==0 else y)+s*v for i,v in enumerate(xy)],w=w*s)
    def b(X,Y,W,H):box(x+X*s,y+Y*s,W*s,H*s,c)
    def d(X,Y,R,C=None):dot(x+X*s,y+Y*s,R*s,C or c)
    if k=='check':l(-7,0,-2,5,7,-5,w=3)
    elif k=='x':l(-6,-6,6,6,w=3);l(-6,6,6,-6,w=3)
    elif k in ('off','mute'):
        if k=='mute':mark(x,y,'level',c,plate,s)
        else:d(0,0,6);d(0,0,4,plate)
        l(-7,7,7,-7)
    elif k=='pan':l(-7,0,7,0);l(-4,-3,-7,0,-4,3);l(4,-3,7,0,4,3);b(-1,-6,2,13)
    elif k=='filter':l(-7,-5,1,-5,6,6);b(-7,5,14,2)
    elif k=='tail':l(-6,6,-6,-6,6,6)
    elif k=='wave':l(-7,0,-4,5,0,-5,4,5,7,0)
    elif k=='space':l(-7,6,-7,-2,0,-7,7,-2,7,6);b(-3,0,7,6)
    elif k=='echo':
        for i in range(4):b(-7+4*i,-7+2*i,2,15-4*i)
    elif k=='plus':b(-7,-1,15,3);b(-1,-7,3,15)
    elif k=='fill':b(-7,2,4,5);b(-2,-2,4,9);b(3,-6,4,13)
    elif k=='save':l(-6,0,-6,6,6,6,6,0);l(0,-7,0,2);l(-4,-2,0,2,4,-2)
    elif k=='copy':l(-4,-3,6,-3,6,7,-4,7,-4,-3);l(-7,2,-7,-7,2,-7)
    elif k=='paste':l(-5,-4,-5,7,5,7,5,-4);b(-3,-7,7,4)
    elif k=='twice':b(-7,-5,6,11);b(2,-5,6,11)
    elif k=='trash':l(-5,-2,-4,6,4,6,5,-2);b(-7,-5,15,2);b(-3,-7,7,2)
    elif k=='arrow':l(-7,0,6,0);l(1,-5,6,0,1,5)
    elif k=='down':l(-6,-4,0,3,6,-4)
    elif k=='world':
        d(0,0,7);d(0,0,5,plate);b(-6,-1,13,2);b(-1,-6,2,13)
    elif k=='bolt':l(4,-7,-5,0,3,0,-4,7,w=3)
    elif k=='crown':l(-7,-4,-5,5,5,5,7,-4,3,0,0,-5,-3,0,-7,-4)
    elif k=='palm':l(0,6,0,-3,-6,0);l(0,-3,6,0);l(-4,-6,0,-4,4,-6);b(-5,5,11,2)
    elif k=='ring':d(0,0,7);d(0,0,5,plate);d(0,0,2)
    elif k=='steps':
        for j in range(4):b(-7+j*4,-5,3,11 if j%2 else 7)
    elif k=='stack':
        for j in range(3):b(-6+j*2,-6+5*j,9,3)
    elif k=='fall':
        for j in range(3):b(-7+j*5,-6+j*5,5,3)
    elif k=='peak':l(-7,5,0,-5,7,5)
    elif k=='two':l(-6,-6,5,-6,5,-1,-5,1,-5,6,6,6)
    elif k=='glasses':d(-4,1,3);d(4,1,3);l(-7,-3,7,-3)
    elif k=='bin':l(5,-7,-4,4);l(-6,0,0,6,-7,6,-6,0)
    elif k=='blocks':
        for j in range(3):b(j*5-7,-6,4,13)
    else:raise ValueError(k)

def arrow(x,y,rev=False,c=ink):
    a=-1 if rev else 1
    line(c,x,y-10*a,x,y+9*a,w=3)
    line(c,x-6,y+3*a,x,y+9*a,x+6,y+3*a,w=3)

def dial(x,y,r=15,c=accent,theta=0):
    if c in KNOB:circle(x,y,r+1,cap,2)
    dot(x,y,r,c)
    line(cap,x+round(.36*r*sin(theta)),y-round(.36*r*cos(theta)),
        x+round(.87*r*sin(theta)),y-round(.87*r*cos(theta)),w=max(2,r//7))

def bar(n,t,seqrun=False,rec=False):
    second=n in (3,4,6,8,10,15,25)
    if n==1:
        label(7,6,'MYCEL',ink,bg,4,'l',2)
    else:
        box(5,4,36,19,accent,6)
        sign(14,13,TRACK[t-1],bg,accent)
        label(31,10,'T'+str(t),bg,accent)
        key(67,13,tag,43,19,second)
        if second:
            # Zweite Ebene bleibt am Knopf und an der oberen Kante erkennbar.
            box(49,24,36,2,accent,1)
            line(accent,93,8,98,13,93,18,w=2);line(accent,100,8,105,13,100,18,w=2)
        else:
            if n in (14,16,17,18,24):sign(99,13,'chord' if n in (14,16,24) else 'groove',accent)
            else:box(93,11,9,4,guide,2)
    dot(115,16,3,ink,2);box(117,7,2,10,ink);line(ink,118,8,122,10,w=2)
    label(138,6,'120',ink,bg,3)
    label(175,4,'1/4',ink,bg)
    beat={5:2,7:0,8:3,18:1,28:0}.get(n,0)
    for i in range(4):box(160+8*i,15,6,5,ink if i==beat else edge,1)
    if seqrun:poly(ink,202,6,213,13,202,20)
    else:box(202,8,11,11,ink,1)
    if rec:dot(227,13,6,led)
    else:circle(227,13,6,guide,2)
    if not second:line(deck,6,26,233,26)

def band(k,title,side):
    # Durchgehende Lasche mit dreieckiger Nase bei jeder neuen Tastenbelegung.
    box(5,28,230,21,accent,4)
    poly(accent,12,48,22,48,17,53)
    sign(18,38,k,bg,accent)
    label(32,35,title,bg,accent,2,'l')
    label(226,35,side,bg,accent,1,'r')

def playkeys(active=()):
    box(5,145,230,33,panel,7)
    sign(16,163,'hand');sign(31,156,'notes')
    for i in range(16):
        x=40+i*12
        box(x,150,11,23,white if not active or i in active else guide,2)
        if i in active:dot(x+5,169,2,cap)
    for i in KEYS:box(36+12*i,149,8,14,cap,1)

def answers():
    box(5,145,230,33,panel,7)
    key(42,162,'HOME',48);sign(82,161,'x')
    line(edge,119,151,119,171)
    key(155,162,'SEL',42);sign(199,161,'check',accent)

rows={
'home':('metro length swing level','TEMPO LENGTH SWING LEVEL'),
'grid':('pattern length speed swing','PATTERN LENGTH SPEED SWING'),
'held':('force length chance pitch','FORCE LENGTH CHANCE PITCH'),
'mix':('pan space echo level','PAN SPACE ECHO LEVEL'),
'edit':('filter tail wave space','FILTER RELEASE WAVE SPACE'),
'harmony':('keys blocks chord speed','KEY PHRASE NOTES SCALE'),
'groove':('groove pattern swing fill','RHYTHM MORE SWING FILL'),
'fx':('fx level echo swing','EFFECT MUCH TIME AGAIN'),
'arp':('fall speed fill length','SHAPE SPEED HIGH LONG'),
'start':('drum bass notes chord','BEAT BASS MELODY CHORDS')}
def knobs(kind=None,vals=(),disabled=()):
    line(deck,5,182,234,182)
    for i,c in enumerate(KNOB):
        x=30+60*i
        if not kind or i in disabled:
            circle(x,206,9,edge,2);box(x-1,200,3,4,edge)
            if kind:label(x,223,'-',soft,bg,2)
            continue
        sy,name=[a.split()[i] for a in rows[kind]]
        v=vals[i] if vals else ''
        if kind=='start':
            sign(x,198,sy,ink)
            dial(x,223,11,c)
            continue
        box(x-26,188,52,31,cap,6)
        box(x-16,188,32,3,c,1)
        if v:label(x,197,v,white,cap,4)
        else:sign(x,204,sy,c,cap)
        label(x,225,name,ink,bg,1,pad=2 if len(name)<=6 else 1)

def roots(x,y,width,height,k=9):
    for i in range(k):
        u=2*i-k+1
        X=x+u*width//(k-1);Y=y+height-abs(u)*height//(k*3)
        line(edge,x+u,y,x+u*2,y+height//3,X,Y-5,X+u//3,Y)
        dot(X+u//3,Y,1+i%2,guide if i%2 else under)

def start():
    roots(119,95,71,40)
    for x,y in ((50,69),(182,48),(211,93),(73,42)):sign(x,y,'spark',guide)
    fungus(119,100,3)
    fungus(71,106,1,soft,ink,bg);fungus(165,109,1,soft,ink,bg)
    key(119,121,'SEL',48,19,True)
    playkeys();knobs('start')

def hub():
    # Zwei Säulen, gleiche Lesereihenfolge von oben nach unten.
    for i,k in enumerate(TRACK):
        right=i>=4
        x=183 if right else 6;y=31+(i%4)*27
        p=1 if not right else -1
        end=x+51 if p==1 else x
        source=120-p*10
        col=accent if not i else guide
        line(col,end,y+12,end+p*7,y+12,source,94+3*(i%4))
        dot(end+p*7,y+12,1 if i else 2,col)
        face=accent if not i else panel
        fg=bg if not i else ink
        box(x,y,51,24,face,6)
        sign(x+12,y+11,k,fg,face)
        for j in range(16):
            box(x+25+(j%4)*3,y+6+j//4*3,2,2,under if not i else edge)
        for j in range(8):
            box(x+41+j%2*3,y+6+j//2*3,2,2,fg if not j else (under if not i else edge))
    roots(120,96,36,37)
    sign(81,45,'spark',soft);sign(158,39,'spark',soft)
    for x,y in ((135,38),(85,63),(98,35),(151,53)):dot(x,y,1,guide)
    fungus(120,104,3)
    fungus(81,116,1,under,ink,bg);fungus(158,116,1,under,ink,bg)
    playkeys();knobs('home')

def keyboard(y,kind):
    # Obere Reihe entzerrt für 15px-Zeichen, alle Linien enden am realen Tastenmittelpunkt.
    home=kind in ('tracks','clip')
    xicons=(15,34,53,76,95,118,137,156,179,198,222)
    yy=y+(36 if home else 25)
    for i in range(16):
        x=8+14*i; active=not home or i<2
        box(x,yy-6,13,24 if home else 17,white if active else edge,2)
        if home and active:box(x+3,yy+10,7,4,cap,1)
        if not home:
            hit=i in HITS[0]
            if hit:box(x+2,yy+1,9,9,cap,2)
            if not i:dot(x+6,yy+5,2,white)
            if not hit:dot(x+6,yy+6,1,guide)
    for i,p in enumerate(KEYS):
        X=xicons[i];x=7+p*14
        sel=not i; active=not home or i<8 or kind=='clip'
        face=accent if sel else cap
        if active:
            col=(bg if sel else (guide if i==9 and kind=='clip' else white))
            sym=(TRACK+('copy','paste','twice'))[i] if home else DRUM[i]
            line(guide if not sel else accent,X,y+17,x,yy-(9 if home else 3),w=2)
            box(X-9,y,18,20 if home else 17,face,4)
            sign(X-1,y+(10 if home else 8),sym,col,face)
        if not home:
            box(x-4,yy-3,9,4,face,1)
            continue
        box(x-5,yy-10,11,11,bg,2)
        box(x-4,yy-9,9,9,face if active else deck,1)
        if not i:box(x-2,yy-6,5,3,bg,1)

def overview_map(clip):
    band('copy' if clip else 'stack','GRID TOOLS' if clip else 'TRACKS','B9 - B11' if clip else 'B1 - B8')
    keyboard(55,'clip' if clip else 'tracks')
    for i,(k,word) in enumerate((('groove','GROOVE'),('chord','HARMONY'))):
        x=6+i*115;px=14+14*i
        line(ink,px,108,px,113,x+10,113,x+10,119)
        box(x,119,112,22,panel,5);sign(x+13,130,k,ink,panel)
        label(x+29,127,word,ink,panel,2,'l')
    if not clip:
        for i,(k,w) in enumerate(zip(('menu','arp','fx'),('SEL','ARP','FX'))):
            key(28+i*79,162,w,40);sign(62+i*79,162,k)
    else:
        for i,k in enumerate(('copy','paste','twice')):
            x=17+79*i
            sign(x,161,k,guide if i==1 else ink)
            label(x+15,158,('COPY','PASTE','DOUBLE')[i],soft,bg,1,'l')
    knobs()


def lanes(x,y,dx,dy,rows,head=-1,chosen=-1):
    for j,(k,hits) in enumerate(rows):
        Y=y+j*dy
        if j==chosen: box(x-10,Y-dy//2,33+15*dx,dy,panel,5)
        if dy>=15:sign(x,Y,k,accent if j==chosen else soft)
        for i in range(16):
            X=x+14+i*dx
            r=max(1,dx//2-2)
            if head==i:box(X-1,Y-dy//2,3,dy,ink)
            if i in hits:box(X-r,Y-4,2*r+1,9,accent if j==chosen else ink,min(r,2))
            elif i!=head:dot(X,Y,1 if i%4 else min(r,2),guide if not i%4 else edge)

def drumseq(write):
    rows=list(zip(DRUM,HITS))
    if write:
        band('steps','STEPS','KICK  /  W1')
        keyboard(55,'drum')
        for j,k in enumerate(DRUM[:6]):
            Y=97+j*15
            if not j:box(5,90,230,15,panel,3)
            sign(15,Y,k,accent if not j else soft)
            for i in range(16):
                x=30+13*i+i//4*2
                if i in HITS[j]:
                    box(x-5,Y-5,11,11,accent if j==0 else ink,2)
                    if not i:dot(x,Y,2,bg)
                else:box(x-4,Y-4,9,9,edge if i%4==0 else deck,2)
        knobs('held',('80','0','100','0'))
    else:
        x=59;y=85
        circle(x,y,44,edge)
        for i in range(16):
            a=i*pi/8;X=x+round(44*sin(a));Y=y-round(44*cos(a))
            if i in HITS[0]:dot(X,Y,7,accent);dot(X,Y,2,bg)
            elif i==11:dot(X,Y,5,ink)
            else:circle(X,Y,4,guide,2)
        poly(ink,55,29,63,29,59,33)
        dot(x,y,29,panel);sign(x,y-6,'kick',ink,panel,2);label(x,y+13,'KICK',ink,panel,2)
        for i in range(4): box(119+9*i,32,7,5,ink if i==0 else edge,1)
        fungus(218,45)
        lanes(125,53,6,16,rows,11,0)
        playkeys();knobs('grid')

def melody(write):
    if write:band('steps','STEPS','W1 - W16')
    top=56 if write else 35
    y=113 if write else 136
    for i in range(16):
        x=8+i*14
        box(x,top,12,y-top,deck if i%4==0 else panel,4)
        if i==(13 if write else 2):
            box(x+4,top,3,y-top,guide,1)
            poly(ink,x+2,top,x+10,top,x+6,top+5)
    for j in range(1,5):line(edge,8,top+(y-top)*j//5,230,top+(y-top)*j//5)
    if write:
        for i in (3,8):box(9+14*i,82,10,9,accent,2)
        for i in range(16):
            x=8+14*i
            box(x,121,12,52,white,3)
            if i in (3,8):box(x+2,152,8,16,cap,2)
            else:dot(x+6,162,1,guide)
        for i in KEYS:box(4+i*14,120,8,23,cap,1)
    else:playkeys((4,9,11))
    knobs('grid')

def mix(mute):
    if not mute:
        for i,k in enumerate(TRACK):
            x=18+29*i;sel=i==1
            box(x-12,32,25,106,accent if sel else panel,6)
            sign(x,46,k,bg if sel else soft,accent if sel else panel)
            box(x-2,64,5,65,under if sel else edge,2)
            yy=76 if sel else 82
            box(x-2,yy,5,129-yy,bg if sel else soft,2)
            box(x-7,yy-3,15,7,bg if sel else ink,2)
        playkeys()
    else:
        band('mute','MUTE','B1 - B8')
        for i,k in enumerate(TRACK):
            x=6+(i%4)*58;y=55+(i//4)*39
            fg=ink if i else soft
            box(x,y,54,35,accent if i==1 else panel,5)
            if i==1:fg=bg
            sign(x+14,y+12,k,fg,bg if i!=1 else accent)
            sign(x+39,y+12,'level' if i else 'mute',fg)
            label(x+27,y+24,'B'+str(i+1),fg,panel if i!=1 else accent)
            if not i:line(ink,x+5,y+22,x+24,y+3,w=2)
        for i in range(16):box(8+i*14,151,13,24,deck,2)
        for i,v in enumerate(KEYS):
            X=7+v*14
            box(X-5,142,11,21,cap,2)
            if i<8:box(X-3,145,7,14,ink if i else edge,2)
            if not i:line(ink,X-5,157,X+5,146,w=2)
            if i==1:poly(accent,X-4,136,X+4,136,X,141)
    knobs('mix')

def edit(n):
    if n==13:
        for i in range(-3,4):
            x=120+i*32
            if i==0:
                dot(x,70,30,accent);sign(x,70,'bass',bg,accent,2)
            else:
                h=(4-abs(i))*6
                for j in (-7,0,7):box(x+j-2,70-h+abs(j)//2,4,h*2-abs(j),edge,2)
        label(120,111,'DEEP BASS',ink,bg,4)
    else:
        label(10,36,'ROUND SUB',ink,bg,2,'l',2)
        dial(219,40,8,soft,-2.45)
        for y in (79,105,131):line(deck,9,y,230,y)
        poly(panel,9,131,116,75,173,131)
        line(soft,9,131,116,75,w=2);line(accent,116,75,173,131,w=3 if n==12 else 2)
        if n==12:
            box(175,80,42,23,accent,5);label(196,85,'60',bg,accent,4)
            line(accent,141,99,174,91)
        fungus(116,76)
        for x in (9,116,173):dot(x,131,2,ink)
    playkeys((3,6,11))
    knobs('edit',('','60','','') if n==12 else ())

def harmony(n):
    loan=n==15
    if loan:band('chord','CHORDS','W1 - 8  >  9 - 16')
    else:
        sign(16,40,'chord',accent);label(31,37,'HARMONY',ink,bg,2,'l')
        if n==16:label(229,37,'TRY',accent,bg,2,'r')
    for i,ch in enumerate(('C','G','AM','F','','','','')):
        x=6+i*29;Y=55
        face=accent if not i else deck if ch else panel
        fg=bg if not i else ink
        box(x,Y,25,49,face,5)
        if ch:
            label(x+12,Y+6,ch,fg,face,2)
            # Dreiklang als drei Keime, Lage am Akkord ablesbar
            for j in range(3):
                r=3+((i+j)%3)*2
                box(x+12-r,Y+19+8*j,2*r,4,fg,2)
        else:dot(x+12,Y+25,2,edge)
    if loan:
        for i in range(16):
            x=6+14*i+(4 if i>=8 else 0)
            box(x,133,13,40,white if i<8 else (accent if i<12 else edge),2)
            if i<8:label(x+6,156,str(i+1),cap,white)
            elif i<12:box(x+3,153,7,13,bg,1)
        for i in KEYS:box(2+i*14+(4 if i>7 else 0),132,8,17,cap,1)
        sign(19,119,'chord',accent);label(35,116,'CHORD',ink,bg,2,'l')
        sign(116,120,'arrow')
        sign(146,119,'blocks',accent);label(161,116,'SLOT',ink,bg,2,'l')
    elif n==16:
        for i in range(4):box(9+29*i,110,19,2,accent)
        sign(120,127,'down',soft)
        answers()
    else:
        key(82,124,'HOME');label(116,121,'+',ink,bg,2)
        box(129,114,25,20,white,3);label(141,121,'W2',cap,white,2)
        sign(172,124,'chord',accent)
        playkeys()
    knobs('harmony')

grooves=('hand','space','world','bolt','glasses','drum','crown','palm','wave')
effects=('off','space','world','echo','shaker','pluck','fx','pitch','spark')
arps=('off','arp','fall','peak','chance','pluck')
def gallery(symbols,active,y=42):
    for j,k in enumerate(symbols):
        x=5+230*(2*j+1)//(2*len(symbols))
        if j==active:box(x-11,y-11,23,23,accent,5)
        sign(x,y,k,bg if j==active else soft,accent if j==active else bg)

def modules(n):
    trial=n%2==0
    if n in (17,18):
        gallery(grooves,2 if trial else 0)
        label(9,60,'DISCO' if trial else 'MINE',ink,bg,2,'l')
        if trial:
            a=[('kick',HITS[0]),('drum',HITS[1]),('open',(2,6,10,14)),('closed',(0,1,4,5,8,9,12,13))]
            lanes(15,79,13,17,a,7,0)
        else:lanes(15,91,13,26,[('kick',HITS[0]),('drum',HITS[1])],-1,0)
        kind='groove'
    else:
        gallery(effects if n<21 else arps,0 if not trial else (3 if n==20 else 2))
        box(6,60,228,79,panel,7)
        if not trial:
            sign(53,99,'off',guide,panel,2)
            sign(93,99,'arrow',soft,panel)
            dial(150,99,25,KNOB[0],-2.3)
            label(202,96,'K1',ink,panel,2)
        elif n==20:
            label(16,69,'ECHO',ink,panel,2,'l')
            for i in range(8):
                for j in range(5):
                    H=max(1,round(23*(.69**i)*(1-j/6)))
                    box(17+i*27+j*4,106-H,2,2*H+1,accent if not i else soft,1)
        else:
            label(16,69,'DOWN',ink,panel,2,'l')
            for i in range(16):
                x=18+i*13;Y=87+12*(i%3)
                box(x-3,Y,8,6,accent if not i%3 else ink,2)
                dot(x,126,1,guide)
        kind='fx' if n<21 else 'arp'
    if trial:answers()
    else:playkeys()
    knobs(kind,disabled=(1,2,3) if n in (19,21) else ())

def menu(n):
    items={23:('chord','SEQ','EDIT','GLO','bin'),24:('bass','sleep','trash'),26:('up','save')}[n]
    width=230//len(items)
    for i,k in enumerate(items):
        x=5+width*i;cx=x+width//2;sel=i==(1 if n==26 else 0)
        col=bg if sel else ink;face=accent if sel else panel
        box(x,42,width-4,62,face,7)
        cx-=2
        if k.isupper():key(cx,72,k,39)
        elif k=='bass':
            sign(cx-11,72,k,col,face,2);sign(cx+17,72,'plus',col)
        elif k=='sleep':
            fungus(cx-5,87,1,soft,ink,panel)
            label(cx+7,54,'ZZ',ink,panel)
        elif n==26:
            line(col,cx-33,78,cx-33,92,cx+6,92,cx+6,78,w=3)
            fungus(cx-14,72 if i==0 else 88,1,col,col,face)
            arrow(cx+23,72,not i,col)
        else:sign(cx,72,k,col,face,2)
        if sel:poly(accent,cx-5,103,cx+5,103,cx,109)
    label(30,121,'SELECT',soft,bg,1,'l');dial(89,124,9,soft,-.65)
    key(153,125,'SEL',40);sign(192,125,'check',accent)
    playkeys();knobs()

def slots():
    band('save','PROJECTS','W1 - W3')
    for i in range(3):
        x=42+78*i
        face=accent if not i else panel
        col=bg if not i else soft
        box(x-36,57,71,77,face,6)
        label(x,64,'0'+str(i+1),col,face,2)
        if not i:fungus(x,114,2,bg,bg,accent)
        line(col,x-23,100,x-23,120,x+23,120,x+23,100,w=3)
    for i in range(16):
        x=8+14*i
        box(x,143,12,32,accent if not i else white if i<3 else deck,2)
        if i<3:label(x+5,163,str(i+1),bg if not i else cap,accent if not i else white)
    for i in KEYS:box(4+14*i,143,8,13,cap,1)
    knobs()

def ask():
    for r,y in enumerate((46,105)):
        for i in range(16):
            x=8+14*i
            box(x,y,12,26,panel if r==0 else deck,3)
            if r and not i%4:
                box(x+1,y+8,10,6,accent,3)
                box(x+4,y+14,4,5,ink)
    arrow(120,88)
    answers();knobs()

def armed():
    circle(49,83,25,edge,2);dot(49,83,17,led)
    sign(90,82,'arrow')
    for i in range(4):box(110+27*i,53,24,57,accent if i==1 else deck,5)
    sign(149,96,'hand',bg,accent)
    label(120,124,'PLAY FIRST NOTE',ink,bg,2,pad=2)
    playkeys((2,3,5,6,9,10,12));knobs('home')

def screen(n):
    global tag
    tag=('MYCEL HOME HOME HOME SEQ SEQ SEQ SEQ GLO GLO EDIT EDIT EDIT HOME HOME HOME HOME HOME FX FX ARP ARP GLO HOME SAVE SAVE SEQ HOME').split()[n-1]
    t=(1,1,1,1,1,1,3,3,2,2,2,2,2,2,2,2,1,1,2,2,2,2,2,2,2,2,1,3)[n-1]
    frame(240,240,bg);bar(n,t,n in (5,7,8,18,28),n==28)
    if n==1:start()
    elif n==2:hub()
    elif n<=4:overview_map(n==4)
    elif n<=6:drumseq(n==6)
    elif n<=8:melody(n==8)
    elif n<=10:mix(n==10)
    elif n<=13:edit(n)
    elif n<=16:harmony(n)
    elif n<=22:modules(n)
    elif n in (23,24,26):menu(n)
    elif n==25:slots()
    elif n==27:ask()
    else:armed()
    return finalize()


def finger(x,y,s=1):
    # Die Spitze zeigt auf den Mittelpunkt der gesuchten Taste
    for pad,color in ((2,cap),(0,white)):
        def part(dx,dy,w,h):
            box(x+dx*s-pad,y+dy*s-pad,w*s+pad*2,h*s+pad*2,color,3*s)
        part(-2,0,5,17);part(-7,11,16,11)
    for j in (-3,1,5):box(x+j*s,y+12*s,s,4*s,edge)
    box(x-1*s,y+2*s,3*s,3*s,under,1)

def instrument(n):
    # Vier Drehgeber links in zwei Reihen, Display mittig, K1..4 rechts.
    box(4,130,232,108,deck,10)
    for i in range(4):
        dial(22+23*(i%2),142+18*(i//2),7,guide,.3)
        x=146+i*24
        dial(x,144,7,KNOB[i],-.4 if n==5 else 0)
        if i==0 and n in (5,8):circle(x,144,11,ink,2);circle(x,144,9,cap)
    for i in range(2):box(13+23*i,172,18,7,cap,2)
    box(62,137,64,41,cap,6)
    fungus(93,167,1,under,white,cap)
    for i in range(12):
        x=145+15*(i%6);y=161+(i//6)*13
        active=(i==9 and n==2) or (i==6 and n==6)
        if active:box(x-8,y-6,16,13,ink,4)
        box(x-6,y-4,12,9,cap,2)
        if active:box(x-3,y-2,6,5,accent,1)
    box(7,183,226,51,cap,5)
    focus={1:('b',0),3:('w',0),4:('w',10),6:('b',1),7:('w',6),11:('b',0)}.get(n)
    for row,cols in [('w',range(16)),('b',KEYS)]:
        for i,p in enumerate(cols):
            x=15+14*p-(7 if row=='b' else 0)
            y,h=(187,15) if row=='b' else (206,23)
            on=focus==(row,i)
            suggested=n==10 and row=='w' and i in (1,2,4,5,6,8,9,11,12,13,15)
            col=(accent if on or suggested else edge if row=='b' else guide if focus is None else deck)
            if on:box(x-7,y-2,14,h+4,ink,5)
            box(x-5,y,10,h,col,3)
            if on:dot(x-1,y+6,2,cap)
            if suggested:box(x-2,y+15,4,4,cap,1)
    if focus:
        row,i=focus
        x=15+14*i if row=='w' else 8+14*KEYS[i]
        if n in (1,3,4,7,11):finger(x,195 if row=='b' else 216)
    if n in (5,8):
        line(ink,145,116,145,131,w=2)
        poly(ink,141,126,149,126,145,132)
    if n==2:
        line(ink,180,109,199,115,224,127,230,145,230,183,190,183,190,181)
    if n==6:
        line(ink,43,111,43,123,132,123,132,174,136,174)

def dots(n):
    # Die zwölf ausgewählten Lehrbilder bilden keine Fortschrittszahl des Geräts.
    for i in range(12):
        x=10+i*20
        if i+1==n:box(x-6,6,12,7,accent,3)
        elif i<n:dot(x,9,3,soft)
        else:circle(x,9,2,guide)

def targets(n):
    # Übungen mit tatsächlich gesetzten und noch offenen Schritten
    for j in range(3):
        k=('kick','drum','bass' if n==7 else 'closed')[j]
        y=37+j*30
        required=(HITS[0],HITS[1],(0,3,6,10) if n==7 else (2,6,10,14))[j]
        filled=() if n==3 else required if j<2 else required[:2]
        active=(j==0 if n==3 else j==2)
        if active:box(5,y-13,230,26,deck,5)
        sign(16,y,k,accent if active else soft)
        for i in range(16):
            x=31+13*i
            box(x-5,y-8,11,17,edge if active else panel,2)
            if i in filled:box(x-5,y-8,11,17,accent if active else ink,2)
            if active and i in required and i not in filled:
                box(x-5,y-8,11,17,ink,2);box(x-3,y-6,7,13,cap,1)
    x=31+13*{3:0,4:10,7:6}[n]
    poly(accent,x-6,112,x+6,112,x,120)

def lesson(n):
    frame(240,240,bg);dots(n)
    if n in (1,11):
        dot(80,70,42,accent)
        fungus(80,90,2,bg,bg,accent)
        if n==11:line(accent,48,37,113,103,w=8);line(bg,48,37,113,103,w=5)
        sign(160,55,'kick' if n==1 else 'mute',ink,bg,2)
        label(162,86,'B1',ink,bg,4)
        line(soft,50,99,22,119,22,129,w=2)
    elif n==2:
        for i in range(16):
            box(10+i*14,24,11,13,accent if i%4==0 else deck,2)
        for i in range(2):
            key(61+115*i,79,'SEQ',90,42,i==0)
            label(61+115*i,44,str(i+1),ink,bg,2)
        sign(119,78,'arrow');finger(61,90)
    elif n in (3,4,7):targets(n)
    elif n==5:
        # Schnelle und langsame Silhouette, daneben der markierte erste Drehgeber
        dot(49,47,12,soft,8);dot(60,42,7,soft);dot(34,45,3,ink)
        for x in (57,64):box(x,23,4,18,soft,2)
        for x in (38,56):box(x,52,9,4,soft,2)
        dot(46,92,15,accent,10);dot(65,92,5,accent)
        for x in (37,52):box(x,98,6,6,accent)
        line(bg,37,94,46,85,55,94,w=2);dot(66,90,1,bg);dot(63,39,1,bg)
        for i in range(11):
            a=(i-5)*.46;dot(145+round(41*sin(a)),69-round(41*cos(a)),2,ink if i==6 else guide)
        dial(145,69,31,KNOB[0],.48)
        label(207,67,'K1',ink,bg,3)
    elif n==6:
        key(54,63,'HOME',82,47,True);finger(56,75)
        sign(118,65,'plus')
        box(149,35,65,66,panel,7);box(165,41,33,38,cap,5)
        label(181,52,'B2',white,cap,4);finger(181,70)
        label(54,109,'HOLD',accent,bg,1)
    elif n==8:
        gallery(grooves,0,35)
        sign(52,84,'hand',accent,bg,3)
        dial(145,84,25,KNOB[0],-2.4)
        sign(194,81,'arrow',ink)
    elif n==9:
        for i,ch in enumerate(('C','G','AM','F')):
            x=8+i*57
            box(x,29,52,28,accent if not i else panel,4)
            label(x+26,37,ch,bg if not i else ink,accent if not i else panel,4)
            box(x+6,(83,106,95,70)[i],40,8,accent if not i else ink,3)
            line(guide,x+26,59,x+26,(80,103,92,67)[i])
        sign(119,115,'bass',soft)
    elif n==10:
        dot(19,37,7,led);key(53,37,'REC',39)
        for i in range(4):dot(136+22*i,36,5 if i==1 else 3,ink if i==1 else edge)
        for i in range(7):
            box(15+30*i,64,26,47,accent if i==4 else panel,5)
            if i<4:fungus(28+i*30,97,1,under,ink,panel)
        finger(148,87)
    elif n==12:
        for i in range(12):
            a=i*pi/6;fungus(120+round(94*sin(a)),129-round(90*cos(a)),1,soft if i%2 else accent,ink,bg)
        dot(120,119,56,panel);circle(120,119,48,accent,3)
        sign(120,117,'check',accent,panel,4)
        return finalize()
    instrument(n)
    return finalize()

if __name__=='__main__':
    for series,num,func in [('A',28,screen),('T',12,lesson)]:
        for i in range(1,num+1):
            im=func(i)
            assert im.size==(240,240) and im.mode=='RGB'
            im.save(ROOT/f'{series}{i:02}.png',optimize=True)
    print(f'40 Ansichten. Minimaler Textkontrast {min(contrast_checks):.2f} zu 1.')

