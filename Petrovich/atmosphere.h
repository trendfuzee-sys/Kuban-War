static void halo(float x,float y,float a,float b,U c,int opacity){
 glBegin(6);color(c,opacity);glVertex3f(x,y,0);
 color(c,0);for(int i=0;i<=40;i++)glVertex3f(x+a*cs(i*.15707963),y+b*sn(i*.15707963),0);glEnd();
}
static void sky09(float yaw,float pitch,float lens,int night,int mist){
 float t=page?s.clock:gameTime;
 float hz=360+cap(sn(pitch)/cs(pitch),-1.6,1.6)*lens;
 float elev=.185f+.10*sn(.008*t+.18*s.chapter),az=.24+.0007*t;
 U zen=night?0x040c1f:mist?0x162839:0x1b425f,mid=night?0x192947:mist?0x49637a:0xb58078,low=night?0x9a6570:mist?0x98afb4:0xffcc83;
 if(!page){zen=0x07121d;mid=0x36505d;low=0xf5bd84;}
 rect(0,0,1280,720,zen,255);
 glBegin(7);
 for(int j=0;j<2;j++){
  float y=hz-(j?196:590),z=hz-(j?-38:196);
  color(j?mid:zen,255);glVertex3f(0,y,0);glVertex3f(1280,y,0);
  color(j?low:mid,255);glVertex3f(1280,z,0);glVertex3f(0,z,0);
 }glEnd();
 if(hz<682)rect(0,hz+38,1280,682-hz,low,255);
 if(night)for(int j=0;j<480;j++){
  float x=phase06(20+j*.61803f+yaw*.29f-(int)(yaw*.29f))*1280;
  float y=hz-86-phase06(j*.13487f)*1190;
  rect(x,y,1+j%2,1+j%2,0xdbf8ff,125+65*sn(j*41+t));
 }
 float delta=yaw-az,cx=640+sn(delta)*lens/(.1+ab(cs(delta))),cy=hz-elev*lens;
 if(cs(delta)>.5){
  U light=night?0xc0eaff:0xffdf8d;
  halo(cx,cy,450,295,light,night?65:165);halo(cx,cy,128,100,light,164);
  glBegin(6);color(night?0xc5deed:0xfffbe0,255);glVertex3f(cx,cy,0);
  for(int j=0;j<=32;j++)glVertex3f(cx+18*sn(.19635*j),cy+18*cs(.19635*j),0);glEnd();
 }
 glEnable(TEX);
 for(int j=0;j<3;j++){
  glBindTexture(TEX,82+j%2);glBegin(7);
  float u=yaw*.28+t*(.002+j*.0017),v=j*.32+pitch*.24;
  color(j==0?(night?0x486080:mist?0x8baabc:0xffd5a5):(night?0x101b31:mist?0x354754:0x4b5061),j==0?130:100);
  glTexCoord2f(u,v);glVertex3f(0,hz-1060,0);glTexCoord2f(u+.62,v);glVertex3f(1280,hz-1060,0);
  color(j==0?low:mid,35);glTexCoord2f(u+.62,v+1.55);glVertex3f(1280,hz+30,0);glTexCoord2f(u,v+1.55);glVertex3f(0,hz+30,0);glEnd();
 }
 glDisable(TEX);
 if(cs(delta)>.5&&!night)halo(cx,cy,160,63,0xffd989,92);
}
static void climate(float yaw){
 int n=opt[10]+1;
 float t=s.clock;
 glDepthMask(0);
 if(!m.inside&&rain>.03){
  glBegin(1);color(0xc3eeff,85*rain);
  for(int i=0;i<240*n;i++){
   float z=9*(1-phase06(i*.647+t*1.78)),a=s.x+sn(29*i)*10-.16*z,b=s.y+cs(13*i)*10;
   glVertex3f(a,b,z);glVertex3f(a+.07,b,z-.41);
  }glEnd();
 }
 if(!m.inside&&rain<.4f){
  glBegin(4);
  for(int i=0;i<35*n;i++){
   float x=s.x+16*sn(i*93+.13*t),y=s.y+14*cs(17*i+.06*t),z=2.3+2.2*sn(t*.57+i*16);
   color(0xffcc7d,87);glVertex3f(x,y,z);glVertex3f(x+.027,y+.015,z+.056);glVertex3f(x-.017,y+.041,z);
  }glEnd();
 }
 glEnable(TEX);glBindTexture(TEX,5);glBlendFunc(770,1);glBegin(7);
 for(int i=0;i<100;i++){
  Lot l=lots[i];float a=l.x-6*l.f,b=avenue(i/20-2,a)+6*l.f;
  if(range(a,b)>74)continue;
  float g=.95+.05*sn(t*4+i);
  color(0xffb453,100*g);quad(a,b-2*l.f,6.8,sn(yaw)*1.23,-cs(yaw)*1.23,1.24);
  color(0xffbc66,57*g);tile(a,b-2*l.f,.035,5,4);
  if(wet>.06){color(0xffc399,105*wet);tile(a,b-2*l.f,.041,.65,3.8);}
  if(amenity(i)==1){color(0xff7c23,106+35*sn(t*14+i));tile(yardX(i),yardY(i),.022,3.4,3.3);}
 }
 glEnd();glBlendFunc(770,771);glDisable(TEX);glDepthMask(1);
}
static void temporal(int w,int h){
 static int oldw,oldh;static float oldyaw;
 if(!opt[20]||page!=1||key[9]||key['I']){oldw=0;return;}
 glEnable(TEX);glBindTexture(TEX,85);
 if(w==oldw&&h==oldh){
  color(WHITE,cap(ab(s.yaw-oldyaw)*640,0,55));glBegin(7);
  glTexCoord2f(0,1);glVertex3f(0,0,0);glTexCoord2f(1,1);glVertex3f(1280,0,0);
  glTexCoord2f(1,0);glVertex3f(1280,720,0);glTexCoord2f(0,0);glVertex3f(0,720,0);glEnd();
 }
 glTexParameteri(TEX,10241,9729);glTexParameteri(TEX,10240,9729);
 glCopyTexImage2D(TEX,0,6407,ox,oy,w,h,0);
 glDisable(TEX);oldw=w;oldh=h;oldyaw=s.yaw;
}

static void finishImage(int w,int h){
 if(!finishProgram||opt[10]<2||w<1||h<1)return;
 glEnable(TEX);glBindTexture(TEX,91);
 glTexParameteri(TEX,10241,9729);glTexParameteri(TEX,10240,9729);
 glTexParameteri(TEX,10242,33071);glTexParameteri(TEX,10243,33071);
 glCopyTexImage2D(TEX,0,6407,ox,oy,w,h,0);
 activate(finishProgram);set4(uPixel,1.f/w,1.f/h,0,0);
 glBegin(7);
 glTexCoord2f(0,1);glVertex3f(0,0,0);glTexCoord2f(1,1);glVertex3f(1280,0,0);
 glTexCoord2f(1,0);glVertex3f(1280,720,0);glTexCoord2f(0,0);glVertex3f(0,720,0);glEnd();
 activate(0);glDisable(TEX);
}
