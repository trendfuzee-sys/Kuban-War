"""Generate prelit outdoor props. Local Z up, dimensions in metres."""
import numpy as np
from random import Random
from math import sin,cos,tau
import struct
rng=Random(1703)
R=rng.uniform
pick=rng.choice
V=lambda *p:np.array(p,dtype=float)
Z=V(0,0,1)
def polar(a,r=1,h=0): return V(r*cos(a),r*sin(a),h)
def unit(v): return v/np.linalg.norm(v)
def rgb(c): return V(c>>16,c>>8&255,c&255) if isinstance(c,int) else c
sun=unit(V(.48,-.52,.72))
data=bytearray()
def tri(a,b,c,color,lit=True):
    n=unit(np.cross(b-a,c-a))
    k=.75+.17*n[2]+.32*max(0,n@sun) if lit else 1
    i,j=((1,2),(0,2),(0,1))[np.argmax(abs(n))]
    clr=rgb(color)*k
    for p in (a,b,c):
        shade=min(1,.68+max(0,p[2])*.62) if lit else 1
        data.extend(struct.pack('<5f4B',*p,p[i]/3,p[j]/3,*np.clip(clr*shade,0,255).astype(int),255))
def quad(a,b,c,d,col,lit=True):
    tri(a,b,c,col,lit);tri(a,c,d,col,lit)
def save(name):
    assert len(data)%72==0
    count=len(data)//24
    print(name,count//3)
    with open(name+'.bin','wb') as f:f.write(struct.pack('<I',count)+data)
    data.clear()
def rod(a,b,r,s,col,n=6,cap=False,lit=True):
    w=unit(b-a)
    u=unit(np.cross(w,Z if abs(w[2])<.9 else V(1,0,0)))
    v=np.cross(w,u)
    ring=[cos(i*tau/n)*u+sin(i*tau/n)*v for i in range(n)]
    for i,y in enumerate(ring):
        x=ring[i-1]
        quad(a+x*r,a+y*r,b+y*s,b+x*s,rgb(col)*R(.91,1.08),lit)
        if cap:
            tri(a,a+y*r,a+x*r,col,lit);tri(b,b+x*s,b+y*s,col,lit)
def block(p,u,v,w,col):
    for x,y,z in [(u,v,w),(v,w,u),(w,u,v)]:
        for j in [1,-1]:
            q=p+z*j
            quad(q-x-y*j,q+x-y*j,q+x+y*j,q-x+y*j,col)
def clump(p,r,col,n=7,spray=0,jitter=.22):
    a=R(0,tau)
    rings=[[p+r*polar(a+i*tau/n+k*.33,R(1-jitter,1+jitter),k*R(.12,.56)) for i in range(n)] for k in (-1,1)]
    for i in range(n):
        a,b=rings[0][i-1],rings[0][i]
        c,d=rings[1][i],rings[1][i-1]
        tri(p-Z*r[2],b,a,rgb(col)*R(.76,1))
        quad(a,b,c,d,rgb(col)*R(.8,1.17))
        tri(p+Z*r[2],d,c,rgb(col)*R(.98,1.18))
    for _ in range(spray):
        q=pick(pick(rings))
        x=q-p
        y=np.cross(x,Z)*R(.09,.27)
        t=q+x*R(.12,.43)+Z*R(-.29,.21)*r[2]
        tri(q-x*.26+y,q-x*.26-y,t,rgb(col)*R(.75,1.4))
bark=0x695343
for i in range(7):
    rod(Z*.46,polar(i*.9,R(.55,1),-.04),.19,.06,bark,5)
A=V(.08,-.05,1.7)
B=V(-.14,.16,3.8)
C=V(.22,.15,5.45)
rod(-Z*.06,A,.38,.225,bark,10)
rod(A,B,.235,.155,bark,8)
rod(B,C,.16,.085,bark)
for i in range(10):
    t=i*2.4
    o=(A+(B-A)*(.2+i*.145)) if i<6 else B+(C-B)*((i-6)*.28)
    e=o+polar(t,R(.7,1.23),R(.68,1.31))
    rod(o,e,.115,.068,bark,5)
    for j in [-1,1]:
        f=e+polar(t+j*.63,R(.6,1.37) if i<8 else .45,R(.77,1.8))
        rod(e,f,.072,.018,bark,4)
        g=e*.6+f*.4
        rod(g,g+polar(t+j*1.12,.69,.65),.034,.006,bark,3)
        clump(f,V(1.17,1.05,1.18)*R(.8,1.29),pick([0x929039,0xb38a39,0x948443,0x777638,0x95712e]),7,17,.36)
        for leaf in range(310):
            theta=R(0,tau);r=R(.88,1.58);z=R(-1.22,1.22)
            mid=f+polar(theta,r*(1-.23*z*z),z)
            u=polar(theta+1.57,R(.07,.21),R(-.12,.12))
            v=polar(theta,R(.07,.23),R(-.15,.18))
            tri(mid-u,mid+u,mid+v,pick([0x4c5329,0xc38932,0xad963c,0x71551b,0x838437,0xd7b15b]))
save('tree')
rod(-Z*.1,Z*9.5,.236,.026,0x80604a,9)
for i in range(10):
    h=1.38+i*.81
    r=2.62-.21*i
    o=Z*(h+.67)
    for j in range(6):
        a=i*1.4+j*tau/6+R(-.16,.16)
        l=r*R(.72,1.07)
        e=polar(a,l,h+R(-.21,.38))
        if i<4:rod(o,e,.057,.014,bark,3)
        col=rgb(pick([0x516636,0x475834,0x415b40,0x657044]))*(.81+i*.04)
        u=polar(a+tau/4,.34*l)
        mid=(e+o)*.5
        peak=mid+Z*.46
        lo=mid-Z*.37
        ring=[e,mid+u,o+Z*.3,mid-u]
        for k,b in enumerate(ring):
            c=ring[k-1]
            tri(c,b,peak,col);tri(b,c,lo,col)
            t=(b+c)*.5
            tri(peak,t,(t-o)*1.21+o-Z*R(.2,.48),col*1.18)
            tri(t,b,t+polar(a,.22,-.44),col*.84)
clump(Z*9.15,V(.5,.46,1.09),0x637b4e,9,24)
save('pine')
for i in range(12):
    a=i*2.4
    p=polar(a,R(.29,1.04),R(.44,1.14))
    rod(-Z*.03,p,.035,.01,bark,4)
    clump(p,V(.52,.53,.49),pick([0x8c893d,0x62733c,0x736638]),6,18,.39)
save('bush')
wood=0x936241
iron=0x515453
for row in range(5):
    for i in range(14):
        a=(i+.5*row)*tau/14
        col=rgb(0xb3a38b)*R(.72,1.15)
        u=polar(a,.098)
        v=polar(a+tau/4,.143)
        block(polar(a,.61,.09+.18*row),u,v,Z*.089,col)
rod(Z*.45,Z*.47,.55,.55,0x24434c,20,True)
X=V(1,0,0);Y=V(0,1,0)
for k in [-1,1]:
    block(X*.62*k+Z*1.74,X*.072,Y*.072,Z*.86,wood)
    rod(X*.62*k+Z*1.97,X*.62*k+Y*.53+Z*2.22,.045,.045,wood,5)
    for i in range(10):
        block(X*(i-4.5)*.177+Y*k*.424+Z*2.38,X*.088,Y*.425-Z*.243*k,Y*.02*k+Z*.035,rgb(0x894637)*R(.77,1.12))
rod(-X*.8+Z*1.52,X*.88+Z*1.52,.092,.092,wood,12,True)
rod(X*.83+Z*1.52,X*.83+Z*1.26,.033,.033,iron)
rod(X*.83+Z*1.26,X*1.05+Z*1.26,.042,.042,wood,8,True)
for i in range(-4,5):rod(X*i*.032+Z*1.52,X*(i+.79)*.032+Z*1.52,.111,.111,0xbe9a69,9)
rod(Y*.1+Z*1.52,Y*.1+Z*.45,.014,.014,0xc49961)
save('well')
for i in range(11):
    clump(polar(i*tau/11,.49,.09),V(.16,.146,.119),rgb(0xa59c90)*R(.68,1.22),6)
for i in range(7):
    a=i*2.4
    rod(polar(a,.37,.09),polar(a+3,.15,.3),.066,.054,0x493227,6,True)
for i in range(18):
    p=polar(i*2.4,R(.04,.31),.13)
    h=R(.28,.91)-np.linalg.norm(p)*.64
    q=p+Z*h*.58+X*.041
    rod(p,q,.107,.068,pick([0xff7c14,0xffb429,0xffde59]),5,False,False)
    rod(q,q+Z*.42*h-X*.065,.071,.003,0xff5711,5,False,False)
for i in range(17):
    p=polar(i*2.4,R(.06,.32),R(.47,1.32))
    tri(p,p+Z*.042,p+X*.015,0xffb641,False)
save('firepit')
rod(-Z*.1,Z*6.9,.154,.087,0xb0a899,8,True)
rod(Z*.01,Z*.83,.162,.151,0x45413c,8)
for h in [.85,1.14,5.76,6.43,6.72]:
    rod(Z*h,Z*(h+.069),.17 if h<2 else .111,.17 if h<2 else .111,iron,10)
for h in [5.78,6.45]:
    rod(Z*h,X*1.47+Z*6.98,.039,.037,iron,8)
rod(X*1.44+Z*6.98,X*1.99+Z*6.99,.048,.048,iron,8)
clump(X*2+Z*6.963,V(.514,.249,.14),0x686967,10,0,.03)
rod(X*2+Z*6.81,X*2+Z*6.94,.165,.22,0xffe6a3,10,True,False)
block(Z*1.37+X*.16,X*.074,Y*.122,Z*.19,0x667670)
save('pole')
