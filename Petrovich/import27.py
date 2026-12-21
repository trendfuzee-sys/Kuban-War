"""Quest props. Textured glTF meshes retain shared materials and their original pivots relative to the group."""
import import18 as src
import numpy as np
def prop(k,span,drop=()):
 parts=src.geometry(k)
 parts=[(m,q,t) for m,q,t in parts if m not in drop]
 groups=sorted(set(m for m,q,t in parts))
 assert 0<len(groups)<=8
 xyz=np.concatenate([q[:,:3] for m,q,t in parts])
 low,high=xyz.min(0),xyz.max(0);pivot=(low+high)*.5;pivot[1]=low[1]
 src.write(len(groups))
 for i in groups:
  m=src.g['materials'][i];p=m['pbrMetallicRoughness'];src.write(0)
  src.material(src.image(p['baseColorTexture']),src.image(m['normalTexture']) if 'normalTexture' in m else None,src.image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,256 if len(groups)>3 else 512)
 src.write(len(groups))
 for i in groups:
  off=0;inds=[];vert=[]
  for j,q,t in parts:
   if i!=j:continue
   inds.append(t.astype(np.uint32)+off);off+=len(q);vert.append(q)
  q=np.concatenate(vert);t=np.concatenate(inds)
  q[:,:3]=(q[:,:3]-pivot)*(span/max(high-low))
  q=q[:,[2,0,1,5,3,4,6,7]]
  if k=='04741a':
   q=q[:,[1,0,2,4,3,5,6,7]];q[:,[1,4]]*=-1;q[:,2]-=span*.118
  assert t.max()<len(q) and np.isfinite(q).all()
  src.write(groups.index(i),len(q),len(t))
  src.out.write(q.astype('<f4').tobytes());src.out.write(t.astype('<u4').tobytes())
with open('quest27.bin','wb') as src.out:
 prop('619484',1.72)
 prop('d55f6f',1.24,(5,))
 prop('5b6093',.42)
 prop('a61ea9',3.65)
 prop('c7544d',5.9)
 prop('b07769',.37)
 prop('58b855',2.6)
 prop('89a79e',2.14,(4,9))
 prop('04741a',1.06)
 prop('8f10a3',.52)
