"""Static and skinned props, glTF metres and engine +Z. Credits in README."""
import import18 as src
from bake20 import bake
import numpy as np
def add(k,length,axis=1,center=False):
 if k=='9d00bf':
  ps=bake(k)
  frame=min(range(25),key=lambda j:np.linalg.norm(ps[6][1][j,:,::2][:,:2].mean(0)-ps[-1][1][j,:,::2][:,:2].mean(0)))
  parts=[(i,q[frame:frame+1],t) for i,q,t in ps if i]
 else:parts=[(i,q[None],t) for i,q,t in src.geometry(k)]
 if k=='ca5852':parts=parts[:1]
 if len(parts)>16:
  assert len(set(i for i,q,t in parts))==1
  off=0;inds=[]
  for i,q,t in parts:
   inds.append(t.astype(np.uint32)+off);off+=q.shape[1]
  parts=[(0,np.concatenate([q for i,q,t in parts],1),np.concatenate(inds))]
 mats=sorted({i for i,q,t in parts})
 assert len(mats)<=8 and len(parts)<=16
 src.write(len(mats))
 for i in mats:
  m=src.g['materials'][i];p=m.get('pbrMetallicRoughness',{})
  ref=p.get('baseColorTexture') or m['extensions']['KHR_materials_pbrSpecularGlossiness']['diffuseTexture']
  src.write(0)
  base=src.image(ref)
  if k=='9d00bf' and i in (2,4):
   from PIL import Image
   px=np.asarray(base.convert('RGB')).astype(float)
   if i==4:px*=np.where((px.mean(2)>122)[:,:,None],.19,.7)
   else:px*=.41
   base=Image.fromarray(px.astype('uint8'))
  src.material(base,src.image(m['normalTexture']) if 'normalTexture' in m else None,src.image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,512 if k in ('6449c7','2db0a0','2563ec') else 256)
 xyz=np.vstack([q[0,:,:3] for _,q,_ in parts])
 low=xyz.min(0);high=xyz.max(0);pivot=(low+high)*.5
 if not center:pivot[1]=low[1]
 scale=length/max(high-low)
 src.write(len(parts))
 for i,q,t in parts:
  q=q.copy()
  if k=='9d00bf' and i==3:print('head',((q[0,:,:3].mean(0)-pivot)*scale))
  q[:,:,:3]=(q[:,:,:3]-pivot)*scale
  q=q[:,:,[2,0,1,5,3,4,6,7]]
  assert t.max()<q.shape[1] and np.isfinite(q).all()
  src.write(mats.index(i),q.shape[1],len(t))
  src.out.write(q.astype('<f4').tobytes());src.out.write(t.astype('<u4').tobytes())
with open('extras26.bin','wb') as src.out:
 add('2527cd',0.31)
 add('09751b',0.45)
 add('ca5852',0.79)
 add('43f8b3',3.8)
 add('210be8',2)
 add('1acbdf',1.66)
 add('15997f',1.8)
 add('a3c221',2)
 add('4e9020',0.226)
 add('9d00bf',1.81)
 add('6449c7',30)
 add('2db0a0',10)
 add('2563ec',10)
 add('ca4582',1.5)
