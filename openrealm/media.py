from pathlib import Path
import subprocess as sp,sys,json,hashlib,struct
from PIL import Image,ImageOps
home=Path(sys.argv[1]) if len(sys.argv)>1 else Path('assets')
if len(sys.argv)==1:
 for f in ['files.pack','manifest.json']:
  sp.run(['curl','-fsSL','https://github.com/trendfuzee-sys/Kuban-War/releases/download/v1.5.7/'+f,'-o',f],check=True)
 with open('files.pack','rb') as pack:
  assert hashlib.file_digest(pack,'sha256').hexdigest()=='d8f1618882dfa33ddd78f10d9f9990fd149a5d8b45f13c74633bbff4b8b2551d'
  for d in json.load(open('manifest.json'))['files']:
   path=d['path']
   if not path.startswith('resources/app/game/'):continue
   if not ('/unit_' in path or '/worker/' in path or '/hero/' in path or '/undead/' in path or path.endswith('hero.png.png')):continue
   dest=home/path[19:]
   assert dest.resolve().is_relative_to(home.resolve())
   pack.seek(d['offset']);b=pack.read(d['size'])
   assert hashlib.sha256(b).hexdigest()==d['sha256']
   dest.parent.mkdir(parents=True,exist_ok=True);dest.write_bytes(b)
def portrait(img,name,menu=False):
 p=Image.new('RGB',img.size,(22,45,61));p.paste(img,mask=img.getchannel('A'))
 if menu:ImageOps.fit(p,(88,88)).save('port2/'+f+'.bmp')
 p=ImageOps.fit(p,(64,64)).quantize(256)
 pal=p.getpalette();pal+= [0]*(768-len(pal))
 colors=b''.join(bytes([b,g,r,255]) for r,g,b in zip(*[iter(pal)]*3))
 Path(name+'.blp').write_bytes(b'BLP1'+struct.pack('<38I',1,0,64,64,5,0,1180,*[0]*15,4096,*[0]*15)+colors+p.tobytes())
for i,f in enumerate(['kaz','nov','mon','bog','undead'],11):
 img=Image.open(home/'img'/('dlc/undead/eston.webp' if i==15 else f+'/hero.png.png')).convert('RGBA')
 portrait(img,f,True)
 if i!=15:
  for k in range(1,dict(kaz=3,mon=4,bog=3,nov=2)[f]+1):
   portrait(Image.open(home/'img'/f/('unit_'+str(k)+'.png')).convert('RGBA'),f+str(k))
 for j,k in enumerate(['select_1','order_1','ability1_1','ability2_1','death_1','select_2','order_2']):
  path=next((home/'snd'/f/'hero').glob(k+'.*')) if i!=15 else next((home/'snd'/f).glob(['pirate/spawn','boatswain/attack','risen/spawn','archer/attack','pirate/death','herald/spawn','drowned/attack'][j]+'_*'))
  sp.run(['ffmpeg','-loglevel','error','-y','-i',str(path),'-ar','22050','-ac','1','-c:a','pcm_s16le',f+str(j)+'.wav'],check=True)

for j,k in enumerate(['select_1','order_1','death_1'],7):
 sp.run(['ffmpeg','-loglevel','error','-y','-i',str(home/'snd'/'kaz'/'worker'/(k+'.wav')),'-ar','22050','-ac','1','-c:a','pcm_s16le','kaz'+str(j)+'.wav'],check=True)
