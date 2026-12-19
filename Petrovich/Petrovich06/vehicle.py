from math import *
import struct
from pathlib import Path
buf=bytearray()
def face(c,*v):
 for j in range(1,len(v)-1):
  for x,y,z in (v[0],v[j],v[j+1]):buf.extend(struct.pack('<5f4B',x,y,z,x,z,c>>16,(c>>8)&255,c&255,255))
def box(x,y,z,a,b,h,c):
 v=[(x+i*a/2,y+j*b/2,z+k*h/2) for k in [-1,1] for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]]
 for f in [(3,2,1,0),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]:face(c,*(v[i] for i in f))
def wheel(x,y,r,w,c):
 a=[(x+r*cos(i*pi/16),y+j*w,.44+r*sin(i*pi/16)) for i in range(32) for j in [-1,1]]
 for i in range(0,64,2):face(c,a[i-2],a[i],a[i+1],a[i-1])
 face(c,*a[::2]);face(c,*a[1::2])
def build(dst):
 green=0x6a714b;dark=0x28251f
 box(0,0,.69,4.18,1.77,.57,green);box(-.49,0,1.15,3.04,1.77,.55,0x535b40)
 box(1.55,0,1.073,1.1,1.65,.24,green);box(-.49,0,1.72,3,1.7,.67,0x293841);box(-.49,0,2.1,3.17,1.83,.14,0x93916b)
 for i in (-1,1):
  for x in [-1.97,-.99,.05,1]:box(x,i*.86,1.68,.083,.086,.78,green)
  for x in [-1.28,1.36]:
   wheel(x,i*.91,.44,.155,0x191819);wheel(x,i*1.07,.263,.02,0x766e58);wheel(x,i*1.094,.12,.028,dark)
   box(x,i*.914,.942,1.06,.27,.11,green)
  box(2.12,i*.66,.93,.1,.29,.22,0xffd69a);box(0,i*.99,.395,1.44,.2,.08,dark)
  box(.84,i*1.037,1.52,.14,.15,.25,dark);box(2.11*i,0,.48,.21,1.96,.14,0x4c4941)
 for i in range(11):box(2.11,i*.084-.42,.9,.03,.046,.33,dark)
 Path(dst).write_bytes(struct.pack('<I',len(buf)//24)+buf)
if __name__=='__main__':build('jeep.bin')
