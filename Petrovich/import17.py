"""Offline glTF 2.0 skin + HDR import for the native renderer. See Visual17.md."""
from pathlib import Path
import numpy as np, struct,json,io,hashlib,subprocess
from PIL import Image
from scipy.spatial.transform import Rotation
def asset(name,url,sha):
 p=Path('visual17')/name
 p.parent.mkdir(exist_ok=True)
 if not p.exists():subprocess.run(['curl','-fsSL','--retry','3','--max-time','160',url,'-o',str(p)],check=True)
 if hashlib.sha256(p.read_bytes()).hexdigest()!=sha:raise ValueError(name)
 return p.open('rb')
f=asset('xd.glb','https://huggingface.co/datasets/allenai/objaverse/resolve/main/glbs/000-144/0d7a343dcb6f401197a73c91aee93f6d.glb','05ae2da9d86424698454f577e82ec4164231c06b432290ef1b9f29872a621f52')
assert f.read(4)==b'glTF'
f.seek(12)
def chunk():
 n,t=struct.unpack('<II',f.read(8));return f.read(n)
g=json.loads(chunk());data=chunk()
def view(i):
 v=g['bufferViews'][i];o=v.get('byteOffset',0);return data[o:o+v['byteLength']]
def acc(i):
 a=g['accessors'][i];v=g['bufferViews'][a['bufferView']]
 t=np.dtype({5121:'u1',5123:'<u2',5125:'<u4',5126:'<f4'}[a['componentType']])
 k={'SCALAR':1,'VEC2':2,'VEC3':3,'VEC4':4,'MAT4':16}[a['type']]
 return np.ndarray((a['count'],k),t,data,v.get('byteOffset',0)+a.get('byteOffset',0),(v.get('byteStride',k*t.itemsize),t.itemsize))
skin=g['skins'][0];ib=acc(skin['inverseBindMatrices']).reshape(-1,4,4).transpose(0,2,1)
assert len(skin["joints"])==81 and len(g["meshes"])==4 and len(g["animations"])==5
out=open('visual17.bin','wb')
def put(*n):out.write(struct.pack('<'+'I'*len(n),*n))
def floats(a):out.write(np.asarray(a,'<f4').tobytes())
def sample(a):
 nodes=g['nodes'];nc=len(nodes)
 end=max(acc(sm['input'])[-1,0] for sm in a['samplers'])
 nt=round(60*float(end))+1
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
 visit(0,np.eye(4))
 print(a['name'],nt,'camera',mats[0,25,:3,3])
 return (mats[:,skin['joints']]@ib)[:,:,:3]
put(len(skin['joints']))
for a in g['animations']:
 pose=sample(a);put(len(pose));floats(pose)
 if 'Idle' in a['name']:idle=pose[0]
for m in g['meshes']:
 p=m['primitives'][0];v={k:acc(i) for k,i in p['attributes'].items()};idx=acc(p['indices'])
 pos=v['POSITION'];weights=v['WEIGHTS_0'];joints=v['JOINTS_0']
 assert len(pos)<=8193 and idx.max()<len(pos) and joints.max()<81 and np.allclose(weights.sum(axis=1),1,atol=.001)
 tr=(idle[joints]*weights[:,:,None,None]).sum(axis=1)
 xyz=(tr[:,:,:3]@pos[:,:,None])[:,:,0]+tr[:,:,3]
 print(m['name'],xyz.min(0),xyz.max(0),xyz.mean(0),tr[0])
 put(len(pos),len(idx));floats(np.hstack([pos,v['NORMAL'],v['TEXCOORD_0'],weights,joints]));out.write(idx.astype('<u4').tobytes())
ims=[Image.open(io.BytesIO(view(i['bufferView']))) for i in g['images']]
for i,im in enumerate(ims):print(i,im.size,im.mode,im.getextrema())
for i in [0,1,2,4,5,6]:
 im=ims[i].convert('RGBA').resize((1024,1024),Image.Resampling.LANCZOS)
 if i==0:im.putalpha(ims[3].convert('L').resize(im.size))
 for n in range(10,-1,-1):
  im=im.resize((1<<n,1<<n),Image.Resampling.BOX);out.write(im.tobytes())
hdr=asset('sky.hdr','https://dl.polyhaven.org/file/ph-assets/HDRIs/hdr/1k/kloppenheim_06_puresky_1k.hdr','206c67e3a1b992282821cf06662bdd69bbb4915c1c4444a66338a40d6a7d4e34')
while not hdr.readline().startswith(b'-Y '):
 if hdr.tell()>=512:raise ValueError("Invalid HDR")
rows=[]
for y in range(512):
 assert hdr.read(4)==b'\x02\x02\x04\x00'
 line=bytearray()
 while len(line)<4096:
  n=hdr.read(1)[0]
  if n>128:line+=hdr.read(1)*(n-128)
  else:line+=hdr.read(n)
 rows.append(np.frombuffer(line,np.uint8).reshape(4,1024).T)
a=np.stack(rows).astype(float);rgb=np.ldexp(a[:,:,:3]+.5,a[:,:,3:].astype(int)-136)
y,x=np.unravel_index(rgb[:,:,0].argmax(),rgb.shape[:2])
print('sky',x,y,rgb[y,x],np.percentile(rgb[:235],[5,50,95]))
rgb=np.roll(rgb,512-x,axis=1)
rgb/=np.median(rgb[:235])
for i in range(10):
 floats(rgb)
 if len(rgb)>1:rgb=rgb.reshape(len(rgb)//2,2,len(rgb),2,3).mean(axis=(1,3))
floats(rgb.mean(axis=(0,1)))
out.close()
