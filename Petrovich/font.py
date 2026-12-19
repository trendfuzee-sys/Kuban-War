from PIL import Image,ImageFont,ImageDraw
from pathlib import Path
out=bytearray()
for bold in (False,True):
 f=ImageFont.truetype('DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf',44)
 im=Image.new('L',(1024,1024))
 d=ImageDraw.Draw(im);w=[]
 for i in range(256):
  ch=bytes([i]).decode('cp1251','replace')
  w.append(round(f.getlength(ch)) if i>=32 else 0)
  if i>=32:d.text((64*(i%16)+3,64*(i//16)+48),ch,font=f,anchor="ls",fill=255)
 out.extend(w);out.extend(im.tobytes())
Path('interface.bin').write_bytes(out)
