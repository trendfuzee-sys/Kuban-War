"""Static and skinned props, glTF metres and engine +Z. Credits in README."""
import import18 as src
from bake20 import bake
import numpy as np
def add(k,length,axis=1,center=False):
 if k=='7625e9':parts=[(i,q[:24],t) for i,q,t in bake(k)]
 else:parts=[(i,q[None],t) for i,q,t in src.geometry(k)]
 if k=='886637':parts=parts[:1]
 if k in ('988b08','03e17b'):parts=[p for p in parts if p[0]==0]
 mats=sorted({i for i,q,t in parts})
 assert len(mats)<=8 and len(parts)<=16
 src.write(len(mats))
 for i in mats:
  m=src.g['materials'][i];p=m.get('pbrMetallicRoughness',{})
  ref=p.get('baseColorTexture') or m['extensions']['KHR_materials_pbrSpecularGlossiness']['diffuseTexture']
  src.write(0)
  src.material(src.image(ref),src.image(m['normalTexture']) if 'normalTexture' in m else None,src.image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,512 if k in ('886637','bbeccd','03e17b','988b08','194bec') or len(mats)>2 else 1024)
 xyz=np.vstack([q[0,:,:3] for _,q,_ in parts])
 low=xyz.min(0);high=xyz.max(0);pivot=(low+high)*.5
 if not center:pivot[1]=low[1]
 scale=length/max(high-low)
 src.write(len(parts))
 for i,q,t in parts:
  q=q.copy()
  # The source exports the loose projectile alongside the launcher.
  if k=='99c0af' and i==5:q[:,:,:3]-=[.0815,.159,.581]
  if k=='7625e9':q[:,:,2]-=np.linspace(0,916.86,25)[:24,None]
  q[:,:,:3]=(q[:,:,:3]-pivot)*scale
  if k in ('bbeccd','14bf00'):q=q[:,:,[0,2,1,3,5,4,6,7]];q[:,:,[1,4]]*=-1
  else:q=q[:,:,[2,0,1,5,3,4,6,7]];q[:,:,[0,3,1,4]]*=axis
  assert t.max()<q.shape[1] and np.isfinite(q).all()
  src.write(mats.index(i),q.shape[1],len(t))
  src.out.write(q.astype('<f4').tobytes());src.out.write(t.astype('<u4').tobytes())
with open('arsenal25.bin','wb') as src.out:
 add('886637',.128,1,True)
 add('79bc67',1.17,1,True)
 add('99c0af',1.25,-1,True)
 add('b269c0',6.6)
 add('88442c',9.4)
 add('bbeccd',.78,1,True)
 add('988b08',1.91)
 add('03e17b',1.6)
 add('194bec',4.1)
 add('7625e9',1.77)
 add('537813',1.8)
 add('a644ac',.22,1,True)
 add('14bf00',.91,1,True)
