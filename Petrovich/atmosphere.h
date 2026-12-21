static void halo(float x,float y,float a,float b,U c,int opacity){
 glBegin(6);color(c,opacity);glVertex3f(x,y,0);
 color(c,0);for(int i=0;i<=40;i++)glVertex3f(x+a*cs(i*.15707963),y+b*sn(i*.15707963),0);glEnd();
}
#include "sky13.h"
static void climate(float yaw){
 int n=opt[10]+1;
 float t=s.clock;
 glDepthMask(0);
 if(s.chapter==7&&!m.inside){
  glEnable(TEX);glBindTexture(TEX,5);glBegin(7);
  for(int i=0;i<250*n;i++){
   float z=10*(1-phase06(i*.647+t*.155)),a=s.x+sn(29*i)*16+(.81+1.62*sn(.18*t))*sn(t+i),b=s.y+cs(13*i)*17+.6*cs(t*2+i);
   float r=.032+.022*(i%3);
   color(0xf0faff,181);quad(a,b,z,r*sn(yaw),-r*cs(yaw),r);
  }
  glEnd();glDisable(TEX);
 }
 if(s.chapter==7&&!m.inside&&page==1&&!s.run.drive){
  float breath=phase06(t*.297);
  glEnable(TEX);glBindTexture(TEX,5);glBegin(7);
  for(int j=0;j<5;j++){
   float u=cap(breath*1.6-.055*j,0,1),v=.04+u*.16;
   color(0xdce9f3,31*sn(3.14159*u));
   quad(s.x+cs(yaw)*(.29+.45*u)-.12*u,s.y+sn(yaw)*(.29+.45*u),s.z-.146+.23*u,v*sn(yaw),-v*cs(yaw),v);
  }
  glEnd();glDisable(TEX);
 }
 if(!m.inside&&rain>.03&&s.chapter!=7){
  glBegin(1);color(0xc3eeff,85*rain);
  for(int i=0;i<240*n;i++){
   float z=9*(1-phase06(i*.647+t*1.78)),a=s.x+sn(29*i)*10-.16*z,b=s.y+cs(13*i)*10;
   glVertex3f(a,b,z);glVertex3f(a+.07,b,z-.41);
  }glEnd();
 }
 if(!m.inside&&rain>.08&&s.chapter!=7&&opt[10]>=2&&!s.run.drive){
  // World-locked droplets. The terrain vertex path adds ground height once.
  int a=(int)(s.x+1024)-1024,b=(int)(s.y+1024)-1024;
  glBegin(1);
  for(int j=-7;j<=7;j++)for(int k=-7;k<=7;k++){
   int ix=a+j,iy=b+k;U seed=mixBits((U)ix*713u+(U)iy*1777u);
   float u=phase06(2.4*t+(seed&255)*.00390625);
   if(u>.63)continue;
   float x=ix+((seed>>8)&255)*.0039,y=iy+((seed>>16)&255)*.0039;
   if(s.chapter==10&&y>31)continue;
   float r=.016+.143*u,h=.31*u*(.64-u);
   color(0xceefff,118*rain*(1-u*1.52));
   for(int i=0;i<5;i++){
    float q=i*1.256637+(seed%17);
    glVertex3f(x+cs(q)*r,y+sn(q)*r,.014+h);
    glVertex3f(x+cs(q)*r*1.25,y+sn(q)*r*1.25,.01+h*.41);
   }
  }
  glEnd();
 }
 if(s.chapter!=7&&!m.inside&&rain<.4f){
  glBegin(4);
  for(int i=0;i<35*n;i++){
   float x=s.x+16*sn(i*93+.13*t),y=s.y+14*cs(17*i+.06*t),z=2.3+2.2*sn(t*.57+i*16);
   color(0xffcc7d,87);glVertex3f(x,y,z);glVertex3f(x+.027,y+.015,z+.056);glVertex3f(x-.017,y+.041,z);
  }glEnd();
 }
 glEnable(TEX);glBindTexture(TEX,5);glBlendFunc(770,1);glBegin(7);
 for(int i=0;i<100;i++){
  Lot l=lots[i];float a=l.x-6*l.f,b=poleY(l);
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
 static int prevW,prevH,prior,history,chapter;
 static float oldX,oldY,oldYaw,oldPitch,oldAim;
 if(!finishProgram||opt[10]<2||w<1||h<1){history=0;return;}
 int taa=opt[10]==3&&sunPanel&&page==1&&!s.run.drive&&!G25.cut;
 int valid=taa&&history&&chapter==s.chapter&&prevW==w&&prevH==h;
 float vx=(oldYaw-s.yaw)*lensNow()/1280,vy=(s.pitch-oldPitch)*lensNow()/720;
 float confidence=valid?cap(.51-31*(ab(vx)+ab(vy))-range(oldX,oldY)*2-4*ab(m.aim-oldAim)-BTL.burst*8,0,.51):0;
 int target=prior==91?92:91;
 if(sunPanel){activeTex(33985);glBindTexture(TEX,prior?prior:91);activeTex(33984);}
 glEnable(TEX);glBindTexture(TEX,target);
 glTexParameteri(TEX,10241,9729);glTexParameteri(TEX,10240,9729);
 glTexParameteri(TEX,10242,33071);glTexParameteri(TEX,10243,33071);
 glCopyTexImage2D(TEX,0,6407,ox,oy,w,h,0);
 activate(finishProgram);
 set4(uHistory30,vx,vy,confidence,0);
 float dawn=page&&s.chapter==4,ice=page&&s.chapter==7,deep=page&&below22(),coast=page&&s.chapter>=10;
 float adapt=page==1&&!s.run.drive?1+.13*m.exposure-.10*m.inside:1;
 set4(uGrade30,1+.045*dawn-.045*ice-.035*deep,1+.023*coast,1-.054*dawn+.068*ice+.044*deep,adapt);
 prior=target;history=taa;chapter=s.chapter;prevW=w;prevH=h;oldX=s.x;oldY=s.y;oldYaw=s.yaw;oldPitch=s.pitch;oldAim=m.aim;
 set4(uPixel,1.f/w,1.f/h,0,0);
 glBegin(7);
 glTexCoord2f(0,1);glVertex3f(0,0,0);glTexCoord2f(1,1);glVertex3f(1280,0,0);
 glTexCoord2f(1,0);glVertex3f(1280,720,0);glTexCoord2f(0,0);glVertex3f(0,720,0);glEnd();
 activate(0);glDisable(TEX);
 if(sunPanel){activeTex(33985);glBindTexture(TEX,123);activeTex(33984);}
}
