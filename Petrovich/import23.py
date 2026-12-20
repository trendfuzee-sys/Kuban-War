"""Rig sampling and stage coordinates for the 2.3 cast. Attribution in README."""
import import18 as src
from bake20 import bake
import numpy as np
def model(k,h,frames=1,walk=False):
 if frames>1 or k=='d13155':
  parts=bake(k)
  parts=[(i,q[:frames] if frames==1 else q[:24:24//frames],t) for i,q,t in parts]
 else:parts=[(i,q[None],t) for i,q,t in src.geometry(k) if k!='e2f39f' or i]
 mats=sorted(set(i for i,_,_ in parts));assert len(mats)<=8 and len(parts)<=16
 src.write(len(mats))
 for i in mats:
  m=src.g['materials'][i];p=m['pbrMetallicRoughness'];src.write(0)
  src.material(src.image(p['baseColorTexture']),src.image(m['normalTexture']) if 'normalTexture' in m else None,src.image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,512 if len(mats)>2 or k in ['1132fa','c93633','c9193e','e2f39f'] else 1024)
 xyz=np.concatenate([q[:,:,:3] for _,q,_ in parts],1)
 a=xyz[0].min(0);b=xyz[0].max(0);o=(a+b)*.5;o[1]=a[1]
 scale=h/(b[1]-a[1])
 if k=='e2f39f':o=(a+b)*.5;scale=1.3
 src.write(len(parts))
 for i,q,t in parts:
  q=q.copy();q[:,:,:3]=(q[:,:,:3]-o)*scale
  if k=='8be2aa':q[:,:,2]-=np.linspace(0,2.883*scale,25)[:24,None]
  if k!='e2f39f':q=q[:,:,[2,0,1,5,3,4,6,7]]
  q[:,:,[1,4]]*=-1
  if k in ['c9193e','f5eb5f']:
   y,z=q[:,:,1].copy(),q[:,:,2].copy()
   side=np.sign(y);r=abs(y)-h*.105
   theta=np.clip(r/(h*.05),0,1)*(.77 if k=='f5eb5f' else 1.12)
   dz=z-h*.79
   q[:,:,1]=side*(abs(y)+r*(np.cos(theta)-1)+dz*np.sin(theta))
   q[:,:,2]=z+dz*(np.cos(theta)-1)-r*np.sin(theta)
  if walk:
   q=np.repeat(q,24,axis=0);u=np.arange(24)[:,None]*np.pi/12
   theta=.43*np.sin(u)*np.clip(q[:,:,1]/.078,-1,1)*np.clip((1.02-q[:,:,2])/.22,0,1)
   for x,z,pivot in [(0,2,.92),(3,5,0)]:
    dx=q[:,:,x].copy();dz=q[:,:,z]-pivot
    q[:,:,x]=dx*np.cos(theta)-dz*np.sin(theta)
    q[:,:,z]=pivot+dx*np.sin(theta)+dz*np.cos(theta)
   q[:,:,2]+=.022*np.abs(np.sin(u))
  assert len(q)==(24 if walk else frames) and np.isfinite(q).all() and t.max()<q.shape[1]
  src.write(mats.index(i),q.shape[1],len(t))
  src.out.write(q.astype('<f4').tobytes());src.out.write(t.astype('<u4').tobytes())
with open('actors20.bin','wb') as src.out:
 model('d13155',1.83,walk=True)
 model('f5eb5f',1.82,walk=True)
with open('village23.bin','wb') as src.out:
 model('9aa5d0',1.67,12)
 model('c9193e',1.17)
 model('2bea7d',1.82,12)
 model('8ec8f8',1.76,12)
 model('8be2aa',1.71,24)
 model('c93633',.61)
 model('e2f39f',.36)
 model('1132fa',.79)
