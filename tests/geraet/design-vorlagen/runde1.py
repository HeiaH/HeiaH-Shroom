"""MYCEL · Runde 1. Python + Pillow, keine externen Grafik- oder Schriftdateien."""
from pathlib import Path
from math import sin, cos, pi
from PIL import Image, ImageDraw

OUT = Path(__file__).resolve().parent
VIEWS = ('A02','A03','A05','A06')
NAMES = ('Pilzhain', 'Sonar', 'Lochstreifen')
BLACK = (1,2,3,5,6,8,9,10,12,13,15)
TRACKS = ('drum','bass','chord','pad','tune','keys','harp','fx')
KIT = ('kick','snare','hat','open','clap','tom','rim','conga','shaker','cow','bell')
K = ('90d4ff','73f0a2','ffd12a','ff6d28')

def rgb(h):
    """RGB565, für das PNG durch Bitwiederholung auf 8 Bit pro Kanal erweitert."""
    r,g,b = bytes.fromhex(h)
    return (r & 248 | r>>5, g & 252 | g>>6, b & 248 | b>>5)

def contrast(a,b):
    def lum(h):
        def channel(x):
            x /= 255
            return x/12.92 if x <= .04045 else ((x+.055)/1.055)**2.4
        return sum(w*channel(x) for w,x in zip((.2126,.7152,.0722),rgb(h)))
    x,y = sorted((lum(a),lum(b)))
    return (y+.05)/(x+.05)

# Schmale 5x9-Pixelschrift, zeilenweise 5 Bits.
FONT = {
'A':[14,17,17,17,31,17,17,17,17], 'B':[30,17,17,17,30,17,17,17,30],
'C':[14,17,16,16,16,16,16,17,14], 'D':[28,18,17,17,17,17,17,18,28],
'E':[31,16,16,16,30,16,16,16,31], 'F':[31,16,16,16,30,16,16,16,16],
'G':[14,17,16,16,23,17,17,17,14], 'H':[17,17,17,17,31,17,17,17,17],
'I':[14,4,4,4,4,4,4,4,14], 'J':[7,2,2,2,2,2,2,18,12],
'K':[17,17,18,20,24,20,18,17,17], 'L':[16,16,16,16,16,16,16,16,31],
'M':[17,27,27,21,21,17,17,17,17], 'N':[17,17,25,25,21,19,19,17,17],
'O':[14,17,17,17,17,17,17,17,14], 'P':[30,17,17,17,30,16,16,16,16],
'Q':[14,17,17,17,17,17,21,18,13], 'R':[30,17,17,17,30,20,18,17,17],
'S':[14,17,16,16,14,1,1,17,14], 'T':[31,4,4,4,4,4,4,4,4],
'U':[17,17,17,17,17,17,17,17,14], 'V':[17,17,17,17,17,10,10,4,4],
'W':[17,17,17,17,21,21,27,27,17], 'X':[17,17,10,10,4,10,10,17,17],
'Y':[17,17,17,10,4,4,4,4,4], 'Z':[31,1,1,2,4,8,16,16,31],
'0':[14,17,17,19,21,25,17,17,14], '1':[4,12,20,4,4,4,4,4,31],
'2':[14,17,1,1,2,4,8,16,31], '3':[30,1,1,1,14,1,1,1,30],
'4':[2,6,10,18,18,31,2,2,2], '5':[31,16,16,16,30,1,1,1,30],
'6':[6,8,16,16,30,17,17,17,14], '7':[31,1,1,2,2,4,4,8,8],
'8':[14,17,17,17,14,17,17,17,14], '9':[14,17,17,17,15,1,1,2,12],
' ':[0]*9, '-':[0,0,0,0,14,0,0,0,0],
}
def box(x,y,w,h,c,r=0):
    if w<1 or h<1:return
    bounds=(x,y,x+w-1,y+h-1)
    if r:d.rounded_rectangle(bounds,radius=r,fill=rgb(c))
    else:d.rectangle(bounds,fill=rgb(c))
def oval(x,y,w,h,c):d.ellipse((x,y,x+w-1,y+h-1),fill=rgb(c))
def dot(x,y,r,c):oval(x-r,y-r,2*r+1,2*r+1,c)
def line(pts,c,w=1):d.line(pts,fill=rgb(c),width=w,joint='curve')
def poly(pts,c):d.polygon(pts,fill=rgb(c))
def label(x,y,t,c,bg,size=1,bold=False):
    assert contrast(c,bg)>=4.5,(t,c,bg,contrast(c,bg))
    step=(6+int(bold))*size
    x-=(len(t)*step-size)//2
    for ch in t:
        for j,bits in enumerate(FONT[ch]):
            for i in range(5):
                if bits & (16>>i):
                    box(x+i*size,y+j*size,size+int(bold),size,c)
        x+=step

# Papier, Licht, zwei Schatten, Mittelton, Tinte, Reglergrund, Fokus, Fokusgrund.
PALETTES = (
 ('f4e7cd','fff7df','e1d1b6','bcab98','887568','392b38','513c46','ba3155','f6c4c1'),
 ('1c2c40','ecf6fa','273c51','3b5369','768fa1','101c2c','213044','c2a7ff','413c63'),
 ('e1e9df','f6f8ed','c7d6cf','9bb5ae','647f7b','143b3d','224c4c','ac2448','eac4c5')
)
# Kleine Zeichen. Der lokale Ursprung liegt in der Mitte eines 15x15-Felds.
def glyph(name,x,y,c,b):
    def rect(a,v,w,h,k=c,r=0):box(x+a,y+v,w,h,k,r)
    def rnd(a,v,r,k=c):dot(x+a,y+v,r,k)
    def path(p,w=2,k=c):line([(x+a,y+v) for a,v in p],k,w)
    def shape(p,k=c):poly([(x+a,y+v) for a,v in p],k)
    if name=='drum':
        path([(-6,-7),(-2,-3)]);path([(6,-7),(2,-3)])
        rect(-6,-3,13,11,c,3);rect(-4,-1,9,2,b,1)
        path([(-4,3),(-2,5),(0,3),(2,5),(4,3)],1,b)
    elif name=='bass':
        for u in range(-6,7):
            v=round(sin(-u*pi/6)*5)
            rect(u,v-2,1,5 if abs(u)<2 else 3)
    elif name=='chord':
        rect(3,-7,2,12)
        for j in [-5,0,5]:rect(-5,j-2,9,5,c,2);rect(-3,j,4,1,b)
    elif name=='pad':
        for a,v,r in ((-3,1,3),(0,-2,5),(3,1,3)):rnd(a,v,r)
        rect(-4,1,9,4);rect(-4,6,9,1)
    elif name=='tune':
        rect(-5,-5,2,11);rect(5,-7,2,11)
        shape([(-5,-5),(6,-7),(6,-4),(-5,-2)])
        rect(-6,3,5,5,c,2);rect(1,1,6,5,c,2)
    elif name=='keys':
        rect(-6,-7,13,15,c,1)
        for i in [-4,0,4]:rect(i-1,-7,3,8,b);rect(i,1,1,7,b)
    elif name=='harp':
        path([(-6,7),(-6,-6),(1,-4),(6,-7),(6,-3),(3,2),(-5,7)])
        for i in (-3,0,3):rect(i,-4,1,9-i)
    elif name=='fx':
        shape([(-2,-7),(0,-1),(5,1),(0,3),(-2,7),(-4,3),(-6,1),(-4,-1)])
        rect(3,-7,2,5);rect(2,-6,5,2)
    elif name=='kick':
        rnd(0,-1,6);rnd(0,-1,4,b);rnd(0,-1,2)
        path([(-3,3),(-6,7)]);path([(3,3),(6,7)])
    elif name=='snare':
        path([(-6,-7),(-2,-4)]);path([(6,-7),(2,-4)])
        rect(-6,-2,13,9,c,2);rect(-5,0,11,5,b)
        for i in (-4,-1,2):path([(i,1),(i+2,4)],1)
    elif name in ('hat','open'):
        rect(-1,-7,2,11)
        for v in (-4, 0 if name=='hat' else 2):
            rect(-6,v,13,2);rect(-4,v-1,9,1)
        path([(-5,7),(0,3),(5,7)],2)
    elif name=='clap':
        rect(-4,-1,10,9,c,3)
        for i,h in enumerate([5,7,6,4]):rect(-5+3*i,-h,2,h+3)
        path([(-7,0),(-3,5)],2)
    elif name in ('tom','rim','conga'):
        w,h={'tom':(13,12),'rim':(13,8),'conga':(11,15)}[name]
        rect(-w//2+1,-h//2+1,w,h,c,3);rect(2-w//2+1,4-h//2+1,w-4,h-6,b,1)
        rect(-w//2+1,-h//2+3,w,1,b)
    elif name=='shaker':
        rnd(3,-3,4);path([(2,-2),(-6,6)],3);path([(0,-5),(5,0)],1,b)
    elif name=='cow':
        shape([(-3,-6),(3,-6),(6,6),(-6,6)]);rect(-4,3,9,2,b)
    elif name=='bell':
        rnd(0,6,1);rect(-1,-7,3,4);rect(-5,-5,11,10,c,5);rect(-6,3,13,2)
    elif name=='groove':
        for j,mask in enumerate([5,2,5]):
            for i in range(3):
                if mask>>i&1:rect(-6+i*5,-7+j*5,3,4)
                else:rect(-6+i*5,-6+j*5,2,2)
    elif name=='arp':
        for j in range(4):rect(-7+j*4,5-4*j,4,3)
    elif name=='spiral':
        path([(0,0),(0,-2),(3,-2),(3,2),(1,4),(-4,4),(-6,2),(-6,-3),(-3,-6),(4,-6),(6,-4),(6,4),(3,7)],2)
    elif name=='more':
        for i in (-6,0,6):rnd(i,0,1)
    elif name=='down':
        rect(-2,-7,5,9);shape([(-7,0),(7,0),(0,7)])
    else:raise ValueError(name)

def stamp(x,y,art,colors,s=1):
    for j,row in enumerate(art):
        for i,p in enumerate(row):
            if p!='.':box(x+i*s,y+j*s,s,s,colors[p])
HAND = ( '...###.......','..#ooo#......','..#ooo#......','..#ooo#......',
         '..#ooo#......','..#ooo####...','..#ooo#oo##..','..#ooo#oo###.',
         '.##ooo#oo#oo#','#o#ooooooooo#','#ooooooooooo#','.#oooooooooo#',
         '..#oooooooo#.','...#oooooo#..','...########..')
def hand(x,y,c,b,s=1):stamp(x-4*s,y,HAND,{'#':c,'o':b},s)
def mush(x,y,c,b,ink,s=1):
    stamp(x-7*s,y-7*s,(
      '.....ccccc.....','...cccccoocc...','..ccccccooccc..','.cccoocccccccc.',
      '.ccoooccccccoo.','ccccooccccccooc','ccccccccccccccc','ccccccccccccccc',
      '....#ooooo#....','....#ooooo#....','....#o#o#o#....','....#o#o#o#....',
      '...#ooooooo#...','...#ooooooo#...','....#######....'),{'c':c,'o':b,'#':ink},s)
def keycap(x,y,t,twice=False):
    w=37 if len(t)==4 else 31
    r=(5,8,1)[style]
    if twice:
        box(x-w//2+3,y-6,w+2,21,fg,r)
        box(x-w//2+4,y-5,w,19,ink,r)
        box(x-w//2-2,y-12,w+4,23,paper,r+1)
        y-=1
    box(x-w//2-1,y-10,w+2,21,edge,r+1)
    box(x-w//2,y-9,w,19,ink,r)
    label(x,y-4,t,white,ink,bold=True)

def header():
    # Spur, Gerätetaste, Tempo, vier Schläge, Transport, Aufnahme.
    if style==0:
        box(0,0,240,31,light);box(0,30,240,1,edge)
        box(5,3,26,24,accent,8)
    if style==1:
        box(0,0,240,31,ink);dot(18,15,12,accent)
    if style==2:
        box(0,0,240,30,paper);box(5,3,26,23,accent)
        box(0,29,240,2,ink)
    glyph('drum',18,15,onaccent,accent)
    keycap(57,14,'SEQ' if seq else 'HOME',second)
    if second:
        for j in (87,94):
            line([(j-3,10),(j+2,15),(j-3,20)],fg,3)
    # Viertelnote und BPM
    box(102,16,8,7,fg,3)
    box(108,8,2,11,fg)
    box(113,12,6,2,fg)
    box(113,17,6,2,fg)
    label(132,11,'120',fg,headerbg,bold=True)
    for i in range(4):
        x=153+9*i
        hit=i==(2 if live else 0)
        if style==0:dot(x,15,4 if hit else 2,fg if hit else mid)
        if style==1:
            dot(x,15,4 if hit else 2,fg if hit else mid)
            if hit:dot(x,15,1,ink)
        if style==2:box(x-3,8 if hit else 12,6,15 if hit else 7,ink if hit else mid)
    if live:poly([(194,7),(207,15),(194,23)],fg)
    else:box(193,8,15,15,fg,2 if style!=2 else 0)
    dot(224,15,7,fg);dot(224,15,5,headerbg)

def param(name,x,y,c,b,dim):
    def rect(u,v,w,h,k=c,r=0):box(x+u,y+v,w,h,k,r)
    def ball(u,v,r,k=c):dot(x+u,y+v,r,k)
    def path(p,w=2,k=c):line([(x+u,y+v) for u,v in p],k,w)
    def shape(p,k=c):poly([(x+u,y+v) for u,v in p],k)
    if name=='TEMPO' and style==0:
        stamp(x-16,y-12,(
          '.........cc..c...','..........cc.cc..','..........cc.cc..','...........cccc..',
          '..........cccccc.','.....ccccccc.bcc.','cc..ccccccccccccc','cccccccccc.ccccc.',
          '.cccccccccc......','..cccccc..ccc....','..ccc.......ccc..','.cc..............',
          'cc...............'),{'c':c,'b':b},2)
    elif name=='TEMPO':
        shape([(-11,10),(-4,-10),(3,-10),(10,10)])
        shape([(-6,6),(0,-7),(5,6)],b)
        path([(0,6),(10,-8)],2);rect(5,-7,6,4)
    elif name=='LENGTH':
        for j in range(4):rect(-15+8*j,-8,6,12,c if j==0 else dim,2 if style!=2 else 0)
        rect(-15,7,30,2);rect(-15,5,2,4);rect(13,5,2,4)
    elif name=='SWING':
        if style==2:
            rect(-14,-10,28,3);path([(0,-8),(-9,6)],3);path([(0,-8),(9,6)],2,dim)
            ball(-9,6,5);ball(9,6,5,dim)
        else:
            for u,v in ((-13,-5),(-4,5),(5,-5),(14,5)):
                ball(u,v,4,c if v>0 else dim)
    elif name=='LEVEL':
        rect(-13,-4,6,9);shape([(-9,-4),(-2,-10),(-2,10),(-9,4)])
        for j in range(3):rect(2+j*5,-3-j*3,3,7+6*j)
    elif name=='PATTERN':
        for i in range(8):rect(-15+i%4*8,-7+i//4*8,6,6,c if i==0 else dim,1 if style!=2 else 0)
    elif name=='SPEED':
        for i in (-12,-2,8):
            path([(i-2,-8),(i+5,0),(i-2,8)],4)
    elif name=='80':
        if style==0:mush(x,y,c,white,b,2)
        else:
            for i in range(4):rect(-13+i*7,4-5*i,5,6+5*i,c if i<3 else dim)
    elif name=='0L':
        rect(-14,-1,28,3,dim);rect(-14,-7,4,15);rect(11,-7,3,15,dim)
    elif name=='100':
        rect(-10,-10,21,21,c,4)
        for u in (-5,5):
            for v in (-5,0,5):ball(u,v,1,b)
    elif name=='0S':
        for i in range(-2,3):rect(-14,i*4,29,1,dim)
        rect(-1,-10,2,21);ball(0,0,5)
    else:raise ValueError(name)

def controls():
    params=(('TEMPO','LENGTH','SWING','LEVEL'),('PATTERN','LENGTH','SPEED','SWING'),
            ('80','0L','100','0S'))[2 if second and seq else int(seq)]
    box(0,182,240,58,ink if style!=2 else paper)
    for i,(p,k) in enumerate(zip(params,K)):
        x=30+i*60
        t=p[0] if p.startswith('0') else p
        if style==0:
            box(x-28,185,56,52,base,9)
            box(x-15,185,30,3,k,1)
            param(p,x,205,k,base,edge)
            label(x,223,t,white,base,bold=True)
        elif style==1:
            # Unterbrochene Skala um jedes Reglersymbol
            for j in range(17):
                a=pi*(.86+1.28*j/16)
                u,v=cos(a),sin(a)
                line([(x+round(u*20),209+round(v*20)),(x+round(u*23),209+round(v*23))],
                     k if j< ((11,0,17,8) if second else (9,4,11,14))[i] else edge,2)
            param(p,x,207,k,ink,mid)
            label(x,224,t,white,ink,bold=True)
        else:
            box(x-28,184,56,36,k)
            param(p,x,201,ink,k,white)
            label(x,225,t,ink,paper,bold=True)

def playkeys():
    # Töne spielen. Der Finger und die aufsteigende Note bleiben an der Klaviatur.
    box(0,146,240,36,shade if style!=1 else paper)
    if style==2:box(0,146,240,2,ink)
    glyph('tune',14,163,fg,paper)
    for i in range(16):
        x=29+i*13
        r=(3,5,0)[style]
        box(x,150,12,28,mid,r)
        box(x,150,12,25,'b3c8d8' if style==1 else light,r)
    for n in BLACK:
        x=29+n*13
        box(x-5,150,9,16,ink,1 if style!=2 else 0)
    hand(87,164,ink,white)

def grove():
    # Acht Pilze mit einer 4x4-Matrix im Boden.
    for x,y in ((4,56),(33,41),(68,47),(104,54),(128,44),(170,53),(206,41),(234,48)):
        dot(x,y,1,edge);dot(x+5,y-4,1,mid)
    for x in (0,44,122,188,241):
        oval(x-58,91,117,60,shade)
    box(0,110,240,36,shade)
    for i,t in enumerate(TRACKS):
        x=15+30*i
        a=(47,61,54,65,52,59,64,55)[i]
        col=accent if i==0 else base
        oval(x-14,99,29,8,edge)
        box(x-11,a+8,23,104-a-8,col,6)
        if i:box(x-9,a+9,19,102-a-9,light,5)
        for dy,w in enumerate((7,13,17,19,21,23,25,25,27,27,27,29,29,29,29,27,25)):
            box(x-w//2,a+dy,w,1,col)
        glyph(t,x,91,col if i else light,light if i else col)
        dot(x-6,a+9,2,light);dot(x+2,a+5,3,light);dot(x+8,a+11,1,light)
        box(x-12,111,25,29,accent if i==0 else paper,6)
        for j in range(16):
            v=white if i==0 and j%4==0 else ('cf5d70' if i==0 else edge)
            box(x-9+5*(j%4),116+5*(j//4),4,4,v,1)
    for x in range(0,241,30):
        line([(x-4,98),(x,103),(x+3,96)],mid,2)
    for x in (-6,0,6):dot(15+x,40-abs(x)//2,1,accent)

def sonar():
    # Die acht Abnehmer sitzen auf einer Ellipse.
    for w,h in ((184,78),(159,58)):
        d.ellipse((120-w//2,88-h//2,120+w//2,88+h//2),outline=rgb(edge))
    for j in range(33):
        x=56+j*4
        a=round((.55+.45*cos((j-16)*1.5))*(14+3*sin(j*.61)))
        box(x-1,88-a,2,2*a+1,mid,1)
    dot(120,88,24,paper);dot(120,88,21,edge);dot(120,88,19,ink)
    mush(119,87,mid,light,ink,2)
    coords=((51,59),(120,49),(189,59),(213,88),(189,117),(120,127),(51,117),(27,88))
    for i,((x,y),t) in enumerate(zip(coords,TRACKS)):
        dot(x,y,17,accent if not i else paper)
        dot(x,y,15,ink if not i else edge)
        dot(x,y,13,accent if not i else shade)
        glyph(t,x,y,ink if not i else light,accent if not i else shade)
        if not i:
            for j in range(4):
                dot(x-9+j*6,y+19,2,accent)

def tape():
    for i,t in enumerate(TRACKS):
        x=4+(i//4)*119
        y=35+(i%4)*27
        c,b=(white,accent) if not i else (ink,light)
        box(x,y,113,25,b)
        box(x,y,26,25,accent if not i else ink)
        glyph(t,x+12,y+12,light,accent if not i else ink)
        for j in range(16):
            u=x+31+j*5
            box(u,y+3,3,2,paper if i else blush)
            box(u,y+20,3,2,paper if i else blush)
            h=13 if not i and j%4==0 else (7 if j%4==0 else 3)
            box(u,y+12-h//2,3,h,c if not i or j%4==0 else edge)
        for v in (0,24):dot(x+26,y+v,2,paper)

def pages(y):
    for j in range(4):
        box(6+j*12,y-3,10,7,fg if j==0 else edge,(3,3,0)[style])
    label(217,y-4,'KICK',fg,paper,bold=True)

def grid():
    pages(40)
    for j in range(4):
        x=22+54*j
        if style==0:box(x,49,52,94,shade,6)
        elif style==1:box(x,49,52,94,shade,4)
        else:box(x,49,52,94,shade if j%2==0 else light)
    if style!=2:
        box(2,49,236,15,blush,7)
        box(2,49,17,15,accent,5)
    else:box(0,49,240,15,accent)
    for row,t in enumerate(KIT[:6]):
        y=56+row*16
        glyph(t,10,y,onaccent if row==0 else fg,accent if row==0 else paper)
        if style==1:box(26,y,207,1,edge)
        for j in range(16):
            x=28+54*(j//4)+13*(j%4)
            hit=(row==0 and j%4==0) or (row==1 and j in (4,12))
            color=accent if row==0 else fg
            if style==0:
                dot(x,y,5 if hit else 3,color if hit else edge)
                if hit:dot(x-1,y-1,1,light)
            elif style==1:
                dot(x,y,6 if hit else 2,color if hit else mid)
                if hit:dot(x,y,3,ink);dot(x,y,1,color)
            else:
                box(x-5,y-5,11,11,white if row==0 and hit else ink if hit else blush if row==0 else edge)
                if not hit:box(x-4,y-4,9,9,accent if row==0 else shade if j//4%2==0 else light)
    # Laufmarke in Schritt 12
    x=175
    poly([(x-6,40),(x+6,40),(x,47)],fg)
    box(x-5,49,11,94,fg,5 if style!=2 else 0)
    for j in range(6):dot(x,56+j*16,2,paper)

def shortcuts(y=164):
    for x,t,g in [(30,'SEL','more'),(110,'ARP','arp'),(190,'FX','spiral')]:
        keycap(x,y,t)
        glyph(g,x+30,y,fg,paper)

def stepmarks(y):
    for j in range(16):
        x=7+15*j
        if j==0:
            box(0,y-12,14,27,accent,5)
        if style==0:
            if j%4==0:
                cap=light if j==0 else ink
                hole=accent if j==0 else light
                oval(x-6,y-7,13,13,cap);box(x-6,y,13,6,hole)
                box(x-2,y,5,7,cap)
                dot(x-2,y-3,1,hole);dot(x+2,y-5,1,hole)
            else:dot(x,y,2,edge)
        else:
            dot(x,y,6 if j%4==0 else 2,ink if j%4==0 else mid)
            if j%4==0:dot(x,y,3,light);dot(x,y,1,ink)

def tickets():
    # Beim zweiten Druck hängen die Spuren wie gestanzte Reiter über den Schritten.
    if seq:pages(41)
    else:shortcuts(47)
    y=52 if seq else 65
    box(0,y,240,44,shade)
    for i,n in enumerate(BLACK):
        x=n*15
        col=accent if not i else ink if seq or i<8 else edge
        h=42 if i%2==0 else 27
        box(x-7,y,14,h,col)
        poly([(x-7,y+h),(x+6,y+h),(x,y+h+7)],col)
        if seq or i<8:
            glyph((KIT if seq else TRACKS)[i],x,y+h-10,light,col)
            if not i:mush(x,y+10,light,blush,accent)
            else:box(x-3,y+4,7,3,shade)
    for i in range(16):
        x=i*15
        col=light if seq or i<2 else shade
        a=y+53
        box(x,a,15,177-a,col)
        if i:
            for j in range(a+3,176,5):box(x-1,j,1,3,edge)
        for v in (a,177):dot(x,v,2,paper)
        box(x+4,169,7,4,paper if col==shade else edge)
    if seq:
        for i in range(16):
            x=15*i+7
            if i%4==0:
                box(x-6,114,13,24,accent if i==0 else ink)
                box(x-3,121,7,10,light)
            else:box(x-3,121,7,10,edge)
        for j in range(4):
            box(j*60+3,158,54,3,ink)
            box(j*60+3,154,2,6,ink)
            box(j*60+55,154,2,6,ink)
        hand(10,140,ink,light,2)
    else:
        glyph('groove',7,149,ink,light)
        glyph('chord',22,149,ink,light)
        hand(15,108,ink,light,2)

def keyboard():
    # Originale 3-2-3-2-1-Anordnung.
    if style==2:return tickets()
    if seq:pages(41)
    top=54 if seq else 38
    bottom=153 if seq else 141
    radius=4
    if style==1:
        # Getrennte Tastenreihen mit einem Leuchtring pro aktiver Taste.
        gap=top+47
        for i,n in enumerate(BLACK):
            x=n*15
            k=accent if i==0 else ink
            box(x-7,top,15,44,accent if i==0 else mid if seq or i<8 else edge,7)
            box(x-6,top+1,13,42,k,6)
            if seq or i<8:dot(x,top+(11 if i%2==0 else 32),2,ink if not i else edge)
        for i in range(16):
            x=15*i
            b='b3c8d8' if seq or i<2 else edge
            box(x,gap,14,bottom-gap,b,7)
            if not seq and i<2:dot(x+7,gap+6,2,ink)

    else:
        # Versetzte Tasten mit geschnitzter Vorderkante.
        box(0,top,240,bottom-top,edge,radius)
        for i in range(16):
            x=i*15
            b=light if seq or i<2 else shade
            box(x,top,14,bottom-top,mid if seq or i<2 else edge,radius)
            box(x,top,14,bottom-top-5,b,radius)
        for i,n in enumerate(BLACK):
            x=n*15
            k=accent if not i else ink if seq or i<8 else mid
            h=49
            box(x-7,top,15,h+4,edge,radius)
            box(x-7,top,15,h,k,radius)
            if i>0:box(x-7,top,1,h-4,mid if seq or i<8 else edge)
            box(x-4,top+h-6,9,2,blush if i==0 else mid,1)
    for i,t in enumerate(KIT if seq else TRACKS):
        x=15*BLACK[i]
        y=top+(29 if i%2==0 else 12)
        glyph(t,x,y,onaccent if not i else light,accent if not i else ink)
    if style==0:mush(15,top+10,light,blush,accent)
    if seq:
        stepmarks(bottom-23)
        for i in range(4):
            x=i*60
            box(x+2,bottom+3,55,3,fg if not i else mid,1)
        hand(10,143,ink,light,2)
    else:
        hand(15,top+39,light if style==1 else ink,ink if style==1 else light,2)
        glyph('groove',7,bottom-19,ink,light)
        glyph('chord',22,bottom-19,ink,light)
        shortcuts()

def idle():
    # HOME gehalten: Die vier Regler sind in dieser Ansicht unbelegt.
    box(0,182,240,58,ink if style==0 else shade)
    for i in range(4):
        x=30+60*i
        if style==2:
            box(x-28,186,56,48,paper)
            dot(x,209,11,edge);dot(x,209,8,paper)
        elif style==1:
            for j in range(17):
                a=pi*(.86+1.28*j/16)
                dot(x+round(cos(a)*20),210+round(sin(a)*20),1,edge)
            dot(x,210,13,edge);dot(x,210,11,paper)
        else:
            box(x-28,185,56,52,base,9)
            dot(x,212,13,ink);dot(x,209,12,mid);dot(x,209,10,base)
        box(x-1,201,3,6,edge if style==0 else mid,1)

def render(s,view):
    global d,style,seq,second,live,paper,light,shade,edge,mid,ink,base,accent,blush
    global fg,white,onaccent,headerbg
    style=s
    paper,light,shade,edge,mid,ink,base,accent,blush=PALETTES[s]
    fg=light if style==1 else ink
    white=light
    onaccent=ink if style==1 else light
    headerbg=(light,ink,paper)[style]
    seq=view in ('A05','A06')
    second=view in ('A03','A06')
    live=view=='A05'
    im=Image.new('RGB',(240,240),rgb(paper))
    d=ImageDraw.Draw(im)
    header()
    if second:keyboard()
    else:
        if seq:grid()
        else:(grove,sonar,tape)[style]()
        playkeys()
    if second and not seq:idle()
    else:controls()
    return im

def main():
    for s,name in enumerate(NAMES):
        sheet=Image.new('RGB',(960,240))
        for i,v in enumerate(VIEWS):
            im=render(s,v)
            assert all(rgb(bytes(color).hex())==color for _,color in im.getcolors())
            im.save(OUT/f'r{s+1}-{v}.png')
            sheet.paste(im,(i*240,0))
        sheet.resize((2880,720),Image.Resampling.NEAREST).save(OUT/f'richtung-{s+1}.png')
        print(s+1,name)
if __name__=='__main__':main()
