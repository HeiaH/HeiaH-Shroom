"""MYCEL · Runde 1b · Lochstreifen bei Nacht. Python + Pillow, keine externen Grafik- oder Schriftdateien."""
from pathlib import Path
from PIL import Image, ImageDraw

OUT = Path(__file__).resolve().parent
VIEWS = ('A02','A03','A05','A06')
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
def label(x,y,t,c,bg):
    assert contrast(c,bg)>=4.5,(t,c,bg,contrast(c,bg))
    step=7
    x-=(len(t)*step-1)//2
    for ch in t:
        for j,bits in enumerate(FONT[ch]):
            for i in range(5):
                if bits & (16>>i):
                    box(x+i,y+j,2,1,c)
        x+=step


# Ein Eintrag pro Rolle. Für die Zeichnung und für farben.md gilt dieselbe Palette.
well = '100e13'
case = '1c171c'
panel = '292126'
tape = '392c2d'
rail = '483638'
key = '594341'
lip = '957766'
quiet = 'b48f80'
sand = 'd5b398'
cream = 'fff2d6'
focus = 'd6a5ff'
bed = '392544'
periwinkle = 'b485dd'

COLORS = {
    well: 'Tiefe Prägung für Stanzlöcher, schwarze Tasten und Knöpfe',
    case: 'Gehäusegrund',
    panel: 'Bedienfeld',
    tape: 'Papier des Lochstreifens',
    rail: 'Verstärkung des Papiers an Reitern und Vierergruppen',
    key: 'Spielfläche der weißen Tasten',
    lip: 'Lichtkante an geschnittenen Rändern',
    quiet: 'Inaktive Markierung',
    sand: 'Orientierungslinien an Knöpfen, Takt und Vierergruppen',
    cream: 'Vordergrundlicht für Schrift, Zeichen und gesetzte Schritte',
    focus: '**Gewählt** · Flieder',
    bed: 'Schatten der Auswahl',
    periwinkle: 'Inaktive Lochposition in der Auswahl',
}
RESERVE = {
    'ff4558':'Aufnahme aktiv, gefüllter Kreis',
    'ff6852':'Nein, Kreuz',
    '3cdd96':'Ja, Haken',
    'ff9780':'Stufe I · Koralle',
    'ffbe70':'Stufe II · Aprikose',
    'edeb84':'Stufe III · Zitrone',
    'adda65':'Stufe IV · Birne',
    '45d6ce':'Stufe V · Türkis',
    '759bff':'Stufe VI · Kornblume',
    'ff92bc':'Stufe VII · Rosa',
}

def check(c, bg):
    assert contrast(c, bg) >= 4.5, (c, bg, contrast(c, bg))

# 15 × 15 echte Zeichenpixel, auch bei schmalen Instrumenten.
def glyph(name,x,y,c,b):
    check(c,b)
    def rect(a,v,w,h,k=c,r=0):box(x+a,y+v,w,h,k,r)
    def rnd(a,v,r,k=c):dot(x+a,y+v,r,k)
    def path(p,w=2,k=c):line([(x+a,y+v) for a,v in p],k,w)
    def shape(p,k=c):poly([(x+a,y+v) for a,v in p],k)
    if name=='drum':
        for j in range(5):
            rect(-7+j,-7+j,2,2)
            rect(6-j,-7+j,2,2)
        rect(-7,-3,15,11,c,3)
        rect(-5,-1,11,2,b,1)
        path([(-5,3),(-3,5),(0,3),(3,5),(5,3)],1,b)
    elif name=='bass':
        for u,(top,end) in enumerate(((0,3),(2,5),(4,6),(5,7),(4,7),(2,6),
                                      (-1,4),(-3,3),(-4,1),(-6,-2),(-7,-4),
                                      (-7,-5),(-6,-4),(-5,-2),(-3,0))):
            rect(u-7,top,1,end-top+1)
    elif name=='chord':
        rect(5,-7,3,13)
        for j in (-5,0,5):
            rect(-7,j-2,13,5,c,2)
            rect(-4,j,8,1,b)
            if j<5:rect(-7,j+2,11,1,b)
    elif name=='pad':
        for a,v,r in ((-4,0,3),(0,-3,4),(4,0,3)):rnd(a,v,r)
        rect(-5,1,11,3)
        rect(-5,6,11,2)
    elif name=='tune':
        rect(-5,-5,2,11)
        rect(5,-7,3,10)
        shape([(-5,-5),(7,-7),(7,-4),(-5,-2)])
        rect(-7,2,6,6,c,2)
        rect(1,0,7,6,c,2)
    elif name=='keys':
        rect(-7,-7,15,15,c,1)
        for i in (-4,0,4):
            rect(i-1,-7,3,8,b)
            rect(i,1,1,7,b)
    elif name=='harp':
        shape([(-7,7),(-7,-6),(0,-5),(7,-7),(7,-3),(4,2),(-4,7)])
        for i,h in ((-4,10),(-1,8),(2,6),(5,3)):rect(i,-3,1,h-1,b)
    elif name=='fx':
        shape([(-2,-7),(0,-1),(5,1),(0,3),(-2,7),(-4,3),(-7,1),(-4,-1)])
        rect(4,-7,2,5)
        rect(2,-6,6,2)
    elif name=='kick':
        rnd(0,-1,6);rnd(0,-1,4,b);rnd(0,-1,2)
        for j in range(4):
            rect(-4-j,3+j,2,2)
            rect(3+j,3+j,2,2)
    elif name=='snare':
        for j in range(4):
            rect(-7+j,-7+j,2,2)
            rect(6-j,-7+j,2,2)
        rect(-7,-2,15,10,c,2)
        rect(-6,0,13,6,b)
        for i in (-5,-1,3):path([(i,1),(i+2,4)],1)
    elif name in ('hat','open'):
        rect(-1,-7,3,11)
        if name=='hat':
            rect(-7,-3,15,3)
            rect(-4,-4,9,1)
        else:
            path([(-7,-3),(5,-7)],1)
            path([(-7,-2),(6,-6)],1)
            rect(-7,1,15,2)
        for i in range(4):rect(-2-i,3+i,2,2);rect(1+i,3+i,2,2)
    elif name=='clap':
        rect(-4,-1,12,9,c,3)
        for i,h in enumerate((5,7,6,4)):rect(-4+3*i,-h,2,h+3)
        for j in range(5):rect(-7+j,j,3,2)
    elif name=='tom':
        rect(-7,-7,15,15,c,4)
        rect(-7,-5,15,1,b)
        rect(-5,-2,11,7,b,1)
    elif name=='rim':
        rect(-7,-2,15,10,c,4)
        rect(-5,1,11,4,b,1)
        for j in range(6):rect(-5+j,-7+j,2,2)
    elif name=='conga':
        rect(-4,-7,9,2)
        rect(-6,-4,13,2)
        shape([(-7,-2),(-4,7),(4,7),(7,-2)])
        shape([(-4,0),(-2,5),(2,5),(4,0)],b)
    elif name=='shaker':
        rnd(3,-3,4)
        for j in range(9):rect(-7+j,5-j,3,3)
        path([(0,-5),(5,0)],1,b)
    elif name=='cow':
        rect(-3,-7,7,5,c,1)
        rect(-1,-6,3,3,b)
        shape([(-4,-4),(4,-4),(7,7),(-7,7)])
        rect(-4,4,9,2,b)
    elif name=='bell':
        rnd(0,6,1);rect(-1,-7,3,4);rect(-5,-5,11,10,c,5)
        rect(-7,3,15,2)
    elif name=='groove':
        for i in range(3):
            for j in range(3):
                u,v=-7+i*5,-7+j*5
                if (i+j)%2==0:rect(u,v,4,4)
                else:rect(u+1,v+1,2,2)
    elif name=='arp':
        for j in range(4):rect(-7+j*4,5-4*j,4,3)
    elif name=='spiral':
        path([(0,0),(0,-2),(3,-2),(3,2),(1,4),(-4,4),(-6,2),
              (-6,-3),(-3,-6),(4,-6),(6,-4),(6,4),(3,7)],2)
    elif name=='more':
        for i in (-6,0,6):rnd(i,0,1)
    else:raise ValueError(name)

# Eigene Schnitte für das feine Raster. Keine Skalierung der großen Zeichen.
SMALL = {
    'kick': ('....#####....','...#######...','..##.....##..','.##...#...##.',
             '.##..###..##.','.##..###..##.','.##...#...##.','..##.....##..',
             '...#######...','..#########..','.##.......##.','##.........##'),
    'snare': ('##.........##','.##.......##.','..##.....##..','...#.....#...',
              '.###########.','#############','#...........#','#.#..#..#...#',
              '#..#..#..#..#','#...#..#..#.#','#############','.###########.'),
    'hat': ('......#......','.....###.....','...#######...','#############',
            '#############','......#......','......#......','......#......',
            '.....###.....','....##.##....','...##...##...','..##.....##..'),
    'open': ('..........##.','......######.','...######....','#####.#......',
             '##....#......','......#......','#############','#############',
             '......#......','.....###.....','...###.###...','..##.....##..'),
    'clap': ('......##.....','...##.##.##..','...##.##.##.#','...##.##.##.#',
             '...##.##.##.#','##.##########','#############','.############',
             '..##########.','...#########.','....#######..','.....#####...'),
    'tom': ('..#########..','.###########.','.............','#############',
            '#############','##.........##','##.........##','##.........##',
            '##.........##','.##.......##.','.###########.','..#########..')
}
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

def keycap(x,y,t,twice=False,large=False):
    w=(42 if large else 37 if len(t)==4 else 31)
    h=25 if large else 19
    left=x-w//2
    top=y-h//2
    if twice:
        box(left+3,top+3,w+1,h+1,sand,3)
        box(left+4,top+4,w-1,h-1,well,2)
        top-=2
        y-=2
    box(left,top,w,h+2,lip,3)
    box(left,top,w,h,sand,3)
    box(left+1,top+1,w-2,h-2,well,2)
    label(x,y-4,t,cream,well)

def tag(x,y,w,h,c,bg):
    box(x,y,w,h,c,2)
    for xx in (x,x+w-1):dot(xx,y+h//2,1,bg)

def header():
    box(0,0,240,30,panel)
    box(0,29,240,1,rail)
    tag(4,3,27,23,focus,panel)
    glyph('drum',17,14,well,focus)
    keycap(57,14,'SEQ' if seq else 'HOME',second)
    if second:
        for u in (83,90):
            for i in range(11):box(u+5-abs(i-5),9+i,3,1,cream)
    box(102,16,8,7,cream,3)
    box(108,8,2,11,cream)
    for y in (12,17):box(113,y,6,2,sand)
    label(132,11,'120',cream,panel)
    for i in range(4):
        hit=i==(2 if live else 0)
        box(150+9*i,8 if hit else 12,6,15 if hit else 7,cream if hit else sand,1)
    if live:poly([(194,7),(207,15),(194,23)],cream)
    else:box(193,8,15,15,cream,1)
    dot(224,15,7,cream)
    dot(224,15,5,panel)

def param(name,x,y,c,b,dim):
    def rect(u,v,w,h,k=c,r=0):box(x+u,y+v,w,h,k,r)
    def ball(u,v,r,k=c):dot(x+u,y+v,r,k)
    def path(p,w=2,k=c):line([(x+u,y+v) for u,v in p],k,w)
    def shape(p,k=c):poly([(x+u,y+v) for u,v in p],k)
    def bar(u,v,w,h,on):
        rect(u,v,w,h,c if on else dim)
        if not on:rect(u+1,v+1,w-2,h-2,b)
    check(c,b)
    check(dim,b)
    if name=='TEMPO':
        shape([(-11,10),(-4,-10),(3,-10),(10,10)])
        shape([(-6,6),(0,-7),(5,6)],b)
        path([(0,6),(10,-8)],2);rect(5,-7,6,4)
    elif name=='LENGTH':
        for j in range(4):bar(-15+8*j,-8,6,12,j==0)
        rect(-15,7,30,2);rect(-15,5,2,4);rect(13,5,2,4)
    elif name=='SWING':
        rect(-14,-10,28,3);path([(0,-8),(-9,6)],3);path([(0,-8),(9,6)],2,dim)
        ball(-9,6,5);ball(9,6,5,dim);ball(9,6,3,b)
    elif name=='LEVEL':
        rect(-13,-4,6,9);shape([(-9,-4),(-2,-10),(-2,10),(-9,4)])
        for j in range(3):rect(2+j*5,-3-j*3,3,7+6*j)
    elif name=='PATTERN':
        for i in range(8):bar(-15+i%4*8,-7+i//4*8,6,6,i==0)
    elif name=='SPEED':
        for i in (-12,-2,8):
            path([(i-2,-8),(i+5,0),(i-2,8)],4)
    elif name=='80':
        for i in range(4):bar(-13+i*7,4-5*i,5,6+5*i,i<3)
    elif name=='0L':
        rect(-9,-1,23,3,dim);rect(-14,-7,4,15);rect(11,-7,3,15,dim)
    elif name=='100':
        rect(-10,-10,21,21,c,4)
        for u in (-5,5):
            for v in (-5,0,5):ball(u,v,1,b)
    elif name=='0S':
        for i in range(-2,3):rect(-14,i*4,29,1,dim)
        rect(-2,-10,4,21,b);ball(0,0,6,b)
        rect(-1,-10,2,21);ball(0,0,5)
    else:raise ValueError(name)

def controls():
    params=(('TEMPO','LENGTH','SWING','LEVEL'),('PATTERN','LENGTH','SPEED','SWING'),
            ('80','0L','100','0S'))[2 if second and seq else int(seq)]
    for i,(p,k) in enumerate(zip(params,K)):
        x=30+60*i
        box(x-28,184,56,54,panel,4)
        param(p,x,202,k,panel,quiet)
        label(x,222,p[0] if p.startswith('0') else p,cream,panel)

def playkeys():
    glyph('tune',14,163,cream,case)
    for i in range(16):
        x=29+i*13
        box(x,150,12,28,rail,1)
        box(x,150,12,25,key,1)
        box(x+1,150,10,1,lip)
        box(x+1,173,10,2,lip)
    for n in BLACK:
        x=29+n*13
        box(x-5,150,9,16,well,1)
        box(x-3,152,5,1,key)
    hand(87,164,well,cream)

def tapes():
    # Die Notenlöcher liegen zwischen zwei Reihen dunkler Transportlöcher.
    for i,t in enumerate(TRACKS):
        x=4+(i//4)*119
        y=34+(i%4)*28
        face,tab=(tape,rail) if i else (bed,focus)
        box(x,y,113,25,face,2)
        box(x,y,26,25,tab,2)
        glyph(t,x+12,y+12,cream if i else well,tab)
        for j in range(16):
            u=x+31+j*5
            for v in (3,20):box(u,y+v,3,2,well)
            h=3 if j%4 else 7 if i else 13
            c=(quiet if i else periwinkle) if j%4 else (cream if i else focus)
            box(u,y+12-h//2,3,h,c)
        for v in (0,24):dot(x+26,y+v,2,case)

def pages():
    for j in range(4):
        box(5+j*12,36,10,7,focus if not j else quiet,1)
        if j:box(6+j*12,37,8,5,case)
    label(217,35,'KICK',cream,case)

def grid():
    pages()
    for j in range(4):
        box(22+54*j,49,52,95,tape if j%2==0 else rail,2)
    box(3,49,233,15,bed,2)
    tag(3,49,17,15,focus,bed)
    for row,t in enumerate(KIT[:6]):
        y=56+row*16
        stamp(5,y-6,SMALL[t],{'#':well if not row else cream})
        for j in range(16):
            x=28+54*(j//4)+13*(j%4)
            hit=(row==0 and j%4==0) or (row==1 and j in (4,12))
            if hit:
                box(x-5,y-5,11,11,cream if row else focus,1)
            else:
                box(x-5,y-5,11,11,lip if row else periwinkle,1)
                box(x-4,y-4,9,9,well,1)
    # Der Kopf liest Schritt 12. Durch seine sechs Löcher sieht man das Gehäuse.
    x=175
    poly([(x-6,39),(x+6,39),(x,46)],cream)
    box(x-5,49,11,95,cream,1)
    for j in range(6):dot(x,56+j*16,2,well)

def shortcuts():
    for x,t,g in ((27,'SEL','more'),(107,'ARP','arp'),(187,'FX','spiral')):
        keycap(x,53,t,large=True)
        glyph(g,x+37,53,cream,case)

def tab(x,y,h,name,chosen):
    # Ein schwarzer Reiter läuft unten in eine gestanzte Spitze aus.
    fill,mark=(focus,well) if chosen else (well,cream)
    box(x-9,y,19,h-9,fill)
    for i in range(9):
        box(x-9+i,y+h-7+i,19-2*i,1,panel)
        box(x-9+i,y+h-9+i,19-2*i,1,fill)
    if chosen:mush(x,y+10,well,focus,well)
    else:box(x-4,y+7,9,4,lip,1)
    glyph(name,x,y+h-21,mark,fill)

def long_keys():
    # Die elf weißen Tasten füllen die Breite ohne Versatz am Rand.
    edges=[round(n*240/11) for n in range(12)]
    for i,a in enumerate(edges[:-1]):
        w=edges[i+1]-a
        fill=key if i<2 else tape
        box(a,78,w,157,fill)
        if i>=2:box(a,78,w,58,rail)
        box(a+1,228,w-1,4,rail if i<2 else panel)
        box(a+2,227,w-3,1,lip if i<2 else rail)
        if i:
            for y in range(151,233,5):
                box(a,y,1,3,well)
                box(a+1,y,1,3,key if i>2 else lip)
        for y in (78,234):dot(a,y,3,case)
        box(a+w//2-5,216,10,6,lip if i<2 else key,1)
        box(a+w//2-5,216,10,5,well,1)
    dot(239,234,3,case)
    for i,name in enumerate(TRACKS):
        tab(edges[BLACK[i]],78,67,name,i==0)
    hand(edges[1],148,well,cream,2)
    glyph('groove',11,193,cream,key)
    glyph('chord',33,193,cream,key)

def step_keys():
    # Elf Instrumente über sechzehn Schritten. Nur die Gruppen teilen den Abstand.
    box(0,50,240,44,key)
    centres=[]
    u=2
    for count in (3,2,3,2,1):
        for _ in range(count):
            centres.append(u+9)
            u+=20
        u+=4
    for i,name in enumerate(KIT):
        tab(centres[i],50,53,name,i==0)
    for j in range(16):
        x=15*j+7
        box(x-7,107,15,71,bed if not j else key if (j//4)%2==0 else rail)
        if j:
            for y in range(112,176,5):box(x-7,y,1,3,well)
        for y in (107,177):dot(x-7,y,2,case)
        box(x-3,170,7,4,well)
        if j%4==0:
            box(x-5,112,11,20,cream if j else focus,1)
            box(x-3,118,7,9,well)
        else:
            box(x-3,118,7,9,well,1)
    dot(239,177,2,case)
    for j in range(4):
        x=j*60
        box(x+3,165,54,2,sand)
        for a in (3,55):box(x+a,162,2,5,sand)
    # Ein Segment kürzer am Zeigefinger, damit die erste Klammer frei bleibt.
    stamp(0,133,HAND[:3]+HAND[4:],{'#':well,'o':cream},2)

def render(view):
    global d,seq,second,live
    seq=view in ('A05','A06')
    second=view in ('A03','A06')
    live=view=='A05'
    im=Image.new('RGB',(240,240),rgb(case))
    d=ImageDraw.Draw(im)
    header()
    if second:
        if seq:
            pages()
            step_keys()
        else:
            shortcuts()
            long_keys()
    else:
        if seq:grid()
        else:tapes()
        playkeys()
    if view!='A03':controls()
    return im

def check_palette():
    # Kontrast nach der Quantisierung. Texte und Piktogramme werden zusätzlich
    # beim Zeichnen direkt gegen ihren jeweiligen Hintergrund geprüft.
    codes = [*COLORS, *K, *RESERVE]
    assert len(set(map(rgb,codes))) == len(codes)
    for c in (*K, *RESERVE, cream, focus, sand, quiet):
        check(c,panel)
    for c,bg in ((lip,well),(quiet,tape),(periwinkle,bed),(focus,bed),
                 (focus,key),(cream,key),(sand,key),(well,focus),
                 (cream,rail),(cream,tape),(cream,case),(sand,well)):
        check(c,bg)

def check_symbols():
    global d
    for name in TRACKS+KIT:
        test=Image.new('RGB',(21,21),rgb(well))
        d=ImageDraw.Draw(test)
        glyph(name,10,10,cream,well)
        # Die Außenpixel liegen bei ±7, bezogen auf die gemeinsame Mitte.
        bounds=test.convert('L').point(lambda v: 255 if v>128 else 0).getbbox()
        assert bounds==(3,3,18,18),(name,bounds)
    assert all(len(art)<=13 and 16-len(art)>=3 for art in SMALL.values())
    assert SMALL['hat']!=SMALL['open']

def main():
    check_palette()
    check_symbols()
    used=set()
    knobs=set(map(rgb,K))
    sheet=Image.new('RGB',(960,240))
    for i,v in enumerate(VIEWS):
        im=render(v)
        colors={color for _,color in im.getcolors()}
        used.update(colors)
        assert all(rgb(bytes(color).hex())==color for color in colors)
        assert (colors & knobs)==(set() if v=='A03' else knobs)
        assert all(color not in knobs for _,color in im.crop((0,0,240,184)).getcolors())
        im.save(OUT/f'd-{v}.png')
        sheet.paste(im,(i*240,0))
    assert used==set(map(rgb,(*COLORS,*K)))
    sheet.resize((2880,720),Image.Resampling.NEAREST).save(OUT/'dunkel.png')

if __name__=='__main__':main()
