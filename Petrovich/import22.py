"""CC BY modules, metres, +Z up. See README for the original artists."""
import numpy as np
import import18 as src
with open('locations22.bin','wb') as src.out:
 for k in ['3c2184','f4b38c','9698ae']:
  (i,q,t),=src.geometry(k)
  m=src.g['materials'][i];p=m['pbrMetallicRoughness']
  src.write(1,0)
  src.material(src.image(p['baseColorTexture']),src.image(m['normalTexture']),src.image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,1024)
  if k=='9698ae':
   q=q[:,[2,0,1,5,3,4,6,7]]
   q[:,:3]=(q[:,:3]+[.2375,.078,-.54])*[8/5.351,3.55,1.35]
   q[:,3:6]/=[8/5.351,3.55,1.35]
  else:
   q=q[:,[0,2,1,3,5,4,6,7]]
   q[:,[1,4]]*=-1
   if k=='3c2184':
    q[:,:3]=(q[:,:3]+[0,281,-102])*[.032,.036,.027]
    q[:,3:6]/=[.032,.036,.027]
   else:q[:,:3]=(q[:,:3]+[0,0,.382])*3.25
  q[:,3:6]/=np.maximum(1e-8,np.linalg.norm(q[:,3:6],axis=1)[:,None])
  src.write(1,0,len(q),len(t))
  src.out.write(q.astype('<f4').tobytes());src.out.write(t.astype('<u4').tobytes())
