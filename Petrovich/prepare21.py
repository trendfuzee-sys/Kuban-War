"""Build the optional local music bank. Inputs are never uploaded by the builder."""
import subprocess,struct,sys,re
from pathlib import Path
tracks='trent nirvana jeff balalajka black rammstein der the crisix dragonforce doom vjacheslav'.split()
root=Path(sys.argv[1] if len(sys.argv)>1 else 'tracks21')
def encode(name):
 path=root/(name+'.mp3')
 log=subprocess.run(['ffmpeg','-hide_banner','-nostdin','-i',path,'-af','ebur128=peak=true:framelog=verbose,silencedetect=n=-53dB:d=1','-f','null','-'],capture_output=True,check=True,text=True).stderr
 loud=float(re.findall(r'I:\s+(-?[\d.]+) LUFS',log)[-1])
 peak=float(re.findall(r'Peak:\s+(-?[\d.]+) dBFS',log)[-1])
 gain=min(-19-loud,-2-peak)
 silence=re.findall(r'silence_(?:start|end): ([\d.]+)',log)
 trim='atrim=start=0'
 if len(silence)==2:
  a,b=map(float,silence)
  if a==0:trim='atrim=start='+str(max(0,b-.1))
  elif a>120:trim+=':end='+str(a+.08)
 wav=subprocess.check_output(['ffmpeg','-v','error','-nostdin','-i',path,'-vn','-af',trim+',volume=%.2fdB'%gain,'-ac','2','-ar','48000','-c:a','adpcm_ima_wav','-block_size','1024','-f','wav','-'])
 off=12
 while wav[off:off+4]!=b'data':
  n=struct.unpack_from('<I',wav,off+4)[0];off+=8+n+n%2
 pcm=wav[off+8:]
 assert len(pcm)%1024==0 and 1000<=len(pcm)//1024<=30000
 print(name,len(pcm)//1024,gain,flush=True)
 return pcm
if __name__=='__main__':
 p=Path('KubanMusic.kwm')
 with p.with_suffix('.tmp').open('wb') as f:
  f.write(b'KWM1'+bytes(48));sizes=[]
  for name in tracks:
   data=encode(name);sizes.append(len(data)//1024);f.write(data)
  f.seek(4);f.write(struct.pack('<12I',*sizes))
 p.with_suffix('.tmp').replace(p)
