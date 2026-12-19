"""Kuban street architecture, in metres. Run using Python 3 and Pillow."""
import random,struct
from PIL import Image,ImageFont,ImageDraw
from math import hypot
font=ImageFont.truetype("DejaVuSans-Bold.ttf",16)
def shade(c,f):
    return sum(min(255,int((c>>s&255)*f))<<s for s in (0,8,16))
def face(a,b,c,d,col,light=1):
    p=[a,b,c,d]
    u,v,w=[abs(c[i]-a[i]) for i in range(3)]
    def vertex(pt):
        x,y,z=pt
        # Choose texture axes from the actual plane, before rotation.
        dx,dy,dz=[abs(c[i]-a[i]) for i in range(3)]
        tu,tv=(x,y) if dz<.001 or (dx>.001 and dy>.001) else ((x if dx>dy else y),z)
        if side==1:x,y=-y,x
        elif side==2:x,y=-x,-y
        elif side==3:x,y=y,-x
        rgb=shade(col,light*(.66+.34*min(1,max(0,z)*2)) if w else light)
        return struct.pack('<5f4B',x,y,z,tu/2.1,tv/2.1,rgb>>16,rgb>>8&255,rgb&255,255)
    A,B,C,D=map(vertex,p)
    buf.extend(A+B+C+A+C+D)
def box(x,y,z,X,Y,Z,col):
    a,b,c,d=(x,y,z),(X,y,z),(X,Y,z),(x,Y,z)
    A,B,C,D=(x,y,Z),(X,y,Z),(X,Y,Z),(x,Y,Z)
    face(a,b,B,A,col,[1,.83,.68,.86][side])
    face(b,c,C,B,col,[.83,.68,.86,1][side])
    face(c,d,D,C,col,[.68,.86,1,.83][side])
    face(d,a,A,D,col,[.86,1,.83,.68][side])
    face(A,B,C,D,col,1.14)
    face(d,c,b,a,col,.48)
def label(t,x,y,z,width,color):
    l,b,r,h=font.getbbox(t)
    im=Image.new('1',(r-l,h-b))
    ImageDraw.Draw(im).text((-l,-b),t,fill=1,font=font)
    s=width/im.width
    for j in range(im.height):
        start=None
        for i in range(im.width+1):
            if i<im.width and im.getpixel((i,j)):
                if start is None:start=i
            elif start is not None:
                a=x-width/2+s*start
                b=x-width/2+s*i
                k=z+s*(im.height/2-j)
                face((a,y,k-s),(b,y,k-s),(b,y,k),(a,y,k),color)
                start=None
iron=0x393735
white=0xf5ecd1
dark=0x201e1c
wood=0x8e5732
names=['САДОВАЯ  7','АМБУЛАТОРИЯ','ПРОДУКТЫ','АВТОСЕРВИС',
       'ЮЖНАЯ  18','АПТЕКА','ПЕКАРНЯ','ЭЛЕВАТОР',
       'ТИХАЯ  4','МЕДПУНКТ','ПОЧТА','ЛОДОЧНАЯ',
       'ПОЛЕВАЯ  25','ФЕЛЬДШЕР','КООПЕРАТИВ','ДЕПО',
       'САДОВАЯ  12','ПОЛИКЛИНИКА','РЫНОК','ЦЕХ  3']
for variant in range(20):
    kind=variant%4
    style=variant//4
    rng=random.Random(variant)
    buf=bytearray()
    H=[3.35,3.8,3.65,4.55][kind]
    wall=[0xe8c698,0xe6e1d3,0xba7450,0x93928d][kind]
    trim=[0x408783,0x429096,0xa52217,0x47535b][kind]
    roof=[0x94432b,0x486367,0x4d4640,0x673d2e][kind]
    if style:
        wall=[wall,0xcac1a3,0xacc5c0,0x99553c,0xe6ca96][style]
        trim=[trim,0x557759,0x366477,0x6a2c20,0x4e5353][style]
        roof=[roof,0x394b48,0x664941,0x683328,0x384551][style]
    side=0
    box(-6,-5,-.17,6,5,.018,[0x947657,0xb6b5a7,0x947567,0x655e52][kind])
    for i in range(1,20):
        y=-5+i*.5
        face((-5.8,y,.02),(5.8,y,.02),(5.8,y+.012,.02),(-5.8,y+.012,.02),0x554940)
    for side in range(4):
        L,t=(6,-5) if side%2==0 else (4.79,-6)
        spans=[(-L,-1.2),(1.2,L)] if side==0 else [(-L,L)]
        for a,b in spans:
            box(a,t,0,b,t+.21,H,wall)
            box(a,t-.055,-.09,b,t+.23,.33,0x665c51)
            box(a,t-.02,.33,b,t+.235,[.66,1.13,.53,1.25][kind],trim)
            box(a,t+.235,.04,b,t+.46,.055,0x473a30)
            if kind==0:
                for i in range(11):
                    z=.74+.22*i
                    box(a,t-.025,z,b,t,z+.018,0xa98162)
            if kind==3:
                for i in range(int((b-a)/.45)):
                    x=a+.12+i*.45
                    box(x,t-.04,1.25,x+.052,t,H,0x7d7772)
        box(-L,t-.07,H-.24,L,t+.25,H,roof)
        for x in (-L,L-.18):
            box(x,t-.09,0,x+.18,t+.21,H-.23,trim)
        if side==0:
            box(-1.2,t,2.5,1.2,t+.21,H,wall)
            for x in (-1.32,1.2):box(x,t-.1,0,x+.12,t+.24,2.54,iron)
            box(-1.32,t-.1,2.5,1.32,t+.24,2.6,iron)
            box(-1.6,t-.8,.006,1.6,t,.04,0xa9a090)
        for x in ([-3.65,3.65] if side%2==0 else [-2.4,2.4]):
            w=[.9,1.19,1.59,1.34][kind]
            z=[1,1.18,.79,2.39][kind]
            h=[2.6,2.81,2.62,3.65][kind]
            box(x-w-.09,t-.11,z-.1,x+w+.09,t-.042,h+.1,white if kind!=3 else iron)
            box(x-w,t-.12,z,x+w,t-.11,h,0x243338)
            box(x-w-.17,t-.24,z-.13,x+w+.17,t-.085,z-.04,0xcac0a6)
            for n in range(3):
                a=x-w+n*w*2/3
                b=a+w*2/3
                box(a+.029,t-.127,z+.032,b-.029,t-.121,h-.39,rng.choice([0x36464a,0x435053,0x213035,0x785947]))
                box(a+.029,t-.128,h-.34,b-.029,t-.121,h-.035,0x718387)
                box(a,t-.148,z,a+.047,t-.114,h,trim)
            box(x-w,t-.15,h-.39,x+w,t-.115,h-.34,trim)
            if kind==0:
                for a in (x-w-.48,x+w+.1):
                    box(a,t-.09,z,a+.38,t-.05,h,trim)
                    for k in (.19,1.26):box(a,t-.11,z+k,a+.38,t-.09,z+k+.07,iron)
                box(x-w-.23,t-.19,h+.1,x+w+.23,t-.08,h+.21,trim)
            if kind==3:
                for i in range(9):
                    a=x-w+.15+i*.3
                    box(a,t-.195,z,a+.026,t-.14,h,iron)
            if side!=2:
                box(x-w,t+.212,z,x+w,t+.245,h,0x524836)
                box(x-w+.07,t+.245,z+.07,x+w-.07,t+.25,h-.07,0xb1b1a0)
                box(x-.04,t+.25,z,x+.04,t+.28,h,white)
                box(x-w-.06,t+.21,z-.08,x+w+.06,t+.43,z,wood)
        if side==2 or side==1:
            for x in ([-4,-1.38,1.38,4] if side==2 else [-2.6,2.6]):
                # Open shelves, pantry, pharmacy or workshop
                c=[wood,0xd1d7cf,0x877761,0x5c6262][kind]
                box(x-1.09,t+.22,.06,x+1.09,t+1.1,.08,dark)
                for a in (x-1,x+.94):box(a,t+.26,.08,a+.06,t+.94,2.08,c)
                for n in range(5):
                    k=.1+n*.48
                    box(x-1,t+.25,k,x+1,t+.96,k+.06,c)
                    if n==4:continue
                    for i in range(4):
                        if rng.random()<.25:continue
                        a=x-.89+i*.46
                        size=rng.uniform(.11,.41)
                        col=rng.choice(([wood,0x888060,0xad8757],[white,0x7cb6b4,0xb6bcad],[0xb18144,0x9b3631,0x69884f,white],[0x9f542d,iron,0x70634c])[kind])
                        box(a,t+.38,k+.06,a+size,t+.86,k+.06+rng.uniform(.14,.41),col)
        if side==3:
            for x in (-2.45,.0,2.45):
                c=[wood,white,0xb5926d,iron][kind]
                top=.57 if kind==1 else .86
                for a in (x-1,x+.86):box(a,t+.28,.02,a+.14,t+1.09,top,c)
                box(x-1.09,t+.25,top,x+1.09,t+1.17,top+.08,c)
                if kind==1:
                    box(x-.98,t+.26,top+.08,x+.98,t+1.16,top+.2,0x89b2a7)
                    box(x-.94,t+.36,top+.2,x-.53,t+1.04,top+.29,white)
                else:
                    box(x-.95,t+.33,top+.08,x-.3,t+.84,top+.37,0x6a4834)
                    box(x-.96,t+.32,top+.37,x-.29,t+.85,top+.43,wood)
    side=0
    box(-6.27,-5.34,H,6.27,5.34,H+.17,roof)
    if kind==0 and style in (2,3,4):
        # Four hipped pitches, folded metal ridges and brick flue.
        low=H+.18
        high=low+[0,0,2.1,2.55,1.88][style]
        for d in (-1,1):
            for i in range(36):
                a,b=i/36,(i+1)/36
                def point(u,v):
                    return ((2*u-1)*(6.43-4.47*v),d*5.42*(1-v),low+(high-low)*v)
                face(point(a,0),point(b,0),point(b,1),point(a,1),shade(roof,1.09 if i%2 else .97))
                def hip(u,v):
                    return (d*(6.43-4.47*v),5.42*(2*u-1)*(1-v),low+(high-low)*v)
                face(hip(a,0),hip(b,0),hip(b,1),hip(a,1),shade(roof,.79 if i%2 else .72))
        box(-2,-.08,high-.03,2,.08,high+.11,iron)
        box(-2.6,.6,H,-2.05,1.3,high+.47,0x854234)
        box(-2.68,.54,high+.47,-1.98,1.36,high+.61,iron)
    elif kind in (0,3):
        rise=(2.04 if kind==0 else 1.21)+[0,.65,.25,.5,-.17][style]
        for x in (-6,6):
            face((x,-5,H+.165),(x,5,H+.165),(x,0,H+rise+.17),(x,0,H+rise+.17),shade(wall,.7))
        for d in (-1,1):
            for i in range(42):
                x=-6.3+i*.3
                face((x,5.38*d,H+.17),(x+.3,5.38*d,H+.17),(x+.3,0,H+rise+.17),(x,0,H+rise+.17),shade(roof,rng.uniform(.79,1.06) if d==-1 else .66))
                face((x,5.38*d,H+.18),(x+.027,5.38*d,H+.18),(x+.027,0,H+rise+.18),(x,0,H+rise+.18),shade(roof,1.26))
        box(-6.36,-.09,H+rise+.13,6.36,.09,H+rise+.24,iron)
        box(3,.8,H,3.63,1.53,H+rise+.93,0x956146)
        box(2.94,.74,H+rise+.93,3.69,1.59,H+rise+1.05,iron)
    else:
        for x in (-6,5.84):box(x,-5,H+.17,x+.16,5,H+.61,wall)
        for y in (-5,4.84):box(-6,y,H+.17,6,y+.16,H+.61,wall)
        box(-4,1,H+.17,-2,2.5,H+1.1,0x95958d)
        for i in range(7):
            k=H+.27+i*.105
            box(-3.9,.95,k,-2.1,1,k+.052,iron)
    for x in (-5.69,5.69):
        box(x,-5.19,.24,x+.095,-5.06,H,0x727069)
        for z in (.48,2.2):box(x-.02,-5.2,z,x+.12,-5,z+.07,iron)
    board=[1.28,2.6,3,2.65][kind]
    z=[2.91,3.18,3.16,3.32][kind]
    box(-board-.08,-5.28,z-.36,board+.08,-5.1,z+.36,iron)
    box(-board,-5.3,z-.32,board,-5.27,z+.32,trim)
    label(names[variant],0,-5.31,z,[1.92,4.32,4.58,4.49][kind],white)
    if kind==1:
        box(-.49,-5.24,3.62,.49,-5.06,4.6,white)
        box(-.13,-5.28,3.7,.13,-5.24,4.52,0xc53129)
        box(-.4,-5.29,3.98,.4,-5.24,4.24,0xc53129)
    for i in range(10):
        x=-1.7+i*.34
        color=white if kind==2 and i%2 else trim
        box(x,-6.14,2.61,x+.34,-5.04,2.68,color)
    for x in (-3.82,0,3.82):
        box(x-.68,-.14,H-.16,x+.68,.14,H,iron)
        box(x-.62,-.09,H-.18,x+.62,.09,H-.16,0xfff6cf)
    if style==1:
        # Painted veranda with a corrugated roof and pierced valance
        for i in range(42):
            x=-5.88+i*.28
            face((x,-7.13,2.52),(x+.28,-7.13,2.52),(x+.28,-5.22,2.86),(x,-5.22,2.86),shade(roof,1.24 if i%2 else .98))
            box(x,-7.13,2.39+(i%2)*.07,x+.23,-7.04,2.53,white)
        for x in [-5.68,-2.14,2.14,5.68]:
            box(x-.056,-7.04,-.22,x+.056,-6.93,2.53,white)
            box(x-.11,-7.11,.04,x+.11,-6.87,.69,trim)
        for k in [-1,1]:
            for i in range(17):
                x=k*(2.18+.206*i)
                box(x-.049,-7,-.14,x+.049,-6.93,.89,trim)
            x=-5.74 if k<0 else 2.1
            box(x,-7.07,.87,x+3.64,-6.9,.95,white)
    elif style==2:
        for i in range(33):
            x=-5.775+i*.35
            c=trim if i%2 else white
            face((x,-6.56,2.33),(x+.35,-6.56,2.33),(x+.35,-5.31,2.63),(x,-5.31,2.63),c)
            box(x,-6.57,2.17,x+.35,-6.5,2.35,c)
    elif style==3:
        for k in [-1,1]:
            x=k*4.82
            box(x-.24,-5.27,-.15,x+.24,-5,H+.1,0x653d30)
            for i in range(12):box(x-.28,-5.31,i*.27,x+.28,-5.24,i*.27+.058,0xb48261)
        for i in range(24):box(-6+i*.5,-5.17,H-.38,-5.77+i*.5,-5,H-.22,0xc7a384)
    elif style==4:
        box(-5.83,-5.69,H-.14,5.83,-5,H+.08,trim)
        for i in range(12):
            x=-5.6+i*.99
            box(x,-5.61,H-.27,x+.07,-5.09,H,iron)
        box(-4,1,H-.1,-3.93,1.06,H+3.02,iron)
        for i in range(6):box(-4.42,.97,H+1.73+i*.2,-3.44,1.04,H+1.76+i*.2,iron)
    # Angled rain streaks under sills, cable conduit and wall-mounted lamp
    for d in [-1,1]:
        z=[1,1.18,.79,2.39][kind]-.13
        for j in range(11):
            x=3.65*d+rng.uniform(-.88,.88)
            y=-5.052
            face((x,y,z),(x+.045,y,z),(x+.03,y,z-rng.uniform(.09,.54)),(x+.016,y,z-.11),shade(wall,.79))
    box(-1.59,-5.17,.23,-1.55,-5.12,2.26,iron)
    box(-1.72,-5.23,1.4,-1.43,-5.1,1.79,0x656452)
    box(-1.68,-5.24,1.54,-1.47,-5.22,1.73,0x222120)
    box(-1.71,-5.36,2.06,-1.43,-5.11,2.28,0xffdb94)
    box(-1.77,-5.42,2.28,-1.37,-5.1,2.34,iron)
    with open(f'home{variant}.bin' ,'wb') as f:
        f.write(struct.pack('<I',len(buf)//24)+buf)
    print(kind,len(buf)//72,'triangles')
