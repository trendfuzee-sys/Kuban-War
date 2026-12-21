"""Reproduce the two builds with the same camera, assets, clock and Mesa settings."""
from pathlib import Path
import tempfile, subprocess, os, shutil, io, base64
from PIL import Image,ImageDraw,ImageFont
root=Path.cwd()
stages=['Станица','Ночная улица','Заводской канал','Причал']
capture=r'''
 init();assert(shader&&finishProgram&&depth17&&sky17);
 int zones[]={4,5,7,10};
 for(int j=0;j<4;j++){
  departure(zones[j],0);page=1;s.scene=0;hideHUD=1;G25.live=TR.full=1;G25.mask=63;
  opt[10]=3;plan();resetView();s.clock=6.125;s.z=1.64;s.yaw=.1;s.pitch=-.065;
  s.x=-7;s.y=avenue(0,s.x);
  if(j==1){
   Lot lot=lots[3];float x=lot.x-6*lot.f;
   s.x=x-8;s.y=avenue(lot.row,s.x);s.yaw=angle(10,avenue(lot.row,x)-s.y+3*lot.f);
   rain=.74;wet=.88;
  }
  if(j==2){s.x=-96;s.y=-27;s.yaw=-1.52;s.pitch=-.094;}
  if(j==3){s.x=44.6;s.y=30;s.yaw=1.32;s.pitch=-.096;rain=.12;wet=.66;}
  BTL.gun=1;s.pistol=0;s.ammo=30;change=0;notice=0;
  char name[32];sprintf(name,"scene%d.ppm",j);
  for(int n=0;n<6;n++)draw(1280,720);
  frame(name);
 }
 return 0;
}
'''
output=Image.new("RGB",(2584,4*736+88),"#0d1218")
draw=ImageDraw.Draw(output)
font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',34)
for column,version in enumerate(['3.4','3.5']):
    src=root.parent/'comparison-base'/'Petrovich' if not column else root
    with tempfile.TemporaryDirectory() as tmp:
        path=Path(tmp)
        for f in src.glob('*.h'):shutil.copy(f,path)
        for name in ('data','district30.bin'):(path/name).symlink_to(root/name)
        header=(src/'test.h').read_text().split(' init();frame("menu.ppm")')[0]
        assert 'eglMakeCurrent(d,surf' in header and header.rstrip().endswith('return 3;')
        (path/'test.h').write_text(header+capture)
        shutil.copy(src/'game.c',path)
        subprocess.run(['bash',root/'check.sh'],cwd=tmp,check=True)
        x=8+column*1288
        draw.text((x+10,20),'КУБАНЬ   /   '+version+'     •     Ультра',fill='#f0d7ab',font=font)
        for j in range(len(stages)):
            output.paste(Image.open(path/f'scene{j}.ppm'),(x,84+736*j))
output.save('KubanWar-3.5.jpg',quality=94,subsampling=0)
# Small contact sheet for build logs. Full-size screenshots ship separately.
output.thumbnail((790,940))
buf=io.BytesIO()
output.save(buf,format='JPEG',quality=75)
encoded=base64.b64encode(buf.getvalue()).decode()
for i in range(0,len(encoded),3000):print('PREVIEW35 '+encoded[i:i+3000])
