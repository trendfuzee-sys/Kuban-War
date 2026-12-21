import struct,shutil,wave
from pathlib import Path
src=Path('base').read_bytes()
with open('data','wb') as out:
 out.write(src[:56392440]);out.write(Path('Petrovich06/jeep.bin').read_bytes());out.write(src[56392440:])
 for i in [0,1,2,6,9,26,27,28,29,30,31,42]:
  p=Path(f'Textures/{i}.bin')
  assert p.stat().st_size==67108863
  with p.open('rb') as f:shutil.copyfileobj(f,out)
 for i in range(8):
  p=Path(f'Music/{i}.wav')
  with wave.open(str(p)) as w:assert (w.getnchannels(),w.getframerate(),w.getnframes())==(2,48000,8640000)
  out.write(struct.pack('<I',p.stat().st_size))
  with p.open('rb') as f:shutil.copyfileobj(f,out)
 for i in ['home0','home1','home2','home3','tree','pine','bush','well','firepit','pole']:
  p=Path(i+'.bin').read_bytes()
  assert len(p)==4+24*struct.unpack_from('I',p)[0]
  out.write(p)
 out.write(Path('interface.bin').read_bytes())
 out.write(Path('weather.bin').read_bytes())
 out.write(Path('atelier.bin').read_bytes())
 for v in range(4,20):
  out.write(Path(f'home{v}.bin').read_bytes())
 out.write(Path('visual17.bin').read_bytes())
 with open('assets18.bin','rb') as f:shutil.copyfileobj(f,out)
 with open('actors20.bin','rb') as f:shutil.copyfileobj(f,out)
 with open('locations22.bin','rb') as f:shutil.copyfileobj(f,out)
 with open('village23.bin','rb') as f:shutil.copyfileobj(f,out)
 with open('arsenal25.bin','rb') as f:shutil.copyfileobj(f,out)
 with open('extras26.bin','rb') as f:shutil.copyfileobj(f,out)
 with open('quest27.bin','rb') as f:shutil.copyfileobj(f,out)
 with open('route29.bin','rb') as f:shutil.copyfileobj(f,out)
 out.write(Path('sound20.bin').read_bytes())
