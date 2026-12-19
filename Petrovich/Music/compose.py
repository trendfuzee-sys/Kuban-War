"""Original loop score for «Без номера». Only additive/modal synthesis and filtered noise.
Run python compose.py to synthesize all eight 3-minute cues. Requires numpy, scipy.
"""
from pathlib import Path
from functools import lru_cache
import wave, os
os.environ['OPENBLAS_NUM_THREADS']='1'
import numpy as np
from scipy.signal import butter,sosfilt
from multiprocessing import Pool
SR=48000
N=180*SR
pi=np.pi
sin=np.sin
exp=np.exp
# Name, bars, tonic, scale, diatonic bass motion, call, response, time accents
minor=[0,2,3,5,7,8,10]
major=[0,2,4,5,7,9,11]
dorian=[0,2,3,5,7,9,10]
phryg=[0,1,3,5,7,8,10]
cues=[
 ('Тапок у калитки',60,50,major,[0,3,0,4,5,3,4,0],[4,2,1,0,2,1,-1,0],[7,6,4,5,3,4,2,1],[0,2.5]),
 ('Боковая улица',76,45,minor,[0,0,5,3,0,4,5,6],[0,1,4,5,3,1,0,-1],[7,4,5,3,2,1,0,-1],[0,1.5,2,3.75]),
 ('Кирпич',64,48,dorian,[0,2,5,3,0,6,3,0],[2,4,7,6,4,2,3,1],[2,0,-1,2,0,1,-1,-3],[0,2,3.5]),
 ('Пустая тара',72,47,minor,[0,3,0,4,0,5,3,4],[0,1,2,4,5,4,2,0],[2,4,1,3,4,2,1,0],[0,1.75,2.5]),
 ('Пропуск',68,45,dorian,[0,6,0,3,4,0,2,6],[0,4,7,8,7,4,2,1],[5,4,1,0,-3,0,1,4],[0,.75,2,2.75,3.5]),
 ('Гудок снизу',48,43,phryg,[0,0,1,3,0,5,1,4],[0,1,0,-3,-1,0,4,1],[7,5,4,1,0,1,-1,0],[0,2.5]),
 ('Вновь у моста',84,46,minor,[0,5,3,4,0,2,5,6],[7,4,2,1,2,0,1,-1],[0,4,5,3,4,6,5,4],[0,.75,1.5,2.5,3]),
 ('Открыто',64,50,minor,[0,5,6,3,0,4,3,0],[4,2,1,0,2,1,-1,0],[2,0,2,4,5,3,1,0],[0,1.5,2,3.5])]
def build(i):
 name,bars,tonic,scale,roots,call,answer,hits=cues[i]
 rng=np.random.default_rng(8642+i)
 beat=45/bars
 song=np.zeros((N,2),'f')
 def filt(w,freq,kind='low'):
  return sosfilt(butter(2,freq,fs=SR,btype=kind,output='sos'),w).astype('f')
 def noise(n,f1,f2):
  x=filt(rng.standard_normal(n,'f'),[f1,f2],'bandpass')
  return x/(x.std()+1e-8)
 def add(sec,src,g,pan):
  k=round(sec*SR)%N
  for c,v in enumerate([1-pan,1+pan]):
   s=src*(g*np.sqrt(v*.5))
   left=min(len(s),N-k)
   song[k:k+left,c]+=s[:left]
   if left<len(s):song[:len(s)-left,c]+=s[left:]
 @lru_cache(maxsize=115)
 def note(voice,midi,duration):
  t=np.arange(int(SR*duration),dtype='f')/SR
  hz=440*2**((midi-69)/12)
  q=2*pi*hz*t
  tail=np.minimum(1,(duration-t)/min(.46,duration*.3))**1.25
  def attack(n):return 1-exp(-n*t)
  if voice=='strings':
   q+=.14*sin(2*pi*(4.17+rng.random())*t)
   w=sin(q)+.42*sin(q*2.002)+.22*sin(q*3.001)+.095*sin(q*5.003)+.075*sin(q*6.002)
   w+=.64*sin(.994*q+.2)+.55*sin(q*1.004-.2)
   w*=.62*attack(3)*(.89+.11*sin(t*4.8))*tail
  elif voice=='reed':
   v=q+.16*sin(t*30)*attack(4)+.48*exp(-20*t)
   w=(sin(v)+.23*sin(2*v)+.25*sin(3*v)+.11*sin(v*5.003)+.03*noise(len(t),1100,3600))*attack(15)*tail
  elif voice=='flute':
   v=q+.19*sin(33*t)*attack(4)+.66*exp(-12*t)
   w=(sin(v)+.14*sin(2*v)+.035*sin(v*3)+.038*noise(len(t),620,2400))*attack(10)*tail
  elif voice=='bass':
   w=(sin(q)+.33*sin(q*2)+.16*sin(q*3)+.12*sin(q*4.001))*attack(80)*exp(-1.6*t)*tail
  elif voice in ('lute','glass','keys'):
   glass=voice=='glass'
   w=0
   for n,a in enumerate(([1,2.72,4.87,6.11,9.3] if glass else [1,2.001,3.001,4.004,5.006,6.01,8.018]),1):
    decay=(1.1 if voice=='keys' else 1.95)+n*.65
    w=w+sin(q*a+(.18*n if not glass else .05))*exp(-decay*t)*(n**(-.87))
   w+=.33*sin(.996*q)*exp(-2*t)
   w=(w+.085*noise(len(t),1100,4000)*exp(-75*t))*attack(640)*tail
  elif voice=='drum':
   v=q+5.4*(1-exp(-52*t))
   w=(sin(v)*exp(-6*t)+.39*sin(v*1.53)*exp(-9*t)+.19*noise(len(t),90,1300)*exp(-31*t))*tail*attack(500)
  elif voice=='brush':
   w=(noise(len(t),3550,8900)*.34+noise(len(t),440,4300)*.46)*exp(-21*t)*tail*attack(320)
  elif voice=='horn':
   v=q+sin(2.4*t)*.42
   w=np.tanh(.94*sin(v)+.48*sin(v*2)+.33*sin(v*3)+.3*sin(v*3.006)+.21*sin(v*5.005))*attack(2.3)*tail
  return w.astype('f')
 def pitch(d):
  return tonic+12*(d//7)+scale[d%7]
 def play(b,v,d,l,g,p=0):
  m=pitch(d)
  add(b*beat+rng.normal(0,.009),note(v,m,round(l*beat,3)),g,p)
 for bar in range(bars):
  pos=bar/bars
  b=4*bar
  block=bar//4
  energy=[.35,.65,.49,.89,.34,.8,1,.29][min(7,int(8*pos))]
  if i==7 and pos>.70:scale=major
  if i==6:energy=min(1,energy+.27)
  root=roots[(bar//2)%8]
  if root>4:root-=7
  if bar%2==0:
   for off,pan in [(0,-.5),(2,.27),(4,.52),(8,-.25)]:
    if off==8 and block%3!=1:continue
    level=(.068 if i in (0,3) else .108)*(.49+energy*.5)
    play(b,'strings',root+off,9.3,level*(.65 if off==8 else 1),pan)
   if i>=4 or i==1:
    play(b,'horn',-7,8.4,.11*energy,.066)
  if i==5 and bar%8 in (2,3,5):play(b+.5,'horn',(-7 if bar%8==2 else -3),4.4,.18,-.21)
  play(b,'bass',root-7,2.8,.26*(.72+.3*energy))
  if energy>=.45 or i in (0,3,4):
   play(b+2.03,'bass',root-3 if bar%2==0 else root-7,1.9,.15)
  pattern=[[0,4,2,4,7,4,2,4],[0,2,4,7,8,7,4,2],[0,4,7,9,7,4,8,4]][(block+i)%3]
  v='lute' if i in (0,4) else 'glass' if i in (3,5) else 'keys'
  for j,off in enumerate(pattern):
   if j%2 and energy<.61:continue
   if i==5 and j not in (0,3,6):continue
   if bar%4==3 and j>=5:continue
   if bar%8==7 and j:continue
   play(b+.5*j+.035*(j%2),v,root+off,2.45,(.087 if v=='glass' else .155)*rng.uniform(.68,1.14),(-.42 if bar%2 else .27)+j*.02)
  if bar%4==0 and (bar%16!=12 or i==0):
   melody=call if block%3==0 else answer
   voice=['reed','keys','flute','reed','flute','glass','horn','flute'][i]
   if i==7 and pos>.72:voice='reed'
   for j,step in enumerate([0,1.5,2,3.5,6,8,9,11.5]):
    dur=[1.6,.69,1.59,2.5,1.8,1.2,2.3,3.6][j]
    lift=7 if voice in ('reed','flute','keys') else 0
    play(b+step,voice,melody[j]+lift,dur,.134*(.76+energy*.46),-.12)
  if energy>.36 and bar%8!=7:
   for j,o in enumerate(hits):
    add((b+o)*beat,note('drum',35 if not j else 43+(bar%2)*3,.88),(.15 if i in (0,3,5) else .32)*(1 if j==0 else .69)*energy,.08*j)
   for j in range(8):
    if i==5 or (j%2==0 and energy<.76):continue
    add((b+.5*j)*beat,note('brush',45,.46),(.088 if j in (2,6) else .023)*energy,.43)
  if i>0 and bar%8==7:
   t=np.arange(int(2.6*beat*SR),dtype='f')/SR
   add((b+1.4)*beat,noise(len(t),130,2200)*np.sin(pi*t/(2.6*beat))**2,.035,-.44)
 # Weather layers, plus birds in opening and pitched, distant sea in later chapters.
 for k in range(36):
  t=np.arange(SR*8,dtype='f')/SR
  gust=noise(len(t),70,330+i*58)*sin(pi*t/8)**2
  add(k*5,gust,rng.uniform(.012,.036)*(.51+i*.13),rng.uniform(-.88,.88))
  if i==0 and k%3==0:
   for j in range(3):
    q=np.arange(int(.19*SR),dtype='f')/SR
    chirp=sin(2*pi*(q*(2100+88*j)+(q-.13)**2*4300))*sin(pi*q/.19)**2
    add(k*5+.29*j,chirp,.011,.64)
  if i>=6:
   spray=noise(len(t),750,5500)*sin(pi*t/8)**4
   add(k*5+.8,spray,.012,rng.uniform(-.7,.7))
 # Circular cross-channel reflections preserve all tail samples across loop point.
 for ch in range(2):
  room=np.zeros(N,'f')
  for j in range(10):
   delay=int(SR*(.038+j*.047+rng.uniform(-.012,.012)))
   room+=np.roll(song[:,(ch+j)%2],delay)*(.139*.888**j)
  song[:,ch]+=filt(room,4300)
 rms=np.sqrt((song**2).mean())
 result=np.int16(np.tanh(song*(.090/rms))*30000)
 # Smooth the residual seam of the causal room filter over 2ms.
 correction=(result[0].astype('f')-result[-1])/2
 w=.5+.5*np.cos(np.linspace(0,pi,96))
 result[:96]=np.rint(result[:96]-w[:,None]*correction)
 result[-96:]=np.rint(result[-96:]+w[::-1,None]*correction)
 dst=Path(__file__).parent/f'{i}.wav'
 with wave.open(str(dst),'wb') as f:
  f.setparams((2,2,SR,N,'NONE','not compressed'));f.writeframes(result.astype('<i2').tobytes())
 assert dst.stat().st_size==N*4+44
 print(i,name,'rms',np.sqrt(np.mean((result.astype('f')/32768)**2)), 'peak',abs(result).max(), 'seam',abs(result[-1]-result[0]),flush=True)
if __name__=='__main__':
 with Pool(2) as pool:pool.map(build,range(8))
