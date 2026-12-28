"""Pixel art source. Run through pack.py with a localized text catalog T."""
from PIL import Image, ImageDraw

arrays = {}
def array(name,data,size=1):
    arrays[name]=(bytes(data) if size==1 else tuple(data),size)

def tiles(im):
    return b''.join(im.crop((x,y,x+8,y+8)).tobytes()
        for y in range(0,im.height,8) for x in range(0,im.width,8))

# Six shades per tooth. Indices 145..147 belong to the progress bars.
enamel = '594467 97777e cba787 eecba0 ffe5aa fff9e1'.split()
clean = '22769d 5ebecf 99eceb dfffff ffffff ffffff'.split()
pal = ['000000']+enamel*24+['39426a','43ecce','79dfff']+['000000']*12
def col(c):
    if isinstance(c,int): return c
    if c not in pal[160:]: pal.append(c)
    return pal.index(c,160)

def rgb(c):
    r,g,b=bytes.fromhex(c)
    return (b>>3)*1024+(g>>3)*32+(r>>3)
def box(x,y,x1,y1,c,r=0):
    if r: d.rounded_rectangle((x,y,x1,y1),radius=r,fill=col(c))
    else: d.rectangle((x,y,x1,y1),fill=col(c))
def oval(x,y,x1,y1,c):
    d.ellipse((x,y,x1,y1),fill=col(c))
def poly(points,c):
    d.polygon(points,fill=col(c))
def line(points,c,w=1):
    d.line(points,fill=col(c),width=w)
def p(x,y,c):d.point((x,y),fill=col(c))
def canvas(w,h):
    global im,d
    im=Image.new('P',(w,h))
    d=ImageDraw.Draw(im)

navy='19204b'
ink='291d50'
sea='107eac'
white='ffffff'
sun='ffdf43'
aqua='62f8e6'
font={
'A':'0e11111f111111','B':'1e11111e11111e','C':'0f10101010100f',
'D':'1e11111111111e','E':'1f10101e10101f','F':'1f10101e101010',
'G':'0f10101711110f','H':'1111111f111111','I':'0e04040404040e',
'J':'0702020212120c','K':'11121418141211','L':'1010101010101f',
'M':'111b1515111111','N':'11191915131311','O':'0e11111111110e',
'P':'1e11111e101010','Q':'0e11111115120d','R':'1e11111e141211',
'S':'0f10100e01011e','T':'1f040404040404','U':'1111111111110e',
'V':'111111110a0a04','W':'1111111515150a','X':'11110a040a1111',
'Y':'11110a04040404','Z':'1f01020408101f','!':'04040404040004',
'0':'0e11111111110e','1':'040c040404040e','2':'1e01010e10101f',
'3':'1e01010e01011e','4':'02060a121f0202','5':'1f10101e01011e',
'6':'0e10101e11110e','7':'1f010204080808','8':'0e11110e11110e',
'9':'0e11110f01010e',':':'00040400040400',' ':'00000000000000'
}
def width(s,z=2):
    return sum(4 if a==' ' else 3 if a=='!' else 6 for a in s)*z-z
def label(x,y,s,c,z=2,b=0):
    assert 0<=x and x+width(s,z)+b<=im.width, s
    for a in s:
        if a=='!':x-=2*z
        for row,v in enumerate(bytes.fromhex(font[a])):
            for i in range(5):
                if v&(16>>i):
                    box(x+i*z,y+row*z,x+i*z+z-1+b,y+row*z+z-1,c)
        x+=(4 if a==' ' else 5 if a=='!' else 6)*z

def bubble(x,y,r):
    oval(x-r,y-r,x+r,y+r,'96f9ff')
    oval(x-r+1,y-r+1,x+r-1,y+r-1,'48d9ec')
    oval(x-r+2,y-r+1,x+r-1,y+r-3,'62eaf1')
    box(x-r//2-1,y-r//2-1,x-r//2+1,y-r//2,white,1)
    p(x+1,y+r-1,white)
def glint(x,y,r,c):
    for i in range(-r,r+1):
        a=max(0,r-abs(i)*3)
        box(x-a,y+i,x+a,y+i,c)
def mouth():
    # Draw a symmetric contour with a slight cupid's bow in the upper lip.
    def layer(top,bot,c):
        curve=top+bot[::-1]
        poly(curve,c)
        poly([(239-x,y) for x,y in curve],c)
    layer([(5,73),(9,64),(19,55),(45,42),(79,34),(120,35)],
          [(5,81),(13,97),(26,111),(46,122),(75,132),(99,138),(120,139)],'21b5d5')
    layer([(5,69),(8,62),(15,56),(28,49),(52,38),(77,30),(92,28),(102,28),(120,31)],
          [(5,77),(9,88),(16,100),(30,112),(51,123),(72,130),(98,135),(120,136)],ink)
    layer([(8,69),(11,63),(18,57),(36,48),(57,39),(78,33),(92,31),(104,31),(120,34)],
          [(8,77),(12,87),(20,99),(32,110),(54,121),(73,127),(98,132),(120,133)],'c53060')
    layer([(8,69),(12,62),(21,56),(41,47),(65,37),(83,32),(95,31),(103,31),(120,34)],
          [(8,75),(14,87),(23,98),(38,109),(58,118),(83,126),(103,128),(120,129)],'ff5269')
    for mirror in (False,True):
        def stroke(coords,c,w=1):
            line([(239-x if mirror else x,y) for x,y in coords],c,w)
        stroke([(23,57),(46,46),(66,38),(85,33),(96,32),(103,32),(117,35)],'ff91a0',2)
        stroke([(40,49),(54,43),(65,39)],'ffe1cf',2)
        stroke([(69,38),(74,37)],'ffe1cf',2)
        stroke([(28,101),(44,111),(61,118),(83,124),(100,126)],'ff8591',3)
        stroke([(62,118),(71,121),(80,123)],'ffc5b4',2)
        stroke([(85,124),(90,125)],'ffc5b4',2)
    layer([(12,70),(19,63),(34,55),(51,48),(77,40),(99,38),(120,39)],
          [(12,77),(21,91),(37,103),(60,113),(85,119),(104,121),(120,121)],'691b4a')
    layer([(14,71),(22,64),(37,56),(55,49),(78,42),(99,40),(120,41)],
          [(14,77),(24,90),(39,101),(62,111),(86,117),(103,119),(120,119)],'f58a94')
    layer([(15,72),(23,66),(45,57),(75,49),(120,46)],
          [(15,76),(22,86),(44,99),(70,107),(120,112)],'541839')
    oval(32,54,207,107,'381736')
    oval(62,57,177,106,'271432')
    # Tongue with a central crease
    layer([(42,96),(55,90),(79,84),(96,83),(110,84),(120,87)],
          [(42,98),(70,108),(120,112)],'b73465')
    layer([(52,97),(62,91),(82,86),(103,86),(120,89)],
          [(52,102),(87,109),(120,110)],'ec5476')
    oval(79,87,98,90,'ff8194')
    oval(137,87,150,89,'ff8194')
    poly([(116,88),(120,95),(124,88)],'b73465')

# Inner edge, outer edge, gum line and biting edge of each half-row.
teeth=[(120,142,40,67),(142,162,41,66),(162,180,44,67),
       (180,196,48,69),(196,210,53,71),(210,223,59,75)]
# One shared path for the highlight, residents, and brush. Screen left is
# the child's left, like a mirror. Both side groups run from front to back.
zones = (
    [(1,0), (0,0), (0,1), (1,1)],
    [(n,0) for n in range(2,6)],
    [(n,1) for n in range(2,6)],
)
slot = {key:4*z+k for z,group in enumerate(zones) for k,key in enumerate(group)}
assert len(slot)==12
def tooth(n,side,lower,pose=0):
    left,right,top,bottom=teeth[n]
    c=1+(lower*12+slot[n,side])*6
    w=right-left
    h=bottom-top
    # Draw each tooth in a fixed strip. Tilt only the crown around its root.
    x0=left if side else 240-right
    cx=x0+w//2-(not side)
    cy=(top+bottom)//2
    if lower:cy=164-cy
    def shape(offset,points):
        tilt=0 if pose<2 else pose-4
        def pos(x,y):
            u=x if side else w-1-x
            u+=round(tilt*y/h)
            if pose>=2: u=1+round(u*(w-3)/(w-1))
            return x0+max(0,min(w-1,u)),164-top-y if lower else top+y
        poly([pos(x,y) for x,y in points],c+offset if isinstance(offset,int) else offset)
    if pose==1:
        shape('691b4a',[(0,3),(w-1,3),(w-1,8),(w-4,6),(4,6),(0,8)])
        shape('ff8591',[(0,3),(w-1,3),(w-1,6),(w-4,4),(4,4),(0,6)])
        return cx,cy
    shape(0,[(0,5),(3,1),(6,0),(w-6,0),(w-2,2),(w-1,6),
             (w-1,h-3),(w-4,h),(3,h),(0,h-2)])
    shape(1,[(1,5),(4,2),(w-6,1),(w-2,4),(w-2,h-4),(w-4,h-1),
             (3,h-1),(1,h-3)])
    # Tapered enamel, bright facets, an inset biting plane and a central fissure.
    d=4 if n<2 else 7
    k=h-d
    shape(2,[(1,5),(4,2),(w-5,2),(w-2,4),(w-2,k),(w-4,k+2),(3,k+2),(1,k)])
    shape(3,[(2,5),(4,2),(w-6,2),(w-3,4),(w-3,k),(w-5,k+1),(3,k+1),(2,k-1)])
    shape(4,[(2,6),(5,3),(w-6,3),(w-4,5),(w-4,k-1),(w-6,k),(4,k),(2,k-2)])
    shape(5,[(3,4),(5,3),(7,3),(5,5),(3,7)])
    shape(2,[(2,k),(4,k+1),(w-4,k+1),(w-2,k),(w-3,h-3),(w-5,h-2),(4,h-2)])
    shape(5,[(2,k-1),(5,k),(w-5,k),(w-3,k-1),(w-4,k),(4,k)])
    if n>=2:
        shape(3,[(2,k+1),(w//2,k+3),(w-3,k+1),(w-5,k+4),(4,k+4)])
        shape(1,[(3,k+2),(w//2,k+3),(w-4,k+2),(w//2,k+4)])
        shape(5,[(3,k+1),(5,k+1),(4,k+2)])
        shape(3,[(4,h-2),(w//2,h-3),(w-5,h-2)])
    if pose>=2:
        shape('8650cf',[(w//2-3,2),(w//2-1,1),(w//2+1,3),(w//2+3,2),(w//2+1,5),(w//2-1,3),(w//2-3,5)])
    return cx,cy
canvas(240,160)
box(0,0,239,159,'54e5e9')
for x in range(-150,260,26):
    poly([(x,140),(x+11,140),(x+126,25),(x+115,25)],'60e9ec')
for x,y,r in [(6,40,11),(30,34,4),(209,34,5),(231,46,9),(237,104,11),
              (215,118,5),(202,133,8),(21,126,11),(3,108,5),(45,134,3)]:
    bubble(x,y,r)
for x,y,r in [(25,48,3),(47,35,3),(9,116,3),(38,124,3),(224,128,4),(222,34,2),(184,132,3)]:
    glint(x,y,r,white)
mouth()
bare=im.copy()
coords={}
for lower in range(2):
    for side in range(2):
        for n in reversed(range(6)):
            coords[lower,n,side]=tooth(n,side,lower)
# Footer with six independent 32-pixel progress bars
box(0,140,239,159,navy)
box(0,139,239,139,white)
for i in range(6):
    x=7+38*i
    box(x-1,145,x+34,155,'0b1236',4)
    box(x,146,x+33,154,'6975a0',3)
    for k in range(32):
        trim=1 if k in (0,31) else 0
        box(x+k+1,147+trim,x+k+1,153-trim,145)
bg=im.copy()
path=[(lower,n,side) for lower in range(2) for group in zones for n,side in group]
array('positions',[v for key in path for v in coords[key]])
array('small_hole',[int(n>=4) for lower,n,side in path])
array('background',tiles(bg))
# Fixed 2-byte aligned patches, one per tooth and pose. Empty gums, rigid
# crowns and five tilts share exactly the same footprint and centre.
rects=[]
pixels=bytearray()
for lower,n,side in path:
    left,right,top,bottom=teeth[n]
    # The outer molars are 13 pixels wide. Include one background pixel
    # on the outer side so every pose can be written as aligned halfwords.
    x=(left if side else 240-right)&~1
    end=((right if side else 240-left)+1)&~1
    y=164-bottom if lower else top
    w,h=end-x,bottom-top+1
    assert not (x%2 or w%2 or len(pixels)%2)
    rects.extend([x,y,w,h,len(pixels)//2])
    for pose in range(7):
        im=bare.copy()
        d=ImageDraw.Draw(im)
        tooth(n,side,lower,pose)
        pixels.extend(im.crop((x,y,x+w,y+h)).tobytes())
array('patches',rects,2)
array('crowns',pixels)


# Alternate bottom strip while choosing. Keep the star count as live sprites.
canvas(240,16)
box(0,0,239,15,navy)
box(8,1,13,13,'68bfea',1)
box(4,5,17,9,'68bfea',1)
box(9,2,12,12,white)
box(5,6,16,8,white)
box(9,6,12,9,'65cfe4',1)
font['Ä']=font['A']
def legend(x,txt):
    assert len(txt)<=6, txt
    for a in txt:
        if a=='Ä':
            box(x+1,0,x+2,1,white)
            box(x+7,0,x+8,1,white)
        for row,v in enumerate(bytes.fromhex(font[a])):
            for i in range(5):
                if v&(16>>i):
                    box(x+i*2,3+row*11//7,x+1+i*2,2+(row+1)*11//7,white)
        x+=11
legend(22,T['choose'])
oval(94,0,108,14,'ff992b')
oval(94,0,108,12,sun)
label(99,3,'A',navy,1)
legend(114,T['brush'])
line([(216,2),(212,12)],'8ea4cd',2)
array('choices',tiles(im))

headers=[]
for index,title in enumerate([T['title'],*T['areas'],T['pause'],T['complete']]):
    assert width(title)<=152, title
    canvas(240,24)
    box(0,0,239,23,navy)
    box(0,23,239,23,sea)
    box(77,4,78,18,'465986')
    x=159-width(title)//2
    label(x,6,title,'080d32',b=1)
    first,_,last=title.partition(' ')
    if index==0: first,last=title[:5],title[5:]
    label(x,4,first,white,b=1)
    if last:label(x+width(first)+(10 if ' ' in title else 2),4,last,'79dfff',b=1)
    if index in (7,8):
        for i in (x-12,237-x+81+11):
            glint(i,11,4,sun)
    headers.extend(tiles(im))
array('headers',headers)
shades=[]
for passes in (12,8,18):
    for step in range(passes+1):
        for before,after in zip(enamel,clean):
            a,b=bytes.fromhex(before),bytes.fromhex(after)
            shades.append(rgb(bytes(round(x+(y-x)*step/passes) for x,y in zip(a,b)).hex()))
    group=shades[-6*(passes+1):]
    assert len(set(tuple(group[i:i+6]) for i in range(0,len(group),6)))==passes+1
array('shades',shades,2)
sprites=bytearray()
sprite_offsets={}
groups={}
def save(name=None):
    if name: sprite_offsets[name]=len(sprites)
    if name: groups[name]=[]
    groups[next(reversed(groups))].append(im.copy())
    sprites.extend(tiles(im))

for digit in '0123456789:':
    canvas(16,16)
    label(0,0,digit,white,b=1)
    save('NUM' if digit=='0' else None)
for t in range(5):
    canvas(16,16)
    poly([(2,1),(13,1),(13,4),(9,8),(13,11),(13,14),(2,14),(2,11),(6,8),(2,4)],'70cae7')
    poly([(3,2),(12,2),(12,4),(8,8),(12,11),(12,13),(3,13),(3,11),(7,8),(3,4)],'344b80')
    for i in range(4):
        if i>=t:box(4+i,3+i,11-i,3+i,sun)
        if i<t:box(4+i,12-i,11-i,12-i,sun)
    if t<4:line([(7,7),(7,11)],sun)
    box(1,0,14,1,'ffab35')
    box(1,14,14,15,'ffab35')
    for y in (0,14):box(2,y,13,y,sun)
    save('GLASS' if t==0 else None)

# Jagged rims and inset shadows. Narrower holes fit the molars.
for size in range(2):
    canvas(16,16)
    pattern = [
        "     ooooo      ",
        "   ooaaaaaoo  o ",
        "  oabbbbbbaooo  ",
        "  oab####bbao   ",
        " oab######bao   ",
        " oab#######bao  ",
        "  ob#######baoo ",
        " ooab#####bao  o",
        "o  oabbbbaao    ",
        "   oohhhaoo     ",
        "     oooo       ",
    ] if not size else [
        "     ooooo      ",
        "    oabbaao o   ",
        "   oab###bao    ",
        "   ob#####bo    ",
        "  oob#####bo    ",
        " o  ob###bao    ",
        "    oabbbao o   ",
        "     ohhoo      ",
        "      oo        ",
    ]
    colors={'o':'916658','a':'d38956','b':'67364a','#':'28132f','h':'ffd990'}
    for y,row in enumerate(pattern):
        for x,v in enumerate(row):
            if v!=' ': p(x,y+2+size,colors[v])
    save('HOLE' if not size else None)

# Little residents, each with a separate silhouette, eyes and expression.
hues=[('59bb39','a6ef3c','dcff6c'),('8650cf','c481ff','e9baff'),
      ('fa6531','ffac32','ffeb6b'),('048aae','20e2da','92ffef'),
      ('df4384','ff7ead','ffbfd8'),('c53060','ff5269','ffc5b4')]
def hat():
    box(2,1,13,4,ink,1)
    for x in (4,8,11):
        box(x-2,0,x+2,3,ink,1)
        box(x-1,1,x+1,3,white,1)
    box(3,2,12,2,white)
    box(4,3,11,3,'bce1f6')
    box(5,4,10,4,white)
    box(6,5,9,5,ink)

for k,(shadow,mid,hi) in enumerate(hues):
    for frame in range(6):
        canvas(16,16)
        step=frame==1
        if k==0:
            line([(5,4),(3,1),(2,1)],ink)
            line([(10,4),(12,1),(13,1)],ink)
            for x in (2,13):box(x-1,0,x+1,2,ink,1);p(x,1,hi)
        if k==1:
            for x in (2,13):
                box(x-1,1,x+1,6,ink,1)
                box(x,2,x,5,mid)
        if k==3:
            box(5,0,10,5,ink,2)
            box(6,1,9,4,mid,1)
        if k==4:
            for x in (4,11):
                oval(x-2,1,x+2,5,ink);oval(x-1,2,x+1,4,hi)
        # little waving hands
        for x,yy in ((0,8-step*2),(13,6+step*2)):
            box(x,yy,x+2,yy+3,ink,1)
        r=[4,3,4,5,5,5][k]
        box(1,3,14,13,ink,r)
        box(2,4,13,12,shadow,r-1)
        box(2,4,13,10,mid,r-1)
        box(4,4,8,4,hi)
        if frame==5:
            # Dizzy eyes, wobbly mouth, and a bead of sweat.
            for x in (3,9):
                line([(x,5),(x+3,8)],ink)
                line([(x,8),(x+3,5)],ink)
            line([(5,11),(6,10),(7,11),(8,10),(9,11),(10,10)],ink)
            poly([(13,0),(10,4),(12,6),(15,5),(15,3)],ink)
            oval(12,2,14,5,'40d9ff')
            p(13,3,white)
        elif frame==4:
            for x in (3,9):
                box(x,5,x+3,8,white,1)
                box(x+1,6,x+2,8,ink)
            line([(2,4),(7,6)],ink,2)
            line([(13,4),(8,6)],ink,2)
            line([(5,11),(6,10),(9,10),(10,11)],ink,2)
        elif frame==3:
            for x in (3,9):
                box(x,5,x+3,8,white,1)
                box(x+1,6,x+2,8,ink)
                box(x,5,x+3,5,ink)
            box(5,10,10,10,ink)
        elif frame==2:
            for x in (4,9):line([(x,6),(x+2,7),(x,8)],ink)
        elif k==1:
            box(5,4,10,9,white,2)
            box(7+step,5,8+step,8,ink)
            p(7+step,5,white)
        elif k==3:
            for x in (4,9):line([(x,8),(x+1,6),(x+2,8)],ink)
        else:
            for x in (3,9):
                box(x,5,x+3,8,white,1)
                box(x+1+step,6,x+2+step,8,ink)
        if frame==2:box(7,10,8,11,ink)
        elif frame<2:
            line([(5,9),(6,10),(9,10),(10,9)],ink)
            if k==0 or k==3:box(7,11,8,11,white)
        p(3,9,'ff6c80');p(12,9,'ff6c80')
        if k==2:
            box(2,0,13,4,ink,2)
            box(3,1,12,3,sun,1)
            box(7,0,8,2,'ff9c24')
            box(1,3,14,4,'ff9c24')
            box(3,3,11,3,'ffeb6b')
        if k==5:
            hat()
            if frame<2:
                box(4,8,11,12,ink,2)
                box(6,8,7,9,white)
                box(7,11,10,11,'ff8591')
                if step:box(8,11,10,13,'ff8591',1)
        save('BUGS' if k==frame==0 else None)
# The main residents use 4-bit colour. Six original palettes and four
# independent working palettes fit below the 8-bit art in object RAM.
def pale(hexcode,step):
    if hexcode in ('000000',ink,white): return rgb(hexcode)
    channels=bytes.fromhex(hexcode)
    grey=round(sum(channels)/3*0.25+255*0.75)
    return rgb(bytes(round(v+(grey-v)*step*11/(17*12)) for v in channels).hex())
fades=[]
original=bytes(sprites[sprite_offsets['BUGS']:])
del sprites[sprite_offsets['BUGS']:]
for role in range(len(hues)):
    base_offset=role*6*256
    cols=[0]+sorted(set(original[base_offset:base_offset+6*256])-{0})
    assert len(cols)<=16
    for level in range(18):
        fades.extend([pale(pal[i],level) for i in cols]+[0]*(16-len(cols)))
    for pose in range(6):
        start=base_offset+pose*256
        indices=[cols.index(c) for c in original[start:start+256]]
        packed=bytes(indices[i]+16*indices[i+1] for i in range(0,256,2))
        sprites.extend(packed)
array('fades',fades,2)

for i in range(3):
    canvas(16,16)
    radius=3+2*i
    for dy in range(-radius,radius+1):
        a=max(1,radius-2*abs(dy))
        if abs(dy)==radius:a=0
        box(7-a,7+dy,7+a,7+dy,'13aada')
    glint(7,7,radius-1,white)
    glint(7,7,i+1,'ffce32')
    save('SHINE' if i==0 else None)
for i in (2,3,4,6):
    canvas(16,16)
    oval(7-i,7-i,7+i,7+i,'128cc9')
    oval(8-i,8-i,6+i,6+i,white)
    if i>=3:
        oval(9-i,9-i,5+i,5+i,'91f6ff')
        box(9-i,10-i,10-i,11-i,white)
        p(6+i,7,'39d0ed')
        if i>=4:box(7-i+2,7-i+2,7-i+4,7-i+3,white,1)
    save('FOAM' if i==2 else None)
# A brush facing up, reflected in hardware for the other three directions
canvas(96,32)
box(2,11,74,21,ink,5)
box(3,12,73,20,sea,4)
box(4,12,72,18,aqua,3)
box(6,12,69,14,white,1)
box(36,9,90,23,ink,6)
box(37,10,89,22,'ee7032',5)
box(38,10,88,20,sun,4)
box(41,11,83,12,'fffbb4',1)
for x in range(45,68,5):
    line([(x,14),(x-2,18)],'fa9628',2)
box(4,3,22,14,ink,2)
for i in range(6):
    x=5+i*3
    box(x,4+(i%2),x+2,13,'68bfea')
    box(x,4+(i%2),x+1,11,white if i%3 else aqua)
box(3,14,24,16,white,1)
box(4,17,25,18,aqua,1)
oval(78,13,84,19,'ee7032')
oval(79,14,83,18,ink)
oval(80,15,82,17,0)
whole=im
im=whole.crop((0,0,64,32));save('BRUSH')
im=whole.crop((64,0,96,32));save('HANDLE')
# The handle tilts out of the way as the bristles roll onto the face of
# the tooth. ROM stores the five angles. Only one occupies OBJ RAM.
normal=[whole]
brushes=bytearray(sprites[sprite_offsets['BRUSH']:])
def shaft(x):
    return 16+round(angle*(min(77,max(15,x))-44)/slope)
def bar(x0,x1,y0,y1,c,r=0):
    for x in range(x0,x1+1):
        bevel=max(0,r-min(x-x0,x1-x))
        bevel=(bevel*bevel+r)//(r+1)
        box(x,shaft(x)+y0+bevel,x,shaft(x)+y1-bevel,c)
slope=16
for angle in range(1,5):
    canvas(96,32)
    bar(5,74,-5,5,ink,4)
    bar(6,73,-4,4,sea,3)
    bar(6,72,-4,2,aqua,3)
    bar(8,68,-4,-3,white)
    bar(36,90,-7,7,ink,6)
    bar(37,89,-6,6,'ee7032',5)
    bar(38,88,-6,4,sun,4)
    bar(41,83,-5,-4,'fffbb4')
    for x in range(45,68,5):
        line([(x,shaft(x)-2),(x-2,shaft(x-2)+2)],'fa9628',2)
    cy=shaft(81)
    oval(78,cy-3,84,cy+3,'ee7032')
    oval(79,cy-2,83,cy+2,ink)
    oval(80,cy-1,82,cy+1,0)
    # Foam and tips peek out around the turquoise back of the brush.
    low=15+angle//2
    box(2,2,24,low,ink,5)
    box(3,3,23,low-1,'68bfea',4)
    for x in range(4,22,3):
        box(x,4+(x==4),x+1,low-3,white)
    top=13-angle*2
    box(2,top-1,24,low+2,ink,4)
    box(3,top,23,low+1,sea,3)
    box(4,top,22,low-1,aqua,2)
    box(6,top,19,top+1,white,1)
    if angle>1:
        for x in (9,13,17):
            box(x-1,top+3,x+1,low-2,sea,1)
            p(x,top+3,'68bfea')
    if angle>=3:
        for x,y in [(2,8),(5,4),(20,4),(23,11)]:
            oval(x-2,y-2,x+2,y+2,sea)
            oval(x-1,y-1,x+1,y+1,white)
    normal.append(im)
    brushes.extend(tiles(im.crop((0,0,64,32))))
    brushes.extend(tiles(im.crop((64,0,96,32))))
# All heads share the contact point at x=13. Keep the 64+32 split so
# changing the model or the motor phase needs no extra object memory.
def alternate_brush(angle,electric,pulse=0):
    global im,d
    canvas(96,32)
    if electric:
        # White motor housing, blue rubber grip, recessed power switch.
        bar(13,50,-3,3,ink,2)
        bar(14,49,-2,2,'68bfea',1)
        bar(15,48,-2,0,white)
        bar(33,93,-10,10,ink,9)
        bar(34,92,-9,9,sea,8)
        bar(35,91,-9,7,'68bfea',7)
        bar(35,90,-9,5,white,7)
        bar(60,90,-6,6,sea,5)
        bar(61,89,-6,4,'448bf7',5)
        bar(64,85,-5,-4,'79dfff')
        for x in range(68,86,4):
            line([(x,shaft(x)-1),(x-2,shaft(x)+3)],navy)
        x,y=48,shaft(48)
        oval(x-6,y-6,x+6,y+6,ink)
        oval(x-5,y-5,x+5,y+5,sea)
        oval(x-3,y-3,x+3,y+3,aqua)
        oval(x-2,y-2,x+2,y+2,sea)
        box(x-1,y-4,x+1,y-1,sea)
        box(x,y-4,x,y,white)
        # Circular brush with oscillating bristle clusters.
        cy=13-angle//2
        for radius,c in [(11,ink),(10,sea),(9,white),(7,'68bfea'),(5,aqua),(3,white)]:
            oval(13-radius,cy-radius,13+radius,cy+radius,c)
        for dx,dy in ([(0,-7),(7,0),(0,7),(-7,0)] if pulse else [(5,5),(-5,5),(5,-5),(-5,-5)]):
            oval(12+dx,cy-1+dy,14+dx,cy+1+dy,sea)
        if pulse:glint(27,cy-6,3,white)
    else:
        im=normal[angle].copy()
        d=ImageDraw.Draw(im)
        bar(35,90,-7,7,ink,6)
        bar(36,89,-6,6,'c53060',5)
        bar(37,88,-6,4,'a580ff',4)
        bar(40,84,-5,-4,white)
        bar(46,77,-6,6,ink,3)
        # Long lightning silhouette aligned with the sloping handle.
        poly([(x,shaft(x)+y) for x,y in [(51,1),(60,-5),(67,-5),(61,-1),
             (73,-1),(57,5),(61,1)]],sun)
        for x in (41,82):
            oval(x-2,shaft(x)-2,x+2,shaft(x)+2,ink)
            p(x,shaft(x),white)
    brushes.extend(tiles(im.crop((0,0,64,32))))
    brushes.extend(tiles(im.crop((64,0,96,32))))
    return im

models=[normal[0]]
for electric,pulse in [(True,0),(False,0),(True,1)]:
    slope=27 if electric else 16
    for angle in range(5):
        picture=alternate_brush(angle,electric,pulse)
        if not angle and not pulse: models.append(picture)
array('brushes',brushes)
canvas(16,16)
for x in [3,10]:
    line([(x,7),(x+1,5),(x+2,5),(x+3,7)],navy)
    box(x-1,9,x+2,10,'ff91a0',1)
line([(5,10),(7,12),(9,12),(11,10)],navy)
save('SMILE')
buttons=bytearray()
for title in T['buttons']:
    canvas(128,32)
    w=width(title)+29
    assert w<=124, title
    x=(128-w)//2
    box(x-2,3,x+w+2,30,ink,11)
    box(x,5,x+w,28,'2559be',9)
    box(x,4,x+w,25,'79dfff',9)
    box(x+5,5,x+w-5,6,white,1)
    poly([(x+9,9),(x+9,20),(x+17,15),(x+17,14)],navy)
    label(x+22,8,title,navy,b=1)
    whole=im
    buttons.extend(tiles(whole.crop((0,0,64,32))))
    buttons.extend(tiles(whole.crop((64,0,128,32))))
array('buttons',buttons)
sprite_offsets['BUTTON']=len(sprites)
sprites.extend(buttons[:4096])
canvas(16,16)
poly([(7,0),(10,5),(15,6),(12,10),(12,15),(7,13),(2,15),(3,10),(0,6),(5,5)],ink)
poly([(7,2),(9,6),(13,7),(10,10),(11,13),(7,11),(4,13),(5,10),(2,7),(6,6)],sun)
box(6,6,7,7,white)
save('STAR')
for i,c in enumerate([sun,'ff6c80',aqua,'bc84ff']):
    canvas(8,8)
    line([(1,2),(5,5)],c,3)
    save('CONFETTI' if not i else None)
canvas(16,16)
poly([(7,0),(15,8),(15,10),(11,10),(11,15),(4,15),(4,10),(0,10),(0,8)],ink)
poly([(7,2),(13,8),(10,8),(10,13),(5,13),(5,8),(2,8)],'2559be')
poly([(7,2),(12,7),(9,7),(9,12),(6,12),(6,7),(3,7)],'79dfff')
line([(5,6),(7,4),(9,6)],white)
save('POINTER')
# Rosa turns in profile, looks back, then shifts her weight between her feet.
# One continuous silhouette. Keep the ears, face and planted feet visible.
def rosa(step):
    body=[
    [
    '    ###  ###',
    '   #hhh##hph#',
    '   #hpmmppmp#',
    '   ##phhhppm#',
    '  #pppppppppm#',
    ' #pw##pppppppm#',
    ' #pw##pppppppm#',
    ' #ppppppppppmm#',
    '  #p##pppppmm#',
    '  #rrpp##ppmm#',
    '  ##mp#hp#pmm#',
    '    #mm##mmm#',
    '    ##mmmmm##',
    '   #pm#####pm#',
    '    ##     ##',
    ''],
    [
    '   ###  ###',
    '  #hhp##php#',
    '  #hppppppp#',
    '  ##phhpppm#',
    ' #ppppppppm##',
    '#pw##pppppppm#',
    '#pw##ppphhhppm#',
    '#pppppphpppppm#',
    ' #p##mppppppppm#',
    ' #rrp#pppppppm#',
    '  ##m#hpmmpppm#',
    '   #m#pmppmppm#',
    '   #mmmmmmpmm#',
    '    ##mmm####',
    '   #pm### #pm#',
    '    ##     ##'],
    [
    '    ###  ###',
    '   #hhp##php#',
    '   #hppppppp#',
    '   ##phhpppm#',
    '  #ppppppppm#',
    ' #pw##ppppppm#',
    ' #pw##pphhpppm#',
    ' #ppppphpppppm#',
    '  #p##pppppppm#',
    '  #rr#pppppppm#',
    '  #mm#hpmppppm#',
    '  #mm#pmppmppm#',
    '   #mmmmmpmmm#',
    '    ##mm####',
    '   #pm### #pm#',
    '    ##     ##'],
    [
    '  ###  ###',
    ' #hhp##php#',
    ' #hppppppp#',
    ' ##phhpppm##',
    ' #pppppppppm##',
    '#pp#pppphhpppm#',
    '#ppp#pphppppppm#',
    '#p##ppppppppppm#',
    ' #pp#pppppppppm#',
    ' #rr#pppppppppm#',
    '  ##m#hpmpmppm#',
    '   #m#pmppmpmm#',
    '    #mmmmmpmm#',
    '    ###mm####',
    '   #pm### #pm#',
    '    ##     ##']]
    colors={'#':ink,'p':'ff7ead','h':'ffbfd8','m':'df4384','w':white,'r':'ff346e'}
    for y,row in enumerate(body[step]):
        assert len(row)<=16
        for x,c in enumerate(row):
            if c!=' ':p(x,y,colors[c])

    if step:
        # A bent back and a raised hip, with a single short shaded crease.
        dx=[0,0,-1,1][step]
        dy=[0,0,1,-1][step]
        line([(5,9),(7,7+dy),(10+dx,6+dy),(12+dx,6+dy)],'df4384')
        line([(8+dx,8+dy),(10+dx,7+dy),(12+dx,7+dy)],'ffbfd8')
        line([(11+dx,12),(12+dx,11),(12+dx,10)],'b42d72')
        line([(10+dx,13),(11+dx,12)],ink)
        box(4,9,7,12,ink,1)
        box(5,10,6,11,'ff7ead')
        p(5,10,'ffbfd8')
        p(3,10,'ff346e')
# Special poses follow the same colour order as the residents.
for k,(shadow,mid,hi) in enumerate(hues):
    for step in (0,1):
        canvas(16,16)
        if k==4:
            rosa(step)
        elif k==5:
            box(1,3,14,14,ink,5)
            box(2,4,13,13,mid,4)
            for x in (3,9):
                box(x,5,x+3,8,white,1)
                box(x+1+step,6,x+2+step,8,ink)
            box(4,9,11,12,ink,1)
            box(6,9,7,10,white)
            box(8+step,11,10+step,14,'ff8591',1)
            hat()
        else:
            y=step*2 if k==3 else 0
            box(1,y+2,14,13,ink,5)
            box(2,y+3,13,12,shadow,4)
            box(2,y+3,13,11,mid,4)
            box(4,y+3,8,y+3,hi)
            for x in (2,11):box(x,12,x+2,14,ink,1)
            if k==1:
                box(4,4,11,10,white,3)
                box(6+step,4,8+step,9,ink)
                p(7+step,5,white)
                box(7,11,8,12,ink)
            else:
                for x in (3,9):
                    box(x,y+4,x+3,y+8,white,1)
                    box(x+step+1,y+5,x+step+1,y+7,ink)
                if k==3: line([(4,4+y),(7,5+y),(11,4+y)],ink)
                else: box(6,9,9,11,ink,1)
            if k==0:
                line([(3,3),(1,1),(2,0)],ink)
                oval(11,step,15,step+5,ink)
                oval(12,1+step,14,4+step,'39cdfb')
            if k==2:
                box(2,0,13,4,ink,2)
                box(3,1,12,3,sun,1)
                box(1,3,14,4,'ff9c24')
        save('REACT' if k==step==0 else None)
canvas(16,16)
poly([(1,4),(5,7),(8,1),(11,7),(15,4),(13,13),(3,13)],ink)
poly([(2,6),(5,9),(8,3),(11,9),(14,6),(12,12),(4,12)],sun)
box(4,11,12,12,'ff952f')
box(7,8,9,10,'ff346e',1)
p(8,8,white)
save('CROWN')
canvas(16,16)
box(2,1,13,4,ink,1)
box(5,2,10,9,ink,1)
box(6,3,9,8,sun)
line([(6,5),(9,4)],ink)
line([(6,8),(9,7)],ink)
box(7,9,8,14,'54628b')
line([(7,9),(7,12)],white)
save('DRILL')
canvas(8,8)
for x in [0,6]:box(x,0,x+1,7,'e48242')
box(1,2,6,3,'ffdc8c')
save('LADDER')
canvas(8,8)
box(3,0,5,7,'aa5b31')
for y in [0,4]:line([(3,y+2),(5,y)],'ffde90',2)
save('ROPE')
for title in ['Z','!']:
    canvas(8,8)
    label(1,1,title,ink,1,1)
    label(1,0,title,white if title=='Z' else sun,1)
    save('SLEEP' if title=='Z' else 'ALERT')
for step in [2,3]:
    canvas(16,16)
    rosa(step)
    save('SWAY' if step==2 else None)
canvas(8,8)
for y,dy in [(3,-2),(5,1)]:
    line([(1,y),(5,y+dy)],ink,2)
    line([(1,y),(5,y+dy)],sun)
save('TICKS')

# Use the character's own ears, colours and outline in all of the action cels.
def base(k):
    canvas(16,16)
    start=48*k*32
    for tile in range(4):
        pixels=original[start+64*tile:start+64*(tile+1)]
        im.paste(Image.frombytes('P',(8,8),bytes(pixels)),(8*(tile%2),8*(tile//2)))
for k,(shadow,mid,hi) in enumerate(hues):
    base(k)
    box(3,5,12,10,mid)
    for x,dx in [(3,1),(12,-1)]:
        line([(x,5),(x+3*dx,7),(x,8)],ink)
        p(x+dx,7,ink)
        p(x,9,'ff6c80')
    box(4,9,11,13,ink,2)
    box(6,11,10,15,ink,1)
    box(7,11,9,14,'ff346e',1)
    box(7,11,8,12,'ff91a0')
    poly([(12,1),(10,4),(12,6),(15,5),(15,3)],ink)
    oval(12,2,14,5,'40d9ff')
    p(13,3,white)
    save('YUCK' if k==0 else None)
for k,(shadow,mid,hi) in enumerate(hues):
    for step in (0,1):
        base(k)
        for side in (0,1):
            x=side*12
            y=4 if side==step else 8
            box(x,y,x+3,y+3,ink,1)
            box(x+1,y+1,x+2,y+2,hi)
            x=3+side*6
            y=12+(step==side)
            box(x,y,x+3,y+2,ink,1)
            box(x+1,y+1,x+2,y+1,mid)
        save('GRIP' if not k and not step else None)
# Three-quarter profile for glancing at the tooth and turning away.
for k,(shadow,mid,hi) in enumerate(hues):
    base(k)
    box(3,5,12,10,mid)
    box(5,10,10,11,shadow)
    box(8,5,12,9,white,1)
    box(11,5,12,8,ink)
    line([(9,11),(10,10),(12,10)],ink)
    box(1,8,5,12,ink,2)
    box(2,9,4,11,shadow,1)
    box(2,9,3,9,hi)
    p(7,9,'ff6c80')
    save('PROFILE' if k==0 else None)
canvas(32,16)
box(0,0,31,15,ink,5)
box(1,1,30,14,'ffdc8c',4)
box(1,1,30,12,'fffbb4',4)
font['Ä']='0a000e111f1111'
label((32-width(T['disgust'],1))//2,3,T['disgust'],ink,1)
save('BAH')
# The two option rows fit in separate, independently replaceable tile strips.
font['?']='0e110102040004'
def caption(cx,y,txt,c):
    x=cx-(len(txt)*9-2)//2
    assert x>=0 and x+len(txt)*9-2<=im.width, txt
    for a in txt:
        for j,v in enumerate(bytes.fromhex(font[a])):
            for i in range(5):
                if v&(16>>i):
                    box(x+i*8//5,y+j*10//7,x+(i+1)*8//5-1,y+(j+1)*10//7-1,c)
        x+=9
def stripe(h):
    canvas(240,h)
    box(0,0,239,h-1,'283563')
    for x in range(-h,240,20):
        poly([(x,h),(x+8,h),(x+h+8,0),(x+h,0)],'303f72')
def card(x,y,w,h,chosen,focus):
    box(x,y+2,x+w,y+h+2,'101941',6)
    box(x,y,x+w,y+h,'448bf7' if chosen and focus else aqua if chosen else '6075a2',6)
    box(x+2,y+2,x+w-2,y+h-2,'79dfff' if chosen and focus else 'b2ffff' if chosen else navy,4)
    if chosen:
        box(x+6,y+1,x+w-6,y+1,white)
    return navy if chosen else white
def sweet(x,y,c):
    for sign in (-1,1):
        poly([(x+3*sign,y),(x+10*sign,y-4),(x+10*sign,y+4)],ink)
        poly([(x+3*sign,y),(x+9*sign,y-2),(x+9*sign,y+2)],c)
    oval(x-6,y-6,x+6,y+6,ink)
    oval(x-5,y-5,x+5,y+5,c)
    line([(x-4,y),(x,y-4)],white,2)
    line([(x,y+4),(x+4,y)],white)
days=[]
for focus in (0,1):
    for night in (0,1):
        stripe(40)
        for k,title in enumerate(T['day']):
            x=8+115*k
            c=card(x,5,108,30,k==night,focus)
            caption(x+67,15,title,c)
            cx=x+17
            if k:
                oval(cx-10,10,cx+10,30,ink)
                oval(cx-9,11,cx+8,29,sun)
                oval(cx-3,10,cx+10,24,ink)
                glint(cx+5,16,3,white)
            else:
                for dx,dy in [(0,1),(1,0),(1,1),(1,-1)]:
                    a=8 if dx*dy else 11
                    line([(cx-dx*a,20-dy*a),(cx+dx*a,20+dy*a)],'ff922d',2)
                oval(cx-8,12,cx+8,28,ink)
                oval(cx-7,13,cx+7,27,sun)
                for ex in (-3,3):box(cx+ex,18,cx+ex+1,20,ink)
                line([(cx-2,22),(cx,24),(cx+2,22)],ink)
        days.extend(tiles(im))
array('day_options',days)
sweets=[]
for focus in (0,1):
    for level in range(3):
        stripe(56)
        caption(120,2,T['snack_question'],white)
        for k,title in enumerate(T['snacks']):
            x=8+76*k
            c=card(x,15,71,37,k==level,focus)
            cx=x+36
            caption(cx,39,title,c)
            if k==0:
                sweet(cx,27,'8b9fc2')
                line([(cx-8,35),(cx+8,19)],'f34865',3)
            if k==1:sweet(cx,27,'ff5b83')
            if k==2:
                for i,color in enumerate(('a580ff','ff5b83','45dbbb')):
                    sweet(cx+18*(i-1),26 if i==1 else 29,color)
        sweets.extend(tiles(im))
array('snack_options',sweets)
stripe(24)
array('parade',tiles(im))
help_rows=[]
for txt in T['continue'][:1]:
    canvas(240,16)
    box(0,0,239,15,navy)
    box(19,1,24,13,white,1)
    box(15,5,28,9,white,1)
    box(20,6,23,9,sea)
    legend(34,T['choose'])
    oval(134,0,148,14,sun)
    label(139,3,'A',navy,1)
    legend(154,txt)
    help_rows.extend(tiles(im))
array('setup_help',help_rows)

# Bits of broccoli, biscuit and a red apple peel.
for k in range(3):
    canvas(8,8)
    if k==0:
        poly([(1,0),(7,2),(4,7),(1,5),(0,2)],'276350')
        poly([(1,1),(6,2),(3,6)],'59bb39')
        line([(2,1),(3,3)],'dcff6c')
    elif k==1:
        box(0,1,6,6,'a85132',2)
        box(1,1,5,4,'ffac32',1)
        p(2,2,white);p(4,3,'a85132');p(6,7,'fa6531')
    else:
        poly([(2,0),(6,2),(4,7),(0,4)],'b42d72')
        poly([(2,1),(5,2),(4,5),(1,4)],'ff346e')
        p(2,2,white)
    save('CRUMB' if not k else None)
canvas(8,8)
box(0,0,2,2,ink)
box(1,0,1,1,sun)
save('LINK')
canvas(8,8)
box(0,0,7,3,ink)
box(1,1,7,2,'ffac32')
save('SEAT')
canvas(8,8)
line([(0,6),(0,0),(6,0)],navy,3)
line([(0,6),(0,0),(6,0)],aqua,1)
save('BRACKET')
font['Ü']='0a00111111110e'
font['Ö']='0a000e1111110e'
font['Ä']='0a000e111f1111'
def badge(x,y,w,txt,c='79dfff'):
    box(x,y,x+w,y+12,c,4)
    label(x+(w-width(txt,1))//2,y+3,txt,navy,1)
def language_hint():
    badge(161,2,14,'L')
    badge(178,2,14,'R')
    label(196,5,T['other_language'],white,1)
def strip_help(txt):
    canvas(240,16)
    box(0,0,239,15,navy)
    badge(6,2,46,'SELECT')
    label(59,5,txt,white,1)
    language_hint()
strip_help(T['settings'])
array('start_hint',tiles(im))
canvas(240,24)
box(0,0,239,23,navy)
box(0,23,239,23,sea)
badge(86,5,45,'SELECT')
caption(185,7,T['options'],white)
array('setup_title',tiles(im))
def menu_footer(left,right):
    box(0,116,239,135,navy)
    badge(13,119,16,'B')
    caption(68,121,left,white)
    badge(144,119,16,'A',sun)
    caption(193,121,right,white)

brush_menu=[]
for active in range(3):
    stripe(136)
    caption(120,1,T['brush_title'],white)
    for k,title in enumerate(T['brush_names']):
        y=14+33*k
        c=card(8,y,223,29,active==k,True)
        pic=models[k]
        im.paste(pic,(19,y),Image.frombytes('L',pic.size,pic.tobytes()).point(lambda i:255 if i else 0))
        caption(167,y+5,title,c)
        text=T['speeds'][k]
        label(167-width(text,1)//2,y+18,text,c if active==k else aqua,1)
        if active==k:poly([(12,y+9),(18,y+15),(12,y+21)],navy)
    menu_footer(T['back'],T['continue'][1])
    brush_menu.extend(tiles(im))
array('brush_menu',brush_menu)

# Rows 0..2 are the main menu, 3..5 have no earned stars yet.
# Row 6 confirms a reset, 7..12 confirm a particular finished area.
pause_menu=[]
for page in range(13):
    stripe(136)
    if page<6:
        for k,title in enumerate(T['pause_items']):
            y=6+36*k
            disabled=page>=3 and k==1
            c=card(14,y,211,30,page%3==k,True)
            if disabled: title,c=T['no_stars'],'8ea4cd'
            caption(120,y+10,title,c)
            if page%3==k:poly([(25,y+9),(32,y+15),(25,y+21)],navy)
        menu_footer(T['back'],T['choose'])
    else:
        reset=page==6
        caption(120,13,T['quit_question' if reset else 'open_area'],white)
        c=card(15,37,209,37,True,True)
        caption(120,50,T['pause_items'][2] if reset else T['areas'][page-7],c)
        if not reset:
            for direction in [-1,1]:
                x=120+direction*91
                poly([(x+4*direction,55),(x-3*direction,49),(x-3*direction,61)],navy)
        note=T['quit_info' if reset else 'open_info']
        label(120-width(note,1)//2,91,note,sun,1)
        menu_footer(T['back'],T['yes'])
    pause_menu.extend(tiles(im))
array('pause_menu',pause_menu)
canvas(240,16)
box(0,0,239,15,navy)
badge(9,1,16,'B')
caption(64,3,T['again'],white)
badge(126,1,44,'START',sun)
caption(202,3,T['buttons'][2],white)
array('done_hint',tiles(im))
options=[]
for active in range(5):
    stripe(160)
    box(0,0,239,19,navy)
    caption(76,4,T['settings'],white)
    language_hint()
    label(22,21,T['area_time'],aqua,1)
    for k,txt in enumerate([*T['snacks'],T['loose_mode']]):
        y=30+20*k
        c=card(10,y,219,17,active==k,True)
        caption(26+(len(txt)*9-2)//2,y+4,txt,c)
        if k==3:
            badge(177,y+3,28,'A',white if active==k else aqua)
        else:
            box(153,y+1,208,y+16,'283563',4)
            if k:
                box(157,y+8,163,y+9,aqua)
                box(160,y+5,161,y+12,aqua)
            label(195,y+5,T['seconds'],aqua,1)
            if active==k:
                for direction in [-1,1]:
                    x=181+direction*36
                    poly([(x+3*direction,y+8),(x-2*direction,y+3),(x-2*direction,y+13)],navy)
    box(0,140,239,159,navy)
    badge(10,144,14,'B')
    caption(66,146,T['back'],white)
    badge(121,144,44,'START')
    caption(199,146,T['done'],white)
    options.extend(tiles(im))
array('settings',options)
modes=[]
for focused in (False,True):
    for title in T['modes']:
        stripe(24)
        c=card(10,1,219,19,focused,True)
        caption(44,6,T['zones'],c)
        box(91,3,207,18,navy,4)
        label(149-width(title,1)//2,7,title,white,1)
        if focused:
            for x,dx in [(81,-1),(217,1)]:
                poly([(x+dx*3,10),(x-dx*2,5),(x-dx*2,15)],navy)
        modes.extend(tiles(im))
array('mode_rows',modes)
canvas(240,16)
box(0,0,239,15,navy)
legend(5,T['countdown'])
badge(103,1,15,'A',sun)
caption(151,3,T['now'],white)
line([(216,2),(212,12)],'8ea4cd',2)
array('auto_hint',tiles(im))
# Keep a large zone name and a second line showing which surface to brush.
surface_labels=[]
for surface in T['surfaces']:
    for title in T['areas']:
        canvas(240,24)
        box(0,0,239,23,navy)
        box(0,23,239,23,sea)
        box(77,4,78,18,'465986')
        caption(159,2,title,white)
        w=width(surface,1)
        label(159-w//2,14,surface,aqua,1)
        for side in (-1,1):
            line([(159+side*(w//2+6),17),(159+side*(w//2+18),17)],sea)
        surface_labels.extend(tiles(im))
array('surface_labels',surface_labels)
edit_titles=[]
for txt in T['states']:
    canvas(240,24)
    box(0,0,239,23,navy)
    box(0,23,239,23,sea)
    caption(53,7,T['chart'],white)
    label(118,5,txt,'79dfff',b=1)
    edit_titles.extend(tiles(im))
array('edit_titles',edit_titles)
canvas(240,16)
box(0,0,239,15,navy)
badge(7,1,14,'A')
caption(61,3,T['change'],white)
badge(121,1,14,'B')
caption(180,3,T['back'],white)
array('edit_hint',tiles(im))

# Mampf, facing right. Open mouth, big bite, full cheeks.
for step in range(3):
    canvas(16,16)
    box(1,3,14,14,ink,5)
    box(2,4,13,13,'c53060',4)
    box(2,4,13,11,'ff5269',4)
    box(4,5,7,5,'ffc5b4')
    if step==2:
        for xx in (4,10):line([(xx,8),(xx+1,7),(xx+2,8)],ink)
        for xx in (0,10):
            oval(xx,8,xx+5,13,ink)
            oval(xx+1,9,xx+4,12,'ff8591')
            p(xx+2,9,'ffc5b4')
        box(7,10,9,10,ink)
    else:
        box(6,5,9,8,white,1)
        box(8,6,9,8,ink)
        box(9,8,15,12,ink,1)
        if step==0:
            box(8,9,15,11,ink)
            box(11,8,12,9,white)
            box(9,11,12,11,'ff8591')
            box(13,9,15,11,0)
        else:
            box(10,9,15,11,'ff8591')
            box(10,9,15,9,ink)
            box(11,10,12,10,white)
    hat()
    save('BITE' if not step else None)
# Double trestle with striped board and alternating amber lamps.
for step in range(2):
    canvas(16,16)
    for k,x in enumerate((3,12)):
        box(x-1,3,x+1,14,ink)
        box(x,4,x,13,'68bfea')
        box(x-3,13,x+3,15,ink,1)
        box(x-2,14,x+2,14,'ffac32')
        box(x-2,0,x+2,5,ink,1)
        box(x-1,1,x+1,4,sun if step==k else 'ee7032',1)
        if step==k: box(x,1,x,2,white)
    box(0,5,15,11,ink,1)
    for yy in range(6,11):
        for xx in range(1,15):
            p(xx,yy,('ff346e' if yy<10 else 'c53060') if (xx+yy)%7<4 else (white if yy<10 else 'bce1f6'))
    save('FENCE' if not step else None)

# A narrow curved guide follows the biting edge. The GBA mirrors its
# short segments to fit either jaw and both sides of the arch.
for slope in range(4):
    canvas(8,8)
    for x in range(8):
        y=(x*slope+4)//8
        for dy,c in enumerate([navy,'448bf7','b2ffff','448bf7',navy]):
            p(x,y+dy,c)
    save('GUIDE' if not slope else None)
canvas(8,8)
box(0,0,7,7,navy,3)
box(1,1,6,6,'448bf7',2)
box(2,2,5,5,'79dfff',1)
box(2,2,4,3,white,1)
save('DOT')

obj=[rgb(c) for c in pal]
for role in range(len(hues)):
    obj[role*16:role*16+16]=fades[role*288:role*288+16]
array('objects',obj,2)
# Twilight palette for the sky, independent of the enamel and the characters.
twilight={'54e5e9':'56458c','60e9ec':'655599','96f9ff':'9a9ee6','48d9ec':'8274ca',
          '62eaf1':'9587de','21b5d5':'392e75'}
array('evening',[rgb(twilight.get(c,c)) for c in pal],2)
assert len(pal)<=256 and len(sprites)<=32768
array('sprites',sprites)
array('palette',[rgb(c) for c in pal],2)
print(f'{len(pal)} colors, {len(sprites)}/32768 sprite bytes')
