"""Static glTF import. Keep source UVs, PBR channels and indexed groups."""
import numpy as np,struct,json,io,hashlib,subprocess,concurrent.futures
from pathlib import Path
from PIL import Image
from scipy.spatial.transform import Rotation
root=Path('v18');root.mkdir(exist_ok=True)
def fetch(item):
 name,(url,sha)=item
 p=root/name
 if not p.exists():subprocess.run(['curl','-fsSL','--retry','3','--max-time','130',url,'-o',str(p)],check=True)
 if hashlib.sha256(p.read_bytes()).hexdigest()!=sha:raise ValueError(name)
if Path('sources18.json').exists():
 with concurrent.futures.ThreadPoolExecutor(5) as pool:list(pool.map(fetch,json.load(open('sources18.json')).items()))
def load(k):
 global g,buf
 if (root/(k+'.glb')).exists():
  f=(root/(k+'.glb')).open('rb');f.seek(12)
  def chunk():
   n,t=struct.unpack('<II',f.read(8));return f.read(n)
  g=json.loads(chunk());buf=chunk()
 else:
  g=json.load(open(root/(k+'.gltf')));buf=(root/g['buffers'][0]['uri']).read_bytes()
def acc(i):
 a=g['accessors'][i];v=g['bufferViews'][a['bufferView']]
 t=np.dtype({5121:'u1',5123:'<u2',5125:'<u4',5126:'<f4'}[a['componentType']])
 k={'SCALAR':1,'VEC2':2,'VEC3':3,'VEC4':4,'MAT4':16}[a['type']]
 return np.ndarray((a['count'],k),t,buf,v.get('byteOffset',0)+a.get('byteOffset',0),(v.get('byteStride',k*t.itemsize),t.itemsize))
def geometry(k):
 load(k);parts=[]
 def visit(i,parent):
  n=g['nodes'][i];m=np.eye(4)
  if 'matrix' in n:m=np.reshape(n['matrix'],(4,4)).T
  else:
   m[:3,3]=n.get('translation',[0]*3)
   m[:3,:3]=Rotation.from_quat(n.get('rotation',[0,0,0,1])).as_matrix()*n.get('scale',[1]*3)
  m=parent@m
  if 'mesh' in n:
   for p in g['meshes'][n['mesh']]['primitives']:
    if p.get('mode',4)!=4 or (k=='786308' and p['material']==0):continue
    v=p['attributes'];pos=acc(v['POSITION']);nor=acc(v['NORMAL'])
    xyz=pos@m[:3,:3].T+m[:3,3];norm=nor@np.linalg.inv(m[:3,:3]);norm/=np.maximum(1e-8,np.linalg.norm(norm,axis=1)[:,None])
    tex=acc(v['TEXCOORD_0']) if 'TEXCOORD_0'in v else np.zeros((len(pos),2))
    parts.append((p['material'],np.hstack([xyz,norm,tex]),acc(p['indices']).flatten()))
  for j in n.get('children',[]):visit(j,m)
 nodes=g['scenes'][g.get('scene',0)]['nodes']
 if k=='old_military_crate':nodes=[i for i in nodes if g['nodes'][i]['name'].endswith('_a')]
 if k=='metal_trash_can':nodes=[i for i in nodes if 'rust' in g['nodes'][i]['name']]
 if k in ['grass_medium_01','nettle_plant']:nodes=nodes[1:2]
 for i in nodes:visit(i,np.eye(4))
 return parts
models=['70c869','ddfd0b','e86a62','786308','barrel_03','old_military_crate','concrete_road_barrier','old_tyre','trashbag','metal_trash_can','grass_medium_01','nettle_plant','ammo_box','medical_box','portable_generator','propane_tank','vintage_radio_transceiver','vintage_suitcase']
def image(ref):
 im=g['images'][g['textures'][ref['index']]['source']]
 if 'uri' in im:return Image.open(root/Path(im['uri']).name)
 v=g['bufferViews'][im['bufferView']];o=v.get('byteOffset',0)
 return Image.open(io.BytesIO(buf[o:o+v['byteLength']]))
def write(*n):out.write(struct.pack('<'+'I'*len(n),*n))
def mip(im):
 while True:
  out.write(im.tobytes())
  if im.width==1:break
  im=im.resize((im.width//2,)*2,Image.Resampling.BOX)
def material(base,normal,arm,n,alpha=None):
 size=(n,n)
 c=base.convert('RGB').resize(size,Image.Resampling.LANCZOS)
 c.putalpha(255 if alpha is None else alpha.convert('L').resize(size))
 xy=normal.convert('RGB').resize(size).split()[:2] if normal else [Image.new('L',size,128)]*2
 rm=arm.convert('RGB').resize(size).split()[1:] if arm else [Image.new('L',size,182),Image.new('L',size,0)]
 write(n);mip(c);mip(Image.merge('RGBA',(*xy,*rm)))
def build():
 global out
 out=open('assets18.bin','wb')
 for k in ['asphalt_05','asphalt_02','brown_mud_leaves_01','grass_path_2']:
  def im(name):
   p=root/(k+'_'+name+'_2k.jpg')
   if p.exists():return Image.open(p)
  rough=im('rough')
  arm=im('arm') if not rough else Image.merge('RGB',(Image.new('L',rough.size,255),rough.convert('L'),Image.new('L',rough.size,0)))
  material(im('diff'),im('nor_gl'),arm,2048)
 for j,k in enumerate(models):
  parts=geometry(k);mats=sorted(set(i for i,v,f in parts))
  write(len(mats));print(k,len(mats))
  for i in mats:
   m=g['materials'][i];p=m['pbrMetallicRoughness']
   base=image(p['baseColorTexture'])
   glass=m.get('alphaMode')=='BLEND' or m['name']=='Glasses'
   write(int(glass))
   material(base,image(m['normalTexture']) if 'normalTexture' in m else None,image(p['metallicRoughnessTexture']) if 'metallicRoughnessTexture' in p else None,1024 if j<4 and not glass else 512,Image.open(root/(k+'_alpha.png')) if j in (10,11) else None)
  xyz=np.vstack([q[:,:3]for i,q,t in parts]);a=xyz.min(0);b=xyz.max(0);center=(a+b)*.5;center[1]=a[1]
  scale=([4.3,7.85,7.1,4.7][j]/max(b-a) if j<4 else [1,1.3,1.4,1,1,1,2.1,5.4,1.35,1.25,1.25,1,1.35,1][j-4])
  assert len(parts)<=16 and len(mats)<=8;write(len(parts))
  for i,q,t in sorted(parts,key=lambda p:p[0]):
   q[:,:3]=(q[:,:3]-center)*scale
   if j<3:q=q[:,[2,0,1,5,3,4,6,7]]
   else:
    q=q[:,[0,2,1,3,5,4,6,7]];q[:,[1,4]]*=-1
   assert len(q)<=65536 and t.max()<len(q) and len(t)%3==0 and np.isfinite(q).all()
   write(mats.index(i),len(q),len(t));out.write(q.astype('<f4').tobytes());out.write(t.astype('<u4').tobytes())
 out.close()
if __name__=='__main__':build()
