import numpy as np, wave,io,struct
from scipy.ndimage import map_coordinates, gaussian_filter1d
R=np.random.default_rng(907)
with open("weather.bin","wb") as out:
 y,x=np.mgrid[0:1024,0:2048]/1024
 a=0
 for n in (4,8,16,32,64,128,256,512):
  a=a+map_coordinates(R.normal(size=(n,n*2)),[y*n,x*n],order=3,mode='grid-wrap')*(4/n)**.78
 for layer in (a, a+.35*np.roll(a,70,axis=0)):
  out.write(np.uint8(np.clip((layer+.45)*138,0,255)).tobytes())
 for i in range(12):
  rate=24000;t=np.arange(int(rate*(.12 if i<2 else .36 if i<8 else 1.4)))/rate
  z=R.normal(size=len(t))
  if i<2:
   v=(.12*np.sin(t*(3200+1300*i))+.15*np.sin(t*6200)+.03*z)*np.exp(-t*40)
  elif i<8:
   m=(i-2)//2
   v=(.36*np.sin((680-680*t)*t)+.5*gaussian_filter1d(z,[1.8,.55,4][m]))*np.exp(-t*27)+.14*z*np.exp(-t*14)*np.sin(55*t)**2
   if m==2:v+=np.roll(v,1380)*.24
  elif i==8:v=.17*gaussian_filter1d(z,4)*np.sin(t*2.24)**2
  elif i==9:v=.09*gaussian_filter1d(z,2)*np.sin(t*2.24)**2
  elif i==10:v=.72*gaussian_filter1d(z,38)*np.exp(-t*2)*np.sin(12*t)
  else:v=.22*gaussian_filter1d(z,1)*np.exp(-t*7)
  b=io.BytesIO()
  with wave.open(b,'wb') as f:
   f.setparams((1,2,rate,0,'NONE',''));f.writeframes(np.int16(np.clip(v,-.99,.99)*30000).tobytes())
  out.write(struct.pack('<I',len(b.getvalue()))+b.getvalue())
