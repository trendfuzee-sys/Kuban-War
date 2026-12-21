"""District and interior collection. Merge parts per material to keep draw calls bounded."""
import import18 as src
import numpy as np
from PIL import Image
items=[('03550a', 2.15), ('d0ff25', 0.69), ('6b2862', 1.77), ('8001f9', 2.65), ('25aa85', 1.79), ('1b258b', 4.65), ('d8442b', 2.25), ('d3bd63', 3.6), ('6e35f6', 1.04), ('053537', 1.39), ('9f6f90', 0.52), ('964ae9', 2.14), ('f8c13a', 2.12), ('a74180', 1.32), ('7f3659', 0.93), ('48e8f2', 1.91), ('d012d0', 1.06), ('6881aa', 6.32), ('fa3e0b', 6.1), ('55118b', 4.22), ('9b5677', 1.18), ('a10a60', 5.3), ('ec37cc', 1.11), ('aa842d', 10.1), ('d45218', 12.35), ('c5c009', 0.44), ('565559', 0.68), ('679c0f', 2.14), ('fac9f2', 0.55), ('34e922', 2.88), ('f9088f', 7.5), ('056ccf', 1.03), ('26fb0d', 0.45), ('cfe42b', 1.58), ('3f4205', 2.45), ('a5ed4c', 7.54), ('29eae0', 1.09), ('b66d5b', 2.21), ('8cda43', 2.6), ('7cbe6c', 0.55), ('2166fb', 13.3), ('cec642', 3.4), ('bff3a3', 25.0), ('43f8b3', 2.45), ('ccf5a5', 4.9), ('2358b3', 0.43), ('b6b571', 1.49), ('cc7793', 0.44), ('fee40d', 8.0), ('b228a2', 1.14), ('08a4f4', 12.5), ('e48bb0', 2.03), ('073070', 13.0), ('8d1c55', 0.85), ('827973', 1.34), ('5c26a8', 12.1), ('5a2010', 2.63)]
with open('district30.bin','wb') as src.out:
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
   src.write(0)
   src.material(base,src.image(m['normalTexture']) if 'normalTexture' in m else None,src.image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,16 if base.width==16 else min(2048 if span>=4 else 1024,2**int(np.log2(max(32,min(base.width,base.height))))) if i==mats[0] else 512,base.convert('RGBA').getchannel('A') if m.get('alphaMode')=='MASK' or k in ('aa842d','d45218') else None)
  src.write(len(mats))
  for i in mats:
   points=[];indices=[];count=0
   for j,q,t in parts:
    if j!=i:continue
    q[:,:3]=(q[:,:3]-pivot)*scale
    q=q[:,[2,0,1,5,3,4,6,7]]
    points.append(q);indices.append(t.astype(np.uint32)+count);count+=len(q)
   q=np.vstack(points);t=np.concatenate(indices)
   assert t.max()<count and np.isfinite(q).all()
   src.write(mats.index(i),count,len(t));src.out.write(q.astype('<f4').tobytes());src.out.write(t.astype('<u4').tobytes())
