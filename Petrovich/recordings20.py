"""Pack attributed and public domain recordings. See Audio20.md for source credits."""
import ctypes as c, hashlib, subprocess, zipfile, struct
from pathlib import Path
import numpy as np
from scipy.signal import resample_poly
from math import gcd
root=Path('sfx20')
root.mkdir(exist_ok=True)
def get(name,url,sha):
 p=root/name
 if not p.exists():subprocess.run(['curl','-fsSL','--retry','4',url,'-o',p],check=True)
 assert hashlib.sha256(p.read_bytes()).hexdigest()==sha,name
 return p
bank=get('pinned','https://codeload.github.com/luanti-org/minetest_game/zip/9e895af6e9feb98332fa1a778001442f5669bc20','aaeddbcc896bd9ac13cd6e6d10afb0c572a865ee1612318536e5272bef22b274')
src=get('stb_vorbis.c','https://raw.githubusercontent.com/nothings/stb/f0569113c93ad095470c54bf34a17b36646bbbb5/stb_vorbis.c','4c7cb2ff1f7011e9d67950446b7eb9ca044f2e464d76bfbb0b84dd2e23e65636')
subprocess.run(['gcc','-O2','-fPIC','-shared',src,'-o',root/'read.so','-lm'],check=True)
lib=c.CDLL(str(root/'read.so'))
names=['env_sounds_water.1','env_sounds_water.2','default_furnace_active','tnt_explode','tnt_ignite','default_dug_metal.1','default_dug_metal.2','doors_fencegate_open','doors_glass_door_close']
for kind in ['sand_footstep','snow_footstep','metal_footstep','gravel_dug','dig_choppy']:
 names+=['default_'+kind+'.'+str(i) for i in [1,2,3]]
with zipfile.ZipFile(bank) as z,open('sound20.bin','wb') as out:
 for i,n in enumerate(names):
  buf=z.read(next(x for x in z.namelist() if x.endswith('/sounds/'+n+'.ogg')))
  ptr=c.POINTER(c.c_short)()
  ch,hz=c.c_int(),c.c_int()
  size=lib.stb_vorbis_decode_memory(buf,len(buf),c.byref(ch),c.byref(hz),c.byref(ptr))
  assert size>0
  a=np.ctypeslib.as_array(ptr,(size*ch.value,)).reshape(size,-1).mean(1)
  c.CDLL(None).free(ptr)
  g=gcd(48000,hz.value)
  a=resample_poly(a,48000//g,hz.value//g)
  if i<3:
   k=min(12000,len(a)//4);w=np.linspace(0,1,k)
   a[-k:]=a[-k:]*(1-w)+a[:k]*w;a=a[k:]
  else:
   a=a[max(0,np.argmax(abs(a)>.035*abs(a).max())-140):]
   k=min(400,len(a)//4);a[-k:]*=np.linspace(1,0,k)
  a*=min(27000/abs(a).max(),4800/np.sqrt(np.mean(a*a)))
  out.write(struct.pack('<I',len(a)));out.write(a.astype('<i2').tobytes())
  print(n,len(a))

# The ordering is shared with mixer20.h. All sources are pinned and checked.
import json
from scipy.io import wavfile
root=Path('s23');root.mkdir(exist_ok=True)
manifest=json.loads(Path('audio23.json').read_text())
with open('sound20.bin','ab') as out:
 for n in ['medium.ogg','shot.ogg','click_001.wav','select_002.wav','confirmation_001.wav','Dull_thud.ogg','Thunder.ogg']:
  p=get(n,*manifest[n])
  if n.endswith('wav'):
   rate,samples=wavfile.read(p);a=samples.astype(float)
   if a.ndim==2:a=a.mean(1)
  else:
   buf=p.read_bytes();ptr=c.POINTER(c.c_short)()
   if not buf[28:35]==b"\x01vorbis":
    pages=[];off=0;serial=None
    while off<len(buf):
     assert buf[off:off+4]==b"OggS"
     start=off+27+buf[off+26];end=start+sum(buf[off+27:start]);stream=buf[off+14:off+18]
     if buf[start:start+7]==b"\x01vorbis":serial=stream
     if stream==serial:pages.append(buf[off:end])
     off=end
    buf=b"".join(pages)
   size=lib.stb_vorbis_decode_memory(buf,len(buf),c.byref(ch),c.byref(hz),c.byref(ptr))
   assert size>0
   a=np.ctypeslib.as_array(ptr,(size*ch.value,)).reshape(size,-1).mean(1);rate=hz.value
   c.CDLL(None).free(ptr)
  g=gcd(48000,rate);a=resample_poly(a,48000//g,rate//g)
  a=a[max(0,np.argmax(abs(a)>.065*abs(a).max())-120):][:48000*(6 if n=='Thunder.ogg' else 4)]
  k=min(7200,len(a)//10);a[-k:]*=np.linspace(1,0,k)
  a*=min(26500/abs(a).max(),4900/np.sqrt(np.mean(a*a)))
  out.write(struct.pack('<I',len(a)));out.write(a.astype('<i2').tobytes());print(n,len(a))

names=['default_glass_footstep','default_break_glass.1','default_gravel_footstep.1','doors_door_open','doors_door_close','default_chest_open','doors_steel_door_open','doors_steel_door_close','default_place_node_metal.1','default_place_node_metal.2','default_chest_close','player_damage','default_dig_metal','default_break_glass.2','default_break_glass.3']
with zipfile.ZipFile(bank) as z,open('sound20.bin','ab') as out:
 for i,n in enumerate(names,31):
  buf=z.read(next(x for x in z.namelist() if x.endswith('/sounds/'+n+'.ogg')))
  ptr=c.POINTER(c.c_short)()
  ch,hz=c.c_int(),c.c_int()
  size=lib.stb_vorbis_decode_memory(buf,len(buf),c.byref(ch),c.byref(hz),c.byref(ptr))
  assert size>0
  a=np.ctypeslib.as_array(ptr,(size*ch.value,)).reshape(size,-1).mean(1)
  c.CDLL(None).free(ptr)
  g=gcd(48000,hz.value)
  a=resample_poly(a,48000//g,hz.value//g)
  if i<3:
   k=min(12000,len(a)//4);w=np.linspace(0,1,k)
   a[-k:]=a[-k:]*(1-w)+a[:k]*w;a=a[k:]
  else:
   a=a[max(0,np.argmax(abs(a)>.035*abs(a).max())-140):]
   k=min(400,len(a)//4);a[-k:]*=np.linspace(1,0,k)
  a*=min(27000/abs(a).max(),4800/np.sqrt(np.mean(a*a)))
  out.write(struct.pack('<I',len(a)));out.write(a.astype('<i2').tobytes())
  print(n,len(a))

