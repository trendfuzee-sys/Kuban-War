"""Smooth lofts in metres; normals and joint ids accompany each vertex."""
import struct,random
from math import *
from pathlib import Path
random.seed(1144)
R=random.uniform
pick=random.choice
def add(a,b):return tuple(x+y for x,y in zip(a,b))
def sub(a,b):return tuple(x-y for x,y in zip(a,b))
def mul(a,k):return tuple(x*k for x in a)
def cross(a,b):return (a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0])
def unit(a):return mul(a,1/max(1e-10,hypot(*a)))
def polar(t,r,z):return (r*cos(t),r*sin(t),z)
def rgb(c,k):return [int(max(0,min(255,(c>>i&255)*k))) for i in [16,8,0]]
def sp(a,p):return copysign(abs(a)**p,a)
out=open('atelier.bin','wb')
buf=bytearray()
bone=0
def save(i):
 assert len(buf)%120==0
 print(i,len(buf)//120)
 out.write(struct.pack('<I',len(buf)//40));out.write(buf);buf.clear()
def vertex(v,n,c):
 x,y,z=v
 k=(.9+.10*n[2]+.08*n[0])*min(1,.56+max(z,0)*1.5)
 return struct.pack('<6f4B3f',x,y,z,x*1.6+y*.23,y*.9+z*1.7,bone,*rgb(c,k),255,*n)
def face(c,a,b,d,e=None):
 n=unit(cross(sub(b,a),sub(d,a)))
 A,B,D=[vertex(t,n,c) for t in (a,b,d)]
 buf.extend(A+B+D)
 if e:buf.extend(A+D+vertex(e,n,c))
def rings(rows,c):
 n=len(rows[0]);prev=None
 for i,row in enumerate(rows):
  line=[]
  for j,v in enumerate(row):
   u=sub(row[(j+1)%n],row[j-1])
   w=sub(rows[min(len(rows)-1,i+1)][j],rows[max(0,i-1)][j])
   line.append(vertex(v,unit(cross(u,w)),c))
  if prev:
   for j in range(n):buf.extend(prev[j-1]+prev[j]+line[j]+prev[j-1]+line[j]+line[j-1])
  prev=line
def loft(c,sections,n=16,p=.86):
 rows=[]
 for z,x,y,a,b in sections:
  rows.append([(x+a*sp(cos(t*tau/n),p),y+b*sp(sin(t*tau/n),p),z) for t in range(n)])
 rings(rows,c)
def ell(c,v,r,p=1,n=14,m=8):
 x,y,z=v;a,b,h=r
 loft(c,[(z+h*sp(sin(t),p),x,y,a*sp(cos(t),p),b*sp(cos(t),p)) for t in [-1.57075+3.14150*i/m for i in range(m+1)]],n,p)
def box(c,x,y,z,a,b,h):
 q=[(x+i*a*.5,y+j*b*.5,z+k*h*.5) for k in (-1,1) for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]]
 for f in [(3,2,1,0),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]:face(c,*(q[i] for i in f))
def rod(c,a,b,r,s=None,n=9):
 w=unit(sub(b,a));u=unit(cross(w,(0,0,1) if abs(w[2])<.9 else (0,1,0)));v=cross(w,u)
 if s==None:s=r
 def ring(p,t):return [add(p,add(mul(u,t*cos(i*tau/n)),mul(v,t*sin(i*tau/n)))) for i in range(n)]
 rings([ring(a,.0001),ring(a,r),ring(b,s),ring(b,.0001)],c)
black=0x202126;iron=0x525454;rubber=0x161717;chrome=0xc0bdb0;paint=0x696b51;glass=0x26373e
def tire(v,axis,r):
 x,y,z=v;a=axis
 def section(t):
  return [(x+cos(i*tau/48)*t[0]*r,y+t[1]*r,z+sin(i*tau/48)*t[0]*r) if a==1 else (x+t[1]*r,y+cos(i*tau/48)*t[0]*r,z+sin(i*tau/48)*t[0]*r) for i in range(48)]
 rings([section(k) for k in [(.51,-.32),(.89,-.32),(.99,-.245),(1,.245),(.89,.32),(.51,.32)]],rubber)
 def pt(i,t,d):
  m=cos(i*tau/36)*r*t;l=sin(i*tau/36)*r*t
  return (x+m,y+d*r,z+l) if a else (x+d*r,y+m,z+l)
 for i in range(36):
  face(0x2d2b29,pt(i,1.012,-.24),pt(i+.55,1.012,-.24),pt(i+.75,1.012,.24),pt(i+.2,1.012,.24))
 rod(0x918b77,pt(0,0,-.31),pt(0,0,.31),.58*r,n=32)
 for k in [-1,1]:
  rod(iron,pt(0,0,.30*k),pt(0,0,.34*k),r*.41,n=24)
  rod(chrome,pt(0,0,.32*k),pt(0,0,.41*k),r*.19,n=18)
  for j in range(6):rod(black,pt(j*6,.31,.34*k),pt(j*6,.31,.36*k),.028,n=7)
box(black,0,0,.57,4,1.58,.4)
ell(paint,(0,0,.944),(2.09,.98,.437),.19,40,16)
ell(paint,(-.49,0,1.447),(1.59,.963,.554),.155,40,14)
ell(paint,(1.34,0,1.36),(.767,.949,.125),.24,32,12)
ell(0x8e8b6c,(-.52,0,2.025),(1.59,.98,.072),.19,32,10)
for k in [-1,1]:
 for x in [-1.38,1.36]:
  tire((x,.936*k,.428),1,.433)
  for i in range(16):
   def a(j):return (x+.515*cos(j*pi/16),k*1.041,.51+.515*sin(j*pi/16))
   rod(iron,a(i),a(i+1),.05,n=6)
 for x,w in [(-1.41,.84),(-.49,.78),(.48,.97)]:
  ell(black,(x,.961*k,1.668),(w*.48,.039,.282),.23,20)
  ell(glass,(x,.974*k,1.67),(w*.45,.036,.246),.24,20)
  box(0x6d8383,x,k*1.011,1.83,w*.83,.004,.014)
  if x> -1:
   box(black,x-w*.47,k*.989,1.05,.014,.015,.66)
   box(chrome,x-w*.31,k*.995,1.28,.17,.025,.048)
 box(black,0,1.005*k,.538,1.71,.19,.09)
 rod(iron,(.95,k,1.46),(.89,1.205*k,1.53),.025)
 ell(iron,(.88,1.19*k,1.60),(.056,.118,.145),.41)
 box(rubber,2.101*k,0,.605,.155,2.1,.16)
 ell(black,((1.091 if k>0 else -2.064),0,1.663),(.055,.867,.28),.19,24)
 ell(glass,((1.109 if k>0 else -2.081),0,1.663),(.055,.81,.234),.2,24)
 if k>0:
  box(black,1.168,0,1.72,.026,.043,.47)
  for y in [-.81,.81]:
   rod(black,(2.045,y,1.11),(2.111,y,1.11),.15,n=30)
   rod(0xffebbe,(2.11,y,1.11),(2.128,y,1.11),.124,n=32)
   ell(0xb22d17,(-2.093,y,1.05),(.043,.092,.164),.32)
   box(0xf99330,-2.14,y,1.14,.02,.146,.048)
   box(chrome,-2.14,y,.996,.02,.146,.029)
 box(black,2.186*k,0,.636,.03,.52,.138);box(0xf1dfb8,2.205*k,0,.636,.01,.49,.11)
 for j in range(7):box(black,2.212*k,.055*(j-3),.64,.01,.029,.063)
 rod(iron,(-1.93,k*.76,2.17),(.925,k*.76,2.17),.025)
 for i in range(4):rod(iron,(-1.78+i*.85,k*.76,2.05),(-1.78+i*.85,k*.76,2.17),.02)
for j in range(8):rod(iron,(-1.9+j*.397,-.76,2.16),(-1.9+j*.397,.76,2.16),.017)
for i in range(15):box(rubber,2.1,.081*(i-7),1.116,.035,.045,.243)
tire((-2.22,.12,1.234),0,.428)
rod(black,(-2,-.8,1.3),(-2.26,-.82,2.84),.009,.003)
for i in range(340):
 x=R(-1.96,1.96);z=R(.68,1.06)
 box(pick([0x58472f,0x89704a,0x463b2d]),x,pick([-1,1])*.982,z,R(.01,.072),.006,R(.005,.028))
save(53)
for variant in range(5):
 dead=variant==3;dan=variant==0;woman=variant==4
 coat=[0x353639,0x535643,0x73432e,0x273b43,0x93492b][variant]
 pants=[0x252535,0x3f4339,0x303940,0x303338,0x2d3948][variant]
 skin=0x94afa1 if dead else 0xc98b66
 hair=0x45352b if not woman else 0x7d4729
 strap=0x39271e;boot=0x2a2420
 def shape(c,sections):loft(c,sections,24,.83)
 for k in [-1,1]:
  bone=k
  y=(.102+.009*variant)*k;x=(.061 if variant!=1 else -.056)*k
  ell(boot,(.055+x,y,.091),(.168,.078,.082),.54,20)
  ell(black,(.055+x,y,.037),(.18,.083,.032),.44,20)
  shape(pants,[(.17,x,y,.066,.076),(.28,x,y,.086,.083),(.427,x+.022,y,.079,.081),(.483,x+.037,y,.089,.092),(.516,x+.027,y,.081,.087),(.61,x,y,.098,.091),(.767,0,y,.115,.104),(.88,0,y*.84,.132,.11),(.96,0,y*.78,.086,.09)])
  shape(boot,[(.072,x,y,.081,.079),(.129,x,y,.098,.086),(.205,x-.008,y,.081,.088),(.348,x,y,.092,.092),(.367,x,y,.095,.095)])
  for i in range(5):rod(0x58473a,(x+.083,y-.044,.125+.021*i),(x+.083,y+.044,.131+.021*i),.004)
  if dan:rod(0xb22c1e,(x+.018,y*1.72,.35),(0,y*1.85,.88),.012,.018)
  for z in [.396,.438,.552,.617,.683,.724]:
   ell(pants,(x+.017,y,z),(.086+.02*(z>.54),.089,.024),.78)
  if not dan:ell(pants,(x,y+.093*k,.727),(.079,.033,.104),.35)
 bone=0
 ell(pants,(0,0,.892),(.142,.206,.118),.61,22)
 bone=3
 shape(coat,[(.854,0,0,.152,.211),(.936,0,0,.162,.213),(1.004,0,0,.133,.178),(1.109,0,0,.146,.181),(1.267,.012,0,.162,.207),(1.38,.004,0,.146,.243),(1.448,-.007,0,.121,.22),(1.498,0,0,.089,.097)])
 ell(strap,(0,0,1.005),(.157,.2,.043),.43,24)
 box(0xb69961,.16,0,1.004,.022,.092,.065)
 rod(strap,(.115,.165,1.41),(.161,-.117,1.044),.025,n=12)
 rod(strap,(-.103,.166,1.43),(-.146,-.113,1.037),.026)
 if variant==1 or dead:
  ell(0x393d30,(-.154,0,1.236),(.101,.178,.208),.4,20)
  for j in [-1,0,1]:box(0x53513c,-.258,.092*j,1.21,.034,.079,.18)
 for k in [-1,1]:
  ell(coat,(.143,.094*k,1.285),(.028,.07,.07),.45)
  if dan:
   for j in range(6):rod(0xc3ac78,(.166,k*(.045+j*.018),1.378),(.176,k*(.045+j*.018),1.273),.008)
  ell(strap,(.112,.153*k,1.01),(.052,.054,.084),.39)
  bone=2*k
  shoulder=(-.008,k*.219,1.364)
  elbow=(.082 if dead else -.014,k*.281,1.095 if not dead else 1.174)
  hand=(.421 if dead else .14,k*(.208 if dead else .244),1.28 if dead else .892)
  if dan and k==-1:elbow=(-.105,-.317,1.144);hand=(.118,-.184,1.03)
  if variant==1 and k==-1:elbow=(.033,-.273,1.12);hand=(.212,-.092,1.29)
  if woman and k==1:elbow=(.081,.261,1.15);hand=(.21,.059,1.166)
  ell(coat,shoulder,(.113,.092,.114),.85,18)
  rod(coat,shoulder,elbow,.097,.074,16)
  ell(coat,elbow,(.082,.076,.085))
  rod(coat,elbow,hand,.081,.055,16)
  for j in range(4):
   p=add(elbow,mul(sub(hand,elbow),.12+j*.208))
   ell(coat,p,(.069-j*.004,.077-j*.006,.035),.83)
  rod(0x392f2a,add(hand,mul(sub(elbow,hand),.1)),add(hand,mul(sub(elbow,hand),.21)),.062,.064,14)
  ell(skin,hand,(.053,.043,.074),.81)
  for j in range(4):ell(skin,add(hand,(.024,.012*(j-2),-.048)),(.023,.011,.036))
  if k==1 and not woman and not dead:
   rod(iron,hand,add(hand,(.047,0,-.268)),.016,.01)
   box(iron,.157,.248,.822,.048,.045,.146)
 bone=4
 rod(skin,(0,0,1.423),(.021,0,1.59),.078,.073,20)
 ell(coat,(0,0,1.491),(.107,.124,.048),.6,20)
 shape(skin,[(1.508,.061,0,.06,.053),(1.54,.043,0,.092,.079),(1.591,.035,0,.105,.094),(1.663,.024,0,.117,.103),(1.717,.007,0,.114,.098),(1.778,.002,0,.079,.08),(1.796,0,0,.01,.015)])
 ell(hair,(-.022,0,1.714),(.125,.109,.106),.89,24)
 ell(skin,(.143,0,1.623),(.031,.021,.037),.73)
 for k in [-1,1]:
  ell(skin,(.007,k*.104,1.623),(.029,.013,.043))
  ell(0xb77455 if not dead else 0x597369,(.118,k*.064,1.624),(.019,.029,.021),1,12)
  rod(0x986552 if not dead else 0x4c766a,(.151,.016*k,1.594),(.13,k*.046,1.578),.004,.003)
  ell(0x2d2222,(.133,k*.043,1.661),(.014,.028,.012))
  ell(0xe4d2ad,(.146,k*.043,1.661),(.006,.019,.006))
  ell(0xa6ffeb if dead else 0x271e18,(.146,k*.043,1.661),(.008,.008,.007))
  rod(hair,(.144,.017*k,1.677),(.126,.071*k,1.693),.011,.007)
  if dan:rod(hair,(.159,0,1.59),(.124,.081*k,1.563),.018,.01)
 if not dead:
  for i in range(3):rod(0x976047,(.133,-.044,1.698+i*.006),(.133,.044,1.698+i*.006),.0014)
 if dan:
  for i in range(55):
   t=sin(i*2.39)
   rod([hair,0x76513b,0x2d2121][i%3],(.147-.028*t*t,.068*t,1.559),(.152-.03*t*t,.064*t,1.49+.024*t*t+.008*cos(i)),.006,.002,6)
 if not woman:ell(hair,(.111,0,1.55),(.042,.077,.047))
 else:ell(hair,(-.102,0,1.63),(.079,.115,.171))
 if dan:
  ell(0x242326,(.003,0,1.796),(.137,.133,.103),.44,24)
  ell(0x9b2821,(.003,0,1.892),(.115,.111,.016),.55,24)
  for i in range(95):
   t=R(0,tau);ell(pick([0x201e20,0x343032,0x484441]),polar(t,.131,R(1.728,1.863)),(.011,.013,.025),1,6,4)
 elif variant==1:
  ell(0x505242,(0,0,1.762),(.158,.136,.109),.64,24)
  ell(0x272828,(0,0,1.717),(.16,.14,.024),.55,24)
 elif not woman:
  ell(coat,(0,0,1.753),(.132,.12,.082),.66,22);ell(coat,(.121,0,1.713),(.106,.098,.015))
 if dead:
  for i in range(38):
   t=R(0,tau);ell(pick([0x518777,0x2b4944,0x83a69d]),polar(t,.124,R(1.436,1.554)),(.029,.025,R(.03,.095)),.7,8,4)
 bone=0
 save(54+variant)
# Branch network with tapered forks and independent leaf clusters
for j in range(13):
 a=j*2.39
 start=polar(.1,.12,1.8+.35*j)
 tip=add(start,polar(a,R(1.05,2.4),R(1.35,2.69)))
 rod(0x483a2d,start,tip,.123,.039)
 for l in range(5):
  p=add(start,mul(sub(tip,start),.52+l*.115))
  q=add(p,polar(a+R(-1.6,1.6),R(.4,1.27),R(.21,1.45)))
  rod(0x4e3a2c,p,q,.041,.009,5)
  for k in range(5):
   b=add(q,polar(R(0,tau),R(.17,.79),R(-.68,.64)))
   face(0x402f20,add(q,(.021,0,0)),add(q,(-.021,.02,0)),b)
   for i in range(30):
    g=add(b,polar(R(0,tau),R(.01,.62),R(-.43,.44)))
    d=polar(R(0,tau),R(.045,.15),R(-.075,.075))
    e=polar(R(0,tau),R(.03,.13),R(-.167,.167))
    face(pick([0x777139,0xa4833d,0x765122,0xb8772e,0x504527,0x464127,0x886532]),sub(g,d),add(g,d),add(g,e))
rod(0x503b2e,(0,0,-.08),(.12,0,2.3),.327,.216,13)
rod(0x503b2e,(.12,0,2.3),(.06,0,7.14),.226,.036,10)
save(59)
for j in range(17):
 for i in range(3):
  def tr(k,l):return polar(k*tau/3,1.3-.049*l,l*2.84)
  c=0xb3422d if j%2 else 0xcac1ab
  rod(c,tr(i,j),tr(i,j+1),.064,n=6)
  rod(c,tr(i,j),tr(i+1,j),.043,n=6)
  rod(c,tr(i,j),tr(i+1,j+1),.031,n=5)
 if j in [5,10,14]:
  for i in range(3):rod(iron,tr(i,j),polar(i*tau/3,12,0),.021,n=4)
rod(iron,(0,0,46),(0,0,55),.14,.046)
ell(0xff3528,(0,0,55),(.19,.19,.29))
save(60)
for i in [-1,1]:
 x=2.48*i
 rod(0xc9baa1,(x,0,0),(x,0,17),2.31,n=44)
 rod(0x665c52,(x,0,17),(x,0,19),2.44,.36,44)
 for j in range(13):
  z=1.39*j;rod(iron,(x,0,z),(x,0,z+.079),2.343,n=32)
 for j in range(39):box(iron,x,-2.36,5+.33*j,.58,.084,.049)
 for k in [-1,1]:rod(iron,(x+.26*k,-2.36,5),(x+.26*k,-2.36,18),.037)
box(0x786653,0,0,19,10,1,.72)
save(61)
for z,r,h,c in [(4,3.8,1.64,0x78604c),(5.64,2.67,4.43,0xe1ccad),(10,2.91,.37,0x595b50)]:
 rod(c,(0,0,z),(0,0,z+h),r,n=12)
for i in range(12):
 a=i*tau/12
 rod(0xf4e6cc,polar(a,2.66,5.6),polar(a,2.66,10.05),.13,n=9)
 ell(0x393e3d,polar(a+.26,2.56,7.7),(.42,.42,1.23),.6)
loft(0xb09845,[(h,0,0,r,r) for h,r in [(10,2.43),(10.7,2.7),(11.36,2.74),(12.3,2.27),(13.24,1.05),(14,.31),(14.6,.01)]],36,1)
rod(0xe4c367,(0,0,14),(0,0,16.3),.085);box(0xe4c367,0,0,15.56,1.38,.14,.12)
save(62)
# Abandoned works with fractured concrete and exposed steel
for y in [-4.7,4.7]:
 for i in range(7):
  x=-5.4+i*1.78;h=R(2,7)
  box(0x756962,x,y,4.2+h/2,.67,.67,h)
  for k in range(6):rod(0x473326,(x+R(-.25,.25),y,4+h),(x+R(-.8,.8),y+R(-.6,.6),5+h+R(0,2)),.022,n=5)
 box(0x625b54,0,y,6,12,.57,.45)
for i in range(89):
 ell(0x786457,(R(-5,5),R(-4,4),4.8),(R(.08,.58),.38,R(.16,.88)),.54,8,4)
save(63)
# Riverside boathouse trusses
for y in range(-5,6):
 for k in [-1,1]:
  rod(0x534235,(6*k,y,4),(0,y,7.5),.107,n=6)
  if y<5:face(0x606663,(6*k,y,4),(0,y,7.5),(0,y+1,7.5),(6*k,y+1,4))
 if abs(y)==5:
  for i in range(-11,12):box(0x776455,i*.5,y,4.1+(11-abs(i))*.145,.475,.13,.3+(11-abs(i))*.29)
save(64)
for j in range(50):
 v=(R(-2.2,2.2),R(-.55,.55),-.03)
 for i in range(16):
  t=R(0,tau);r=R(.02,.38);h=R(.08,.53);p=add(v,polar(t,r*.52,h*.72));q=add(v,polar(t,r,h))
  b=polar(t+pi*.5,R(.006,.026),0)
  c=pick([0x836734,0x77532a,0xb18648,0xb89c54,0x58431f])
  face(c,sub(v,b),add(v,b),add(p,b),sub(p,b));face(c,sub(p,b),add(p,b),q)
for i in range(53):
 p=(R(-2.25,2.25),R(-1,1),.02)
 face(pick([0xbca571,0x463929,0x635444]),p,add(p,(.09,.12,.02)),add(p,(R(-.13,.14),.08,.04)))
save(65)
# water tower
rod(0x715449,(0,0,0),(0,0,11),1.25,1.02,36)
loft(0x9d5037,[(z,0,0,r,r) for z,r in [(10,1),(11,2.6),(14,2.6),(14.8,.03)]],40,1)
for j in range(5):rod(iron,(0,0,11+j*.7),(0,0,11.09+j*.7),2.64,n=36)
for k in [-1,1]:rod(iron,(.27*k,-1.34,.1),(.27*k,-1.34,10.3),.037)
for j in range(30):box(iron,0,-1.34,.28+j*.33,.59,.08,.05)
save(66)
# Dense roadside poplar
rod(0x524335,(0,0,-.06),(.17,.09,13),.245,.04,10)
for j in range(80):
 a=j*2.4;z=2.65+j*.129;r=R(.72,1.68)*sin((z-1)*.233)**.6
 q=polar(a,r,z+1.5)
 rod(0x574833,(.1,.04,z),q,.037,.005,4)
 for i in range(60):
  p=add(q,polar(R(0,tau),R(0,.66),R(-.76,.76)))
  face(pick([0x93904a,0x635a2d,0x403e22,0x665324,0x99713b]),p,add(p,polar(i*2,.24,.15)),add(p,polar(i*2+2,.16,-.23)))
save(67)
# Receiver, twin tubes, slide and left glove
steel=0x42464b; gun=0x22252a; brass=0xb2874d
ell(steel,(.022,0,.006),(.14,.037,.057),.28,28,12)
for k in [-1,1]:
 rod(gun,(.02,.022*k,.04),(.58,.022*k,.04),.024,.021,32)
 for x in [.12,.51,.575]:rod(steel,(x,.022*k,.04),(x+.013,.022*k,.04),.025,n=24)
 rod(0x080908,(.586,.022*k,.04),(.592,.022*k,.04),.017,n=22)
for j in range(16):
 x=.139+j*.012
 ell(0x693c25 if j%2 else 0x855536,(x,0,-.006),(.012,.049,.038),.5,20)
for j in range(12):box(steel,.139+j*.029,0,.064,.017,.013,.008)
box(brass,.55,0,.072,.013,.008,.015)
for j in range(5):
 x=-.067+j*.039
 rod(0x992d21,(x,-.037,-.027),(x,-.037,.028),.015,n=14)
 rod(brass,(x,-.037,.028),(x,-.037,.038),.016,n=14)
rod(0x444638,(-.13,.207,-.256),(.197,.065,-.061),.071,.048,20)
ell(0x342b23,(.222,.043,-.043),(.073,.051,.041),.71,22)
for j in range(4):ell(0x4b392f,(.181+.032*j,-.015,-.046),(.019,.046,.023),.7,14)
save(68)
bone=3
for z in [1.124,1.215,1.306]:
 ell(0x504f42,(.143,0,z),(.068,.206,.067),.35)
for k in [-1,1]:
 ell(0x766c47,(.01,k*.24,1.416),(.14,.112,.082),.52)
 box(0xc49247,.198,k*.093,1.295,.014,.1,.025)
bone=4
ell(0x363938,(.01,0,1.76),(.16,.149,.124),.68)
box(0x181818,.151,0,1.663,.033,.206,.049)
save(69)
bone=3
rod(steel,(.01,-.19,1.35),(.68,-.13,1.35),.051,.023,16)
rod(gun,(.63,-.135,1.35),(.83,-.122,1.35),.023,n=18)
rod(0x334331,(.04,-.23,1.16),(.23,-.17,1.35),.073)
rod(0x494737,(.06,.22,1.16),(.43,-.15,1.33),.062)
ell(0xdc3424,(.79,-.127,1.39),(.013,.014,.014))
save(70)
for k in [-1,1]:
 rod(0x387677,(-.12,k*.18,1.06),(-.113,k*.31,2.1),.033)
 for j in range(6):
  z=1.5+j*.115
  rod(0x99ceb3,(-.11,k*(.22+.013*j),z),(-.1,k*(.46+.05*sin(j)),z+.124),.055,.004)
rod(brass,(-.12,-.32,2.1),(-.12,.32,2.1),.027)
loft(0xb78a47,[(1.887,-.12,0,.133,.133),(1.953,-.12,0,.082,.082),(2.09,-.12,0,.036,.036)])
save(71)
for j in range(-2,3):rod(0xe64b24,(.17,.064*j,1.02),(.17,.064*j,1.39),.035,n=12)
for z in [1.08,1.34]:box(gun,.2,0,z,.025,.345,.042)
save(72)
for k in [-1,1]:
 ell(0x234e54,(0,.229*k,1.423),(.183,.153,.094),.45)
 for j in range(7):
  x=.16-j*.047
  rod(0xc8ad6b,(x,.31*k,1.409),(x,.42*k,1.23+.065*sin(j)),.017,.006)
for j in range(13):
 a=j*.48
 rod(0x76ccbd,(0,.15*cos(a),1.69),(-.07,.42*cos(a),1.98+.24*sin(a)),.042,.002)
ell(0x16333d,(.183,0,1.246),(.081,.195,.197),.51)
ell(0x6cffd1,(.265,0,1.26),(.027,.068,.084))
save(73)
bone=0
rod(steel,(0,0,-.29),(0,0,.153),.024,.019)
for k in [-1,1]:
 rod(steel,(0,0,.147),(.046*k,0,.197),.035,.023)
 rod(steel,(.046*k,0,.197),(.042*k,0,.248),.024,.017)
save(74)
# Geometry in metres. Shared wheel axis is Y, front points along positive X.
def coach(tow):
 c=0xa5522b if tow else 0xd5c59d
 stripe=0x474e50 if tow else 0x34615d
 rear=.86 if tow else -3.54
 mid=(rear+3.54)/2
 length=3.54-rear
 box(black,0,0,.68,7.05,1.79,.32)
 box(c,mid,0,1.29,length,2.29,.87)
 box(stripe,mid,0,1.37,length+.016,2.304,.21)
 box(black,mid,0,2.18,length-.04,2.21,.93)
 box(c,mid,0,2.685,length,2.32,.14)
 box(iron,mid,0,2.797,1.16,1.42,.09)
 if tow:
  box(iron,-1.34,0,.99,4.35,2.23,.17)
  for j in range(13):box(0x856444,-3.35+j*.33,0,1.097,.31,2.12,.062)
  box(black,.11,0,1.31,1,1.42,.45)
  rod(iron,(-2.87,0,2.47),(-2.87,0,1.55),.024)
  rod(0xe4aa36,(-2.87,0,1.55),(-2.87,0,1.31),.105)
 for k in (-1,1):
  for x in (-2.23,2.24):
   tire((x,.997*k,.459),1,.454)
   box(black,x-.5,k*.99,.53,.06,.33,.69)
   box(iron,x,1.105*k,.954,1.19,.21,.076)
  box(stripe,0,1.07*k,.71,3.35,.143,.32)
  if tow:
   rod(c,(.45,k*.58,1.17),(-2.87,k*.12,2.47),.13,.098)
   rod(iron,(-1.28,k*.58,1.14),(-1.7,k*.29,2.03),.076)
   box(0xe29325,2.1,k*.73,2.86,.26,.23,.17)
  n=2 if tow else 6
  for j in range(n):
   x=rear+(j+.5)*length/n
   box(glass,x,k*1.116,2.17,length/n-.106,.034,.79)
   box(0x64818b,x,k*1.135,2.39,length/n-.117,.012,.033)
   box(c,x-length/n*.5+.03,k*1.126,2.16,.08,.05,.97)
  box(c,3.48,k*1.11,2.17,.12,.08,.98)
  box(0x293f4b,3.541,k*.534,2.16,.036,1.039,.836)
  box(glass,rear-.008,k*.534,2.16,.035,1.02,.76)
  rod(black,(3.32,1.12*k,2.58),(3.25,1.37*k,2.39),.023)
  box(iron,3.25,k*1.37,2.22,.079,.17,.37)
  box(black,3.56,k*.896,1.135,.07,.45,.28)
  box(0xffe6bc,3.61,k*.85,1.13,.045,.268,.17)
  box(0xe98b23,3.61,k*1.046,1.13,.044,.094,.17)
  box(iron,k*3.554,0,.732,.19,2.34,.235)
  box(0xbd3121,-3.664,k*.92,.758,.05,.35,.112)
  box(0xe6dbb9,k*3.665,0,.74,.03,.53,.125)
  for j in range(6):box(black,k*3.687,.062*(j-2.5),.74,.015,.029,.066)
  if not tow:
   for j in range(3):box(black,1.2+j*.51,1.161*k,1.24,.025,.02,1.04)
   for j in range(2):box(glass,1.45+j*.51,1.17*k,1.33,.41,.035,.61)
 for i in range(6):box(black,3.56,0,1.01+i*.084,.05,1.22,.05)
coach(False)
save(91)
coach(True)
save(92)
out.close()
