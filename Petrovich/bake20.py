import import18 as src
from import18 import np,acc,Rotation
import struct
def bake(k):
 src.load(k)
 g=src.g;skin=g['skins'][0];ib=acc(skin['inverseBindMatrices']).reshape(-1,4,4).transpose(0,2,1)
 a=g['animations'][0]
 nodes=g['nodes'];nc=len(nodes)
 end=max(acc(sm['input'])[-1,0] for sm in a['samplers'])
 nt=25
 time=np.linspace(0,end,nt)
 mats=np.zeros((nt,nc,4,4))
 channels={}
 for c in a['channels']:
  s=a['samplers'][c['sampler']];t=c['target'];keys=acc(s['input'])[:,0];val=acc(s['output']).astype(float)
  if t['path']=='rotation':
   signs=np.where(np.sum(val[1:]*val[:-1],axis=1)<0,-1,1)
   val[1:]*=np.cumprod(signs)[:,None]
  channels[t['node'],t['path']]=np.stack([np.interp(time,keys,col) for col in val.T],axis=1)
 def visit(i,parent):
  n=nodes[i]
  def attr(name,default):return channels.get((i,name),np.asarray(n.get(name,default)))
  m=mats[:,i]
  if 'matrix' in n:m[:]=np.reshape(n['matrix'],(4,4)).T
  else:
   m[:,:3,3]=attr('translation',[0]*3);m[:,3,3]=1
   m[:,:3,:3]=Rotation.from_quat(attr('rotation',[0,0,0,1])).as_matrix()*attr('scale',[1]*3).reshape(-1,1,3)
  m[:]=parent@m
  for c in n.get('children',[]):visit(c,m)
 for root in g["scenes"][0]["nodes"]:visit(root,np.eye(4))
 pose=(mats[:,skin['joints']]@ib)[:,:,:3]
 parts=[]
 for mesh in g['meshes']:
  for p in mesh['primitives']:
   v={n:acc(i)for n,i in p['attributes'].items()}
   j=v['JOINTS_0'];w=v['WEIGHTS_0'];q=v['POSITION']
   verts=[]
   for frame in pose:
    tr=(frame[j]*w[:,:,None,None]).sum(axis=1)
    xyz=(tr[:,:,:3]@q[:,:,None])[:,:,0]+tr[:,:,3]
    normal=(tr[:,:,:3]@v['NORMAL'][:,:,None])[:,:,0]
    normal/=np.maximum(np.linalg.norm(normal,axis=1)[:,None],1e-10)
    verts.append(np.hstack([xyz,normal,v['TEXCOORD_0']]))
   parts.append((p['material'],np.array(verts),acc(p['indices']).flatten().copy()))
 points=np.concatenate([v[:,:,:3] for _,v,_ in parts],1)
 print(k,end,points[0].min(0),points[0].max(0),points[-1].mean(0)-points[0].mean(0))
 for i,n in enumerate(g['nodes']):
  if any(w in n.get('name','').lower() for w in [' l foot',' r foot','pelvis','hip','head_0','foot_l','foot_r']):print(n['name'],mats[0,i,:3,3])
 return parts
def emit(parts,n):
 mats=src.g['materials']
 src.write(len(mats))
 for m in mats:
  p=m['pbrMetallicRoughness'];src.write(0)
  src.material(src.image(p['baseColorTexture']),src.image(m['normalTexture']) if 'normalTexture' in m else None,src.image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,1024)
 src.write(len(parts))
 for i,a,t in parts:
  assert a.shape==(n,len(a[0]),8) and np.isfinite(a).all() and t.max()<len(a[0])
  src.write(i,len(a[0]),len(t))
  src.out.write(a.astype('<f4').tobytes());src.out.write(t.astype('<u4').tobytes())
def build():
 src.out=open('actors20.bin','wb')
 parts=[]
 for i,v,t in src.geometry('bdb9c9'):
  q=v[:,[2,0,1,5,3,4,6,7]].copy();q[:,[1,4]]*=-1;q[:,:3]*=.0104;q[:,2]+=.012
  # The source mesh has no animation. Pivot lower limbs around the hips.
  frames=[]
  for phase in np.arange(24)*np.pi/12:
   a=q.copy()
   w=np.clip((1.02-a[:,2])/.22,0,1)
   theta=.43*np.sin(phase)*w*np.clip(a[:,1]/.08,-1,1)
   for x,z,h in [(0,2,.92),(3,5,0)]:
    a[:,x]=q[:,x]*np.cos(theta)-(q[:,z]-h)*np.sin(theta)
    a[:,z]=h+q[:,x]*np.sin(theta)+(q[:,z]-h)*np.cos(theta)
   frames.append(a)
  parts.append((i,np.array(frames),t))
 emit(parts,24)
 walk=bake('2be19b');idle=bake('03759b')
 parts=[]
 for (i,v,t),(i2,u,t2) in zip(walk,idle):
  assert np.array_equal(t,t2) and i==i2
  q=np.concatenate([v[:-1],u[:-1]])[:,:,[2,0,1,5,3,4,6,7]]
  q[:,:,[0,3]]*=-1;q[:,:,:3]*=.0183;q[:,:,0]-=.085
  parts.append((i,q,t))
 emit(parts,48)
 src.out.close()
if __name__=='__main__':build()
