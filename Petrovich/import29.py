"""Roadside collection. Merge parts per material to keep draw calls bounded."""
import import18 as src
import numpy as np
from PIL import Image
items=[('7d776b',7.4),('e79f70',4.9),('59fd8a',20.),('5ed2b4',4.1),('16f3d0',2.55),('989ea7',3.3),('45d81e',2.65),('9ad6bc',1.8),('c65a00',3.4),('f2f21a',1.25),('16ad60',6.),('cd9a56',10.8)]
with open('route29.bin','wb') as src.out:
 for k,span in items:
  parts=src.geometry(k)
  xyz=np.vstack([q[:,:3]for i,q,t in parts])
  a,b=xyz.min(0),xyz.max(0);pivot=(a+b)*.5;pivot[1]=a[1]
  scale=span/max(b-a)
  mats=sorted(set(i for i,q,t in parts))
  assert len(mats)<=8
  src.write(len(mats))
  for i in mats:
   m=src.g['materials'][i];p=m.get('pbrMetallicRoughness',{})
   base=src.image(p['baseColorTexture']) if 'baseColorTexture' in p else Image.new('RGB',(16,16),tuple(int(255*v) for v in p.get('baseColorFactor',[.26,.28,.29])[:3]))
   src.write(int(m.get('alphaMode')=='BLEND'))
   src.material(base,src.image(m['normalTexture']) if 'normalTexture' in m else None,src.image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,16 if base.width==16 else 1024 if span>=4 and i==0 else 512)
  src.write(len(mats))
  for i in mats:
   points=[];indices=[];count=0
   for j,q,t in parts:
    if j!=i:continue
    q[:,:3]=(q[:,:3]-pivot)*scale
    q=q[:,[2,0,1,5,3,4,6,7]]
    if k=='7d776b':q[:,[0,1,3,4]]*=-1
    points.append(q);indices.append(t.astype(np.uint32)+count);count+=len(q)
   q=np.vstack(points);t=np.concatenate(indices)
   assert t.max()<count and np.isfinite(q).all()
   src.write(mats.index(i),count,len(t));src.out.write(q.astype('<f4').tobytes());src.out.write(t.astype('<u4').tobytes())
