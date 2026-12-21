/* Fixed-function OpenGL path. Coordinates: X along street, Y left, Z up.
   Interleaved packed mesh vertex: XYZ, UV, rgba8. */
#define WHITE 0xf6f5eb
#define GOLD 0xffb05c
#define GREEN 0xb6dfc7
#define DARK 0x07121a
static float opacity=1;static void color(U c,int a){a*=opacity;glColor4ub((B)(c>>16),(B)(c>>8),(B)c,(B)a);}
static int terrainView;
static void terrainVertex(float x,float y,float z){
 glVertex3f(x,y,z+(terrainView?altitude(x,y):0));
}
#define glVertex3f terrainVertex
#include "model15.h"
static float parking16(float x,float y){
 if(below22())return 0;
 int row=(int)((y+200)/80)-2;
 float d=ab(y-avenue(row,x)),w=laneWidth(row);
 if(link13(0,row,x)){
  if(d<=w)return 0;
  if(roadside(row,x)&&d<w+.24)return .108;
  if(URBAN&&roadside(row,x)&&d<w+2.42)return .038;
  if(d<w+1.48)return -.021;
 }
 int col=(int)((x+504)/48)-10;
 if(lane(col)&&link13(1,col,y)&&ab(x-sideStreet(col,y))<3.41)return -.009;
 return opt[10]?-.14:-.184;
}
#include "props18.h"
#include "cast23.h"
static void tile(float,float,float,float,float);
static int shell26;
static void model(int i,float x,float y,float z,float heading){
 float base=terrainView&&(x||y)?altitude(x,y):0;
 z+=base;
 if(i==42)i=53;
 if(i==30)i=91;
 int car=i==53||i==91||i==92;
 if(car&&terrainView&&range(x,y)>28){
  if(range(x,y)>78+opt[10]*14||(x-s.x)*cs(s.yaw)+(y-s.y)*sn(s.yaw)<-20)return;
 }
 float sx=0,sy=0;
 if(car&&terrainView){
  float t=heading*.017453293f,c=cs(t),q=sn(t),a=i==53?1.32:i==91?1.82:2.24,b=i==53?.74:.997;
  base=sx=sy=0;
  if(!casting){
   glDepthMask(0);glEnable(TEX);glBindTexture(TEX,5);glBegin(7);
   color(0x15121a,shadowReady?110:192);tile(x,y,parking16(x,y)+.018,a*1.63,b*1.45);
  }
  for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2){
   float X=x+j*a*c-k*b*q,Y=y+j*a*q+k*b*c;
   float ground=parking16(X,Y),h=altitude(X,Y)+ground;
   if(!casting){color(0x090909,207);tile(X,Y,ground+.016,.52,.32);}
   base+=h*.25;sx+=j*h/(4*a);sy+=k*h/(4*b);
  }
  if(!casting){glEnd();glDisable(TEX);glDepthMask(1);}
  z=base;
 }
 if(i==34)i=58;
 B *p=meshes[i];int smooth=(i>=53&&i<75)||i>=91,bytes=smooth?40:24;
 int count=cnt[i];
 if(((i>=43&&i<=46)||(i>=75&&i<91))&&(shell26||casting||range(x,y)>30+opt[10]*6))p=outside15(i,p,&count);
 glPushMatrix();glTranslatef(x,y,z);glRotatef(heading,0,0,1);
 if(car){
  glRotatef(-57.29578*angle(1,cap(sx,-.55,.55)),0,1,0);
  glRotatef(57.29578*angle(1,cap(sy,-.55,.55)),1,0,0);asset18(i==53?0:i==91?1:2);glPopMatrix();return;
 }
 if(casting){
  glEnableClientState(32884);glVertexPointer(3,5126,bytes,p);glDrawArrays(4,0,count);
  glDisableClientState(32884);glPopMatrix();return;
 }
 ensure(i);
 if(i>=47&&i<=49)glRotatef((i==49?3:.82)*sn(s.clock*1.5+x*.34+y*.13),1,0,0);
 int detailed=(i==0||i==1||i==2||i==6||i==9||(i>=26&&i<=31)||i==42);
 if(detailed)ensure(i);
 if(detailed||i<10||i==32||i==33||i>=43){
  glEnable(TEX);if(smooth)ensure(42);
  glBindTexture(TEX,smooth?53:detailed?11+i:1);
  glEnableClientState(32888);glTexCoordPointer(smooth?3:2,5126,bytes,p+12);
 }
 glEnableClientState(32884);glEnableClientState(32886);
 if(smooth){glEnableClientState(32885);glNormalPointer(5126,40,p+28);}
 glVertexPointer(3,5126,bytes,p);glColorPointer(4,5121,bytes,p+(smooth?24:20));
 if(detailed||i>=43)surface(smooth?(car?4:3):i==29||i==9?2:0);
 glDrawArrays(4,0,count);if(smooth)glDisableClientState(32885);if(detailed||i>=43)surface(-1);glDisableClientState(32884);glDisableClientState(32886);glDisableClientState(32888);glDisable(TEX);glPopMatrix();
}
static void rect(float a,float b,float w,float h,U c,int alpha){
 color(c,alpha);glBegin(7);glVertex3f(a,b,0);glVertex3f(a+w,b,0);glVertex3f(a+w,b+h,0);glVertex3f(a,b+h,0);glEnd();
}
static void label(float a,float b,float h,U c,const W *str){
 glEnable(TEX);glBindTexture(TEX,2);color(c,255);glBegin(7);
 for(;*str;str++){
  int ch=*str;
  if(ch>=1040&&ch<=1103)ch-=848;
  else if(ch==1105)ch=184;else if(ch==1025)ch=168;
  else if(ch==8212||ch==8211)ch=45;else if(ch==8230)ch=133;
  else if(ch==171||ch==187)ch=34;else if(ch>255)ch=63;
  float l=(ch%16)/16.f,t=(ch/16)/16.f,r=l+.0625f,v=t+.0625f;
  glTexCoord2f(l,t);glVertex3f(a,b,0);glTexCoord2f(r,t);glVertex3f(a+h,b,0);
  glTexCoord2f(r,v);glVertex3f(a+h,b+h,0);glTexCoord2f(l,v);glVertex3f(a,b+h,0);
  a+=h*(ch==32?.34f:.585f);
 }glEnd();glDisable(TEX);
}
static void num(float a,float b,float h,U c,int n){
 W buf[12];int i=11;buf[i]=0;if(n<0)n=0;
 do{buf[--i]='0'+n%10;n/=10;}while(n);label(a,b,h,c,buf+i);
}
static void flat(){
 glDisable(DEP);glDisable(FOG);glMatrixMode(5889);glLoadIdentity();glOrtho(0,1280,720,0,-1,1);glMatrixMode(5888);glLoadIdentity();
}
static void mark(float a,float b,float h,U c,const W *txt,float lens){
 float d=(a-s.x)*cs(s.yaw)+(b-s.y)*sn(s.yaw),side=(a-s.x)*sn(s.yaw)-(b-s.y)*cs(s.yaw),up=h+altitude(a,b)-s.z-altitude(s.x,s.y),front=d*cs(s.pitch)+up*sn(s.pitch);
 float xx=cap(640+side*lens/(front>.1?front:.1),85,1195),yy=cap(360+(d*sn(s.pitch)-up*cs(s.pitch))*lens/(front>.1?front:.1),122,555);
 if(front<=0){xx=side>0?1185:85;yy=360;}
 if(!txt){if(front>0&&(!URBAN||s.hit>0)){rect(xx-11,yy-7,22,4,DARK,255);rect(xx-10,yy-6,20,2,c,255);}return;}
 if(URBAN&&!PET&&yy<445)yy=445;
 for(int j=0;j<2;j++){
  int r=10-j*2;color(j?c:DARK,245);glBegin(2);
  glVertex3f(xx-r,yy,0);glVertex3f(xx,yy-r,0);glVertex3f(xx+r,yy,0);glVertex3f(xx,yy+r,0);glEnd();
 }
 rect(xx-2,yy-2,4,4,c,244);
 int meters=range(a,b);float nx=xx-(meters>=100?14:meters>=10?9:5);
 num(nx+1,yy-30,15,DARK,meters);num(nx,yy-31,15,WHITE,meters);
}
static void quad(float x,float y,float z,float a,float b,float h){
 glTexCoord2f(0,0);glVertex3f(x-a,y-b,z-h);glTexCoord2f(1,0);glVertex3f(x+a,y+b,z-h);
 glTexCoord2f(1,1);glVertex3f(x+a,y+b,z+h);glTexCoord2f(0,1);glVertex3f(x-a,y-b,z+h);
}
static void tile(float x,float y,float z,float a,float b){
 glTexCoord2f(0,0);glVertex3f(x-a,y-b,z);glTexCoord2f(1,0);glVertex3f(x+a,y-b,z);
 glTexCoord2f(1,1);glVertex3f(x+a,y+b,z);glTexCoord2f(0,1);glVertex3f(x-a,y+b,z);
}
static void fieldMesh(float x,float y,float width,float height,float z,int nx,int ny){
 for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
  float u=(float)i/nx,v=(float)j/ny,t=(float)(i+1)/nx,w=(float)(j+1)/ny;
  float a=x+width*u,b=x+width*t,c=y+height*v,d=y+height*w;
  glTexCoord2f(u,v);glVertex3f(a,c,z);glTexCoord2f(t,v);glVertex3f(b,c,z);
  glTexCoord2f(t,w);glVertex3f(b,d,z);glTexCoord2f(u,w);glVertex3f(a,d,z);
 }
}
static void screenTex(int id,float top,float bottom,int alpha){
 glEnable(TEX);glBindTexture(TEX,id);color(WHITE,alpha);glBegin(7);
 glTexCoord2f(0,0);glVertex3f(0,top,0);glTexCoord2f(1,0);glVertex3f(1280,top,0);
 glTexCoord2f(1,1);glVertex3f(1280,bottom,0);glTexCoord2f(0,1);glVertex3f(0,bottom,0);
 glEnd();glDisable(TEX);
}
static float phase06(float a){return a-(int)a;}
static void smoke(float ya,float x,float y,float z,float time,float factor){
 float a=sn(ya),b=-cs(ya);
 glBindTexture(TEX,3);glBegin(7);
 for(int j=25;j>=0;j--){
  float age=phase06(time*.128f+.03846*j),t=age*age*10+age*4,r=(.88+age*4.4)*factor;
  float l=.39f+.32*age+.075*cs(17*j);
  glColor4ub(198*l,183*l,173*l,cap((1-age)*190,0,167));
  quad(x+(.28*sn(21*j)+t*.29)*factor,y+(.33*cs(8*j)-.11*t)*factor,z+(t+.8)*factor,a*r,b*r,r*.9);
 }
 glEnd();
 glBlendFunc(770,1);glBindTexture(TEX,5);glBegin(7);
 float glow=(2+.21*cs(time*25)+.12*cs(time*39))*factor;
 color(0xff5609,145);quad(x,y,z+.38,a*glow,b*glow,glow);
 color(0xff640c,120);tile(x,y,.044,2.4*factor,2*factor);
 glEnd();glBindTexture(TEX,4);glBegin(7);
 for(int j=0;j<20;j++){
  float age=phase06(time*(1.12+.31*sn(j))+.153*j),size=(.34+.23*cs(j*2.2))*(1-age*.74)*factor;
  color(j%3==0?0xff880a:0xffe254,(1-age)*255);
  quad(x+(.61*sn(j*23)+.4*age)*factor,y+.5*cs(j*9)*factor,z+(age*(1.3+.44*sn(j))+.13)*factor,a*size,b*size,size*1.7);
 }
 glEnd();glBindTexture(TEX,5);glBegin(7);
 for(int i=0;i<17;i++){float u=phase06(time*.56+i*.178);
  color(0xff9f30,245*(1-u));quad(x+sn(i*31)*.72+.75*u,y+cs(19*i)*.79,z+.36+u*3.1,a*.033,b*.033,.09);}
 glEnd();glBlendFunc(770,771);
}
static void fireFX(float ya){
 glDepthMask(0);glEnable(TEX);
 if(URBAN)for(int j=0;j<5;j++)smoke(ya,fires[j][0],fires[j][1],fires[j][2],gameTime+3.1*j,1);
 if(s.chapter==5)smoke(ya,28,-6,.4,gameTime,1.3);
 for(int i=0;i<6;i++)if(blast[i]>0)smoke(ya,px(i),py(i),.18,gameTime,cap(blast[i],.1,1.3));
 glDisable(TEX);glDepthMask(1);
}
static const W *caption(int k);
#include "morning23.h"
#include "diary.h"
static void spray(float yaw){
 float t=gameTime,center=s.chapter==10?46:67;
 glEnable(TEX);glBindTexture(TEX,3);glDepthMask(0);glBegin(7);
 for(int j=0;j<20;j++){
  float u=j*.82f+t*.17f; color(0xb7d3dd,69);
  quad(center+sn(j*64)*25+sn(u)*4,(s.chapter==10?39:0)+8*sn(u*.71),1+.8*cs(u),8*sn(yaw),-8*cs(yaw),2.7);
 }
 glEnd();glDisable(TEX);
 glBegin(1);
 for(int j=0;j<470;j++){
  float a=t*(1+(j%8)*.04f),b=(j*31%97)*.26f-a*.3f,h=(j*47%71)*.14f-a*6.5f;
  b-=25*(int)(b/25);h-=10*(int)(h/10);if(h<0)h+=10;if(b<0)b+=25;
  float x=s.x+b-12,y=s.y+(j*13%79)*.31f-12;
  color(0xd5e9f1,88);glVertex3f(x,y,h);glVertex3f(x+.023,y+.019,h+.15);
 }
 glEnd();glDepthMask(1);
}
#include "actors20.h"
#include "fx12.h"
#include "detail29.h"
static int foeModel16(int i){
 int r=BTL.ai[i].role;
 return r==HOUND?54:r==SCOPE?55:r==MORTAR?56:r==BELL?57:r==REBEL?54:s.chapter>=9||r==CALLER||r==CAPTAIN?57:r==GUARD||r==GUNNER?55:56;
}
static void characters(void){
 drops29();impactFX();for(int i=0;i<16;i++){
  Unit f=UTS[i];
  if(range(f.x,f.y)<.53f)continue;
  int index=foeModel16(i);
  if(f.hp<=0){
   if(s.fall[i]<=0)continue;
   float t=cap(s.fall[i]*1.7,0,1);
   float dx=cs(f.face*.017453),dy=sn(f.face*.017453),ground=altitude(f.x,f.y);
   float slope=cap((altitude(f.x-1.42*dx,f.y-1.42*dy)-ground)*40,-24,24);
   float hit=cap((s.fall[i]-.588)*3.8,0,1),bounce=sn(hit*6.28318)*(1-hit);
   glPushMatrix();glTranslatef(f.x,f.y,ground+.02+.24*t*t+.032*bounce);glRotatef(f.face,0,0,1);glRotatef((-88+slope)*t*t+7*bounce,0,1,0);
   glRotatef(((i%5)-2)*(9*t+17*sn(t*3.14159)),0,0,1);
   glRotatef((i%2?1:-1)*(12*t+18*bounce),1,0,0);
   if(skin20(i))actor20(i);else model(index,0,0,0,0);glPopMatrix();
   glEnable(TEX);glBindTexture(TEX,8);color(s.chapter>=10&&!arena20?0x0f2542:0x4b080e,209);glBegin(7);
   float q=cap(s.fall[i]*.32,0,.84);tile(f.x-cs(f.face*.017453)*1.12,f.y-sn(f.face*.017453)*1.12,.032,q,q*.74);glEnd();glDisable(TEX);
   continue;
  }
  stride11=f.stun>0?0:1;step11=f.walk*.85;flinch11=cap(f.stun*2,0,1);
  fighter(i,index);stride11=0;flinch11=0;step11=gameTime;
  if(!PET&&f.wait>1.55&&i<16&&range(f.x,f.y)<11){
   glBegin(1);color(0xffc146,200);glVertex3f(f.x,f.y,1.35);glVertex3f(s.x+.5,s.y+.25,1.3);glEnd();
  }
 }
}
#include "district.h"
#include "atmosphere.h"
#include "scenery18.h"
#include "scenery22.h"
#include "shade16.h"
#include "viewmodel17.h"
#include "depth17.h"
static float take25(),lower34();static void props25();
static void world(int width,int height){
 int mist=s.chapter>=10,night=s.chapter==5||s.chapter==9;
 glClearColor(.01,.02,.025,1);glClear(16640);flat();
 float ya=page?s.yaw:(.22f+(opt[8]?.032f*sn(gameTime*.22f)-.061*parX:0)),pi=page?s.pitch:.027f-(opt[8]?.033*parY:0),lens=page?lensNow():670;

 glEnable(DEP);glEnable(FOG);
 float fog[]={mist?.42f:night?.11f:s.chapter==7?.72f:.76f,mist?.55f:night?.165f:.73f,mist?.63f:night?.245f:s.chapter==7?.82f:.68f,1};
 if(below22()){fog[0]=.014;fog[1]=.026;fog[2]=.04;}
 glFogfv(2918,fog);glFogi(2917,2048);glFogf(2914,below22()?.059:s.chapter==7?.014+.006*sn(s.clock*.18):mist?.0082:night?.011:URBAN?.0068:.0049);
 glMatrixMode(5889);glLoadIdentity();double w=.12*640/lens,t=w*.5625;double jx=0,jy=0;
 if(opt[10]==3&&sunPanel&&finishProgram&&page==1&&!s.run.drive&&!G25.cut&&!BTL.burst){
  jx=(frame30&1?.43:-.43)*w/width;jy=(frame30&2?.43:-.43)*t/height;
 }
 glFrustum(-w+jx,w+jx,-t+jy,t+jy,.12,450);
 glMatrixMode(5888);glLoadIdentity();glRotatef(-90,1,0,0);glRotatef(90,0,0,1);glPushMatrix();
 glRotatef(page==1?m.roll:0,1,0,0);glRotatef(pi*57.29578,0,1,0);glRotatef(-ya*57.29578,0,0,1);float shift=page==1?m.cy:0;
 if(!below22()){sky13(night,mist);if(page&&PET)ridges22(night,mist); }terrainView=page&&PET;if(terrainView)plan();glEnable(DEP);glEnable(FOG);
 glTranslatef(page?-s.x+sn(ya)*shift:opt[8]?.22*sn(gameTime*.26):0,page?-s.y-cs(ya)*shift:opt[8]?.21*parX:0,page?-s.z-altitude(s.x,s.y)-(page==1?m.cz:0):-1.6f);
 shadowPass(width,height);light30();
 if(sunPanel){activeTex(33987);glBindTexture(TEX,136);activeTex(33984);}
 if(!page){
  model(26,0,0,0,0);model(27,0,0,0,0);model(28,0,0,0,0);
  model(30,9.5,-1.1,0,32);
  glDepthMask(0);glEnable(TEX);smoke(ya,13,-6,1,gameTime,1.15);smoke(ya,9,6,1,gameTime,1);glDisable(TEX);glDepthMask(1);
 }else if(s.run.drive){terrainView=0;traffic26();}else if(below22())vault22();else if(PET){neighborhood();if(s.chapter==10)sea22();}else if(URBAN){
  model(26,0,0,0,0);model(27,0,0,0,0);model(28,0,0,0,0);
  glDepthMask(0);glEnable(TEX);glBindTexture(TEX,10);color(0x121825,163);glBegin(7);tile(55,0,.022,64,16);glEnd();glDisable(TEX);glDepthMask(1);
 }else if(ICE){
  static const float stretch[]={1.85f,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
  glPushMatrix();glMultMatrixf(stretch);model(6,0,0,0,0);glPopMatrix();
 }else model(CAMP?2:s.chapter==10?1:0,0,0,0,0);
 if(page){
  if(PET&&!below22()&&!s.run.drive){road();verge18();scenery18();roadside29();}
  else if(!PET)for(int i=0;i<6;i++)if(s.mag[i])model(3,px(i),py(i),0,0);
  if(!s.run.drive){props25();characters();}
  if(!below22()){if(mist)spray(ya);climate(ya);}
 }
 if(shadowReady){activate(shader);set4(uShadow,0,0,0,0);activate(0);}
 if(!below22()&&!s.run.drive)fireFX(ya);terrainView=0;glPopMatrix();glDisable(FOG);
 ambient17(width,height,lens,ya,pi);
 if(dawn23()&&age>3.74&&age<9.65){
  float grip=ease((age-3.74)/.71),lift=ease((age-4.45)/1.16),push=throw24(age);
  glPushMatrix();glTranslatef(push,.015+.42*push-.13*(1-grip)+.018*(1-lift),.04+.3*push+.102*(1-lift)-.09*sn(lift*3.14159)-.36*(1-grip)-.48*ease((age-9.43)/.38));
  drawHands17(0,lens);glPopMatrix();
 }
 if(page==1&&G25.cut&&take25()>.01){
  int gun=G25.cut==1?KEY25:G25.cut==2?SIDEARM:G25.cut==3?BUCK:G25.cut==4?RIFLE:G25.cut==5?PKM25:RPG25;
  float q=ease33(take25()),reach=1-ease33(take25()*1.45);
  glClear(256);glPushMatrix();
  glTranslatef((gun==RIFLE?-.064:gun==BUCK?-.052:gun==PKM25||gun==RPG25?.025:0)+.078*reach,
    (gun==SIDEARM?0:gun==KEY25?.021:.024)-.042*reach,
    (gun==KEY25?.047:gun==SIDEARM?0:-.024)-.39*reach-.48*lower34()+.074*sn(q*3.141593));
  glRotatef(-8*sn(q*3.141593),1,0,0);
  grip29=gun==KEY25||gun==SIDEARM?1:2;drawRig33(0,lens,gun);grip29=0;glPopMatrix();
 }
 if(page==1&&!s.run.drive&&!G25.cut&&(!G25.live||G25.mask)&&(!PET||ARMED)){
  glClear(256);glMatrixMode(5889);glPushMatrix();glLoadIdentity();
  double gunPlane33=.025*640/lens;glFrustum(-gunPlane33,gunPlane33,-gunPlane33*.5625,gunPlane33*.5625,.025,8);
  glMatrixMode(5888);glPushMatrix();
  float swap=change>0?cap(1-change/switchLength33,0,1):1;
  int gun=swap<.42?previous33:BTL.gun;
  float hide=ease33(swap/.42)*(1-ease33((swap-.42)/.55));
  float handle=opt[18]*.25f,look=m.inspectPose,reach=sn(3.141593*ease33(m.reach)),damp=(1-m.aim)*handle;
  float gait=cap(m.pace,0,1.3)*damp*(1-m.slide);
  float over=s.run.vault>0?sn(ease33(1-s.run.vault/.61)*3.141593):0;
  glTranslatef(-.055*hide-.02*m.slide*damp,.075*hide+.009*sn(bob+.6)*gait,
     -.62*hide+.01*cs(2*bob-.44)*gait+m.handLift*handle-.077*over);
  glRotatef(18*hide+6*over+2*m.slide*damp,0,1,0);
  glRotatef(-24*hide+1.6*sn(bob)*gait-9*m.slide*damp-17*over,1,0,0);
  glTranslatef(-.055*m.wall,damp*(.012*m.twist-m.cy*.32),-.027*m.rush-.04*m.wall-.08*reach*handle-.36*m.cz*damp);
  glRotatef(look*26*damp+4*m.lean*damp,1,0,0);glRotatef((look*31+12*m.wall)*damp,0,0,1);
  if(s.pickup19>0){
   float t=1-s.pickup19/1.28,rise=1-ease(t*2.35),turn=sn(3.141593*ease(t)),rack=sn(3.141593*cap((t-.53)*4.5,0,1));
   glTranslatef(.14*rise-.064*rack,.083*turn,-.44*rise+.075*turn+.025*rack);
   glRotatef(28*rise-6*turn,0,1,0);glRotatef((gun==BUCK?23:-17)*turn,1,0,0);
   glRotatef(-13*turn,0,0,1);
  }
  float sway=cap(heat/5,0,1);
  glTranslatef(-.44*kick-.012*sway,-.14*sideKick,-.031*shove);
  glRotatef(96*sideKick+1.5*sn(s.clock*6)*sway,1,0,0);
  glRotatef(-82*kick,0,1,0);
  float phase=s.reload>0?cap(1-s.reload/reloadTime(),0,1):0;
  if(phase>0&&gun!=SIDEARM){
   float rack=sn(3.14159*cap((phase-.56)*3.2,0,1));
   glTranslatef(-.049*rack,.03*sn(6.283*phase),.05*rack);
   glRotatef(24*sn(phase*3.14159)-9*rack,1,0,0);
   glRotatef(12*rack,0,1,0);
  }
  float dip=s.reload>0?sn(ease33(phase)*3.141593):0;
  if(gun==BUCK&&s.cd>0&&change<=0){
   float pump=sn(3.14159*ease33((.68-s.cd-.13)/.42));
   glTranslatef(-.046*pump,.009*pump,-.014*pump);
   glRotatef(3.6*pump,0,1,0);
  }
  if(!G25.pin&&gun!=KEY25&&gun!=SIDEARM&&BTL.punch<=0){
   // Share the reload pivot with both hands, including the wrist solved by IK.
   glTranslatef(.45,-.18,-.2-.22*dip);
   glRotatef((gun==BUCK?29:23)*dip,0,1,0);
   glRotatef((gun==RPG25?-16:-39)*dip,1,0,0);
   glTranslatef(-.45,.18,.2);
   glPushMatrix();
   glTranslatef(gun==RIFLE?-.064:gun==BUCK?-.052:.025,.024+.155*m.aim,-.024+.094*m.aim);

   grip29=2;drawRig33(0,lens,gun);grip29=0;glPopMatrix();
  }
  if(G25.pin||gun==KEY25||(G25.live&&BTL.punch>0)){
   float u=cap(1-BTL.punch/.32,0,1);
   float swing=s.run.fin>0?P27.impact:ease33((u-.17)/.34)*(1-ease33((u-.51)/.49));
   float backswing=s.run.fin>0?0:ease33(u/.17)*(1-ease33((u-.17)/.22));
   glRotatef(7*backswing-9*swing,1,0,0);
   float sweep=s.run.fin>0?sn((1.68-s.run.fin)*8.25)*swing:0;
   glTranslatef(.148*swing-.054*backswing,.021+.099*swing+.055*sweep,.047+.071*backswing-.048*swing);
   glTranslatef(.46,-.18,-.21);
   glRotatef(17*sweep+13*swing,0,0,1);glRotatef(37*swing-18*backswing,0,1,0);
   glTranslatef(-.46,.18,.21);
   glPushMatrix();grip29=1;drawRig33(0,lens,gun);grip29=0;glPopMatrix();
   if(G25.pin){glTranslatef(.49,-.13,-.111);glRotatef(-26*ease(G25.hold*3),1,0,0);asset18(31);}
   else{
    glTranslatef(.462,-.18,-.205);glRotatef(11,0,0,1);glRotatef(-66+32*swing,0,1,0);
    glRotatef(22,1,0,0);glRotatef(57,0,0,1);glTranslatef(.059,-.103,0);asset18(29);
   }
  }else if(gun==PKM25||gun==RPG25){
   glTranslatef(.63-.015*heat,-.17*(1-m.aim),-.174+.066*m.aim);

   if(gun==4){
    int n=lib18[33].count;if(!(gun==BTL.gun?s.ammo:*clip25(gun))&&phase<.76)lib18[33].count=n-1;
    asset18(33);lib18[33].count=n;
   }else asset18(32);
  }else if(BTL.punch>0){
   float t=sn(BTL.punch*9.81748);
   glTranslatef(.41+.21*t,-.26+.26*t,-.21+.107*t);glRotatef(85*t-42,1,0,0);glRotatef(29*t,0,1,0);model(74,0,0,0,0);
  }else if(gun==BUCK){
   float t=cap((s.cd-.43)*4,0,1);
   glTranslatef(.551-.08*t,-.158*(1-m.aim),-.192+.119*m.aim);
   glRotatef(-10*t,0,1,0);asset18(66);
  }else if(gun==SIDEARM){
   drawRig33(phase,lens,gun);
  }else{
   glTranslatef(.49-.028*m.aim-cap(s.cd,0,.125)*.35,-.153*(1-m.aim),-.202+.094*m.aim);
   asset18(43);
  }
  glPopMatrix();glMatrixMode(5889);glPopMatrix();glMatrixMode(5888);
 }
 flat();screenTex(6,0,720,126);
 if(page){rect(0,0,1280,720,0x0b2333,26*(1-m.exposure)+rain*24);
 if(m.exposure>.01)rect(0,0,1280,720,0xffdaae,18*m.exposure);
 if(bolt>0)rect(0,0,1280,720,0xbce9ff,bolt*110);
 }else{rect(0,0,1280,720,0x061526,72);halo(910,362,360,245,0x7cc9eb,41+12*sn(gameTime));}
 finishImage(width,height);if(opt[10]<3)temporal(width,height);
 if(night)rect(0,0,1280,720,0x0b1626,film19()?22:92);
 if(mist)rect(0,0,1280,720,0x102e3b,46);
 if(page==1&&BTL.burst>0){
  float x=s.pistol?flashX17:ads?640:750,y=s.pistol?flashY17:ads?385:443;
  glEnable(TEX);glBindTexture(TEX,5);glBlendFunc(770,1);glBegin(7);color(0xff9f22,225);
  glTexCoord2f(0,0);glVertex3f(x-95,y-95,0);glTexCoord2f(1,0);glVertex3f(x+95,y-95,0);
  glTexCoord2f(1,1);glVertex3f(x+95,y+95,0);glTexCoord2f(0,1);glVertex3f(x-95,y+95,0);glEnd();glBlendFunc(770,771);glDisable(TEX);
 }
}

#undef glVertex3f
