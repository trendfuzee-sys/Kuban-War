#include "terrain_draw.h"
#include "landmarks.h"
#include "boulevard.h"
#include "meadow.h"
static void ground(int id,U shade,int streets){
 surface(streets);ensure(id);glEnable(TEX);glBindTexture(TEX,11+id);glBegin(7);
 for(int i=-28;i<=35;i++)for(int j=-28;j<=28;j++){
  float x=i*16,y=j*16;if(range(x,y)>282)continue;
  color(shade,255);
  if(streets&&wet>.05){float k=1-.29*wet;glColor4ub((B)(shade>>16)*k,(B)(shade>>8)*k,(B)shade*k,255);}
  if(!streets){int n=range(x,y)<120?8:range(x,y)<180?4:2;fieldMesh(x-8,y-8,16,16,-.184,n,n);}
  else{
   if(!(j%5))tile(x,y,0,8,5.1);
   if(!(i%3)&&lane(i/3))tile(x,y,-.018,3.8,8);
  }
 }
 glEnd();surface(-1);glDisable(TEX);
}
// Trace the two sun-facing silhouette edges down onto the local terrain.
static void shade15(Lot l,int i){
 float angle=.24f+(s.chapter-4)*.076f;
 float h=(kind(i)==0?5.3f:4.15f);
 if(core15(l.x,l.y)<17700&&(kind(i)==1||kind(i)==2))
  h+=3.1*(URBAN?3+(i*7+s.chapter)%5:core15(l.x,l.y)<8500&&i%3?1+i%2:0);
 float u=-cs(angle-l.deg*.01745329f),v=-sn(angle-l.deg*.01745329f);
 float strength=(s.chapter==5||s.chapter==9?.22f:s.chapter>9?.48f:1)*cap((87-range(l.x,l.y))/20,0,1);
 glDepthMask(0);glBegin(7);
 for(int k=0;k<2;k++){
  int n=opt[10]>1?12:5;
  float dx=(k?0:12.f/n),dy=(k?10.f/n:0);
  for(int m=0;m<n;m++){
   float x=k?(u<0?-6:6):m*dx-6,y=k?m*dy-5:(v<0?-5:5);
   for(int j=0;j<4;j++)for(int t=0;t<4;t++){
    float f=(j+(t>=2))*.25f,a=x+dx*(t==1||t==2)+u*h*f,b=y+dy*(t==1||t==2)+v*h*f;
    color(0x171323,(103-35*f-68*(f==1))*strength);
    glVertex3f(l.x+a*l.c-b*l.t,l.y+a*l.t+b*l.c,.026f);
   }
  }
 }
 glEnd();glDepthMask(1);
}
static void neighborhood(){
 plan();int night=s.chapter==5||s.chapter==9;
 ground(ICE?6:CAMP?2:s.chapter==10?1:0,night?0x393e43:ICE?0xa9ada7:URBAN?0x827561:s.chapter>=10?0x515f67:0x9a8b55,0);
 terrainDetail();landmarks();
 boulevard();skyline();meadow();
 glEnable(TEX);glBindTexture(TEX,5);glDepthMask(0);glBegin(7);
 for(int j=0;j<16;j++)if(UTS[j].hp>0){color(0x130e09,205);tile(UTS[j].x,UTS[j].y,.026,1.3,.81);}
 color(0x100b06,231);
 if(s.chapter==4){tile(7,1,.026,1.5,.9);tile(12,2.86,.026,4,2.1);for(int j=0;j<3;j++)tile(10+j*1.5,-2.5,.026,1.4,.8);}
 else tile(s.chapter==11?93:7,s.chapter==11?1:-2,.026,1.3,.8);
 glEnd();glDepthMask(1);glDisable(TEX);
 if(URBAN){
  model(28,0,0,0,0);
  for(int j=-1;j<2;j+=2)for(int k=-1;k<2;k++)model(27,k*163,265*j,0,0);
 }
 for(int i=0;i<100;i++){
  Lot l=lots[i];float x=l.x,y=l.y,f=l.f,d=range(x,y),r=f>0?0:180;
  if(d>84+20*opt[10]||(d>22&&(x-s.x)*cs(s.yaw)+(y-s.y)*sn(s.yaw)<-16))continue;
  if(opt[10]&&d<87)shade15(l,i);
  glPushMatrix();glTranslatef(x,y,0);glRotatef(l.deg,0,0,1);glTranslatef(-x,-y,0);
  glBegin(7);block10(x-5.7,y-4.7,-.53,11.4,9.4,.51,0x4c4237);color(0x362b21,114);tile(x-1,y+1,-.013,7.6,6.1);
  color(0x352c21,94);tile(x-9*f,y-3*f,-.012,2.1,1.6);
  glEnd();glPopMatrix();glBegin(7);
  float edge=avenue(l.row,x)+f*(laneWidth(l.row)+.2);
  color(0x776553,145);for(int q=0;q<15;q++){
   float a=q/15.f,b=(q+1)/15.f,p=entryX(l,5)-x;
   float m=edge+(entryY(l,5)-edge)*a,n=edge+(entryY(l,5)-edge)*b;
   glVertex3f(x+p*a-1.19,m,-.071);glVertex3f(x+p*a+1.19,m,-.071);
   glVertex3f(x+p*b+1.19,n,-.071);glVertex3f(x+p*b-1.19,n,-.071);
  }
  glEnd();
  if(d<32+9*opt[10]){
   glBegin(4);
   U rng=473*i+1;
   for(int k=0;k<125+62*opt[10];k++){
    rng=rng*1664525u+1013904223u;
    float a=x+(int)(rng%2400)*.01f-12,b=y-f*(5.3f+(rng>>16)%460*.01f);
    if(ab(a-x)<1.6)continue;
    float h=.08f+.026f*(rng%10);
    color(0x483a1d,255);glVertex3f(a-.052,b-.032,-.03);glVertex3f(a+.052,b+.032,-.03);
    color(0xa58c40,255);glVertex3f(a+.09+.11*sn(s.clock*2+a+b),b-.09,h*cap(range(a,b),.21,1));
   }
   glEnd();
  }
  glEnable(TEX);glBindTexture(TEX,5);glDepthMask(0);glBegin(7);
  color(0x171420,170);tile(x-2,y+2,-.009,11,8);
  tile(x-9*f-2,y-3*f,-.009,4.8,2.4);tile(x+1,y+9,-.009,4.8,2.4);
  glEnd();glDepthMask(1);glDisable(TEX);
  glPushMatrix();glTranslatef(x,y,0);glRotatef(l.deg,0,0,1);glTranslatef(-x,-y,0);
  float core=core15(x,y);
  int floors=core<17700&&(kind(i)==1||kind(i)==2)?(URBAN?3+(i*7+s.chapter)%5:core<8500&&i%3?1+i%2:0):0;
  if(floors)tower10(x,y,floors);
  if(d<48&&i%3==1&&!kind(i)){
   // Sagging wash line and wind-blown cloth on the sheltered side.
   glBegin(7);
   for(int k=-1;k<=1;k+=2)block10(x+4*k,y+5.9*f,0,.052,.052,2.28,0x443528);
   for(int q=0;q<48;q++){
    float u=q/48.f,a=x-4+8*u,z=2.27-.64*u*(1-u),b=y+5.9*f;
    color(0x392c22,255);quad(a+.083,b,z,.085,0,.011);
    if(q%8>=6)continue;
    int j=q/8;float drop=.63+(j%3)*.125;
    color(j%3==0?0xd4c4a4:j%3==1?0x5b7978:0x9e5141,244);
    for(int k=0;k<4;k++){
     float along=a+(k==1||k==2?.167:0),swing=k<2?0:.14+.19*sn(s.clock*2.6+along*2.3+i);
     glVertex3f(along,b+f*swing,z-(k<2?0:drop)+swing*.11);
    }
   }
   glEnd();
  }
  if(!kind(i)&&core>14000&&d<58){
   glBegin(7);
   for(int k=0;k<4;k++){
    float a=x-4.9+2.55*k;
    block10(a,y+6.6*f,.01,1.9,1.6,.098,0x553623);
    if(d<32)for(int j=0;j<5;j++)block10(a+.15+j*.34,y+6.6*f,.11,.15,1.5,.1+.08*sn(i+j),0x546131);
   }
   glEnd();
  }
  if(s.chapter==4&&d<61&&i%3)for(int j=0;j<3;j++)model(47,x+(j-1)*6,y+f*10,0,i*21+j*30);
  if(s.chapter==8&&d<80&&i%2)for(int j=0;j<4;j++)model(49,x-9+j*4,y+10*f,0,i*31+j*61);
  int style=mixBits(i*1543+s.chapter)%5;
  model((style?75+4*(style-1):43)+kind(i),x,y,0,r);
  if(!floors){
  if((s.chapter==4&&i==50)||(s.chapter==5&&i==31)||(s.chapter==8&&i==68))model(62,x,y,0,r);
  else if((s.chapter>=9||s.chapter==6)&&i%4==0)model(63,x,y,0,r);
  else if(!URBAN&&kind(i)&&((i+s.chapter)%3==0||s.chapter==10))model(64,x,y,.43,r);
  }
  if(s.chapter==7&&i%9==0)model(61,x,y,4.7,r);
  if(d<32){
   glBegin(7);
   block10(x-3.98,y+1.6*f,.02,1.12,.91,.08,0x684d34);
   block10(x-3.98,y+1.6*f,.1,1.12,.91,.51,0x392d25);
   block10(x-4,y+1.6*f,.61,1.17,.95,.085,0x9b7750);
   block10(x-3.62,y+1.83*f,.7,.32,.32,.43,0x64786b);
   block10(x+3.46,y-.27,.02,.56,1.51,1.92,0x4c3730);
   for(int j=0;j<4;j++)block10(x+3.4,y-.25,j*.45+.09,.08,1.46,.375,0x825c40);
   glEnd();
   if(occupied(i)){
    step11=s.clock*1.6f+i;
    model(58,x-2.37,y+1.27*f,.03,r-42+6*sn(s.clock*1.8+i));
   }
   if((s.used[i]&32)==0){
    glBegin(7);
    block10(x-.03,y-.03,2.95,.06,.06,.53,0x443928);
    block10(x-.18,y-.18,2.89,.36,.36,.12,0xffdfa1);glEnd();
   }
  }
  if(d<55||hinge14[i]<.1){
   glPushMatrix();glTranslatef(x-1.2,y-4.9*f,0);
   glRotatef(hinge14[i]*-96*f,0,0,1);glTranslatef(-x+1.2,-y+4.9*f,0);
   glBegin(7);color(0x432d24,255);quad(x,y-4.9*f,1.25,1.2,0,1.25);
   color(0x715548,255);for(int k=-3;k<=3;k++)quad(x+k*.33,y-4.915*f,1.25,.154,0,1.2);
   color(0xe4be76,255);quad(x+.87,y-4.935*f,1,.14,0,.045);glEnd();glPopMatrix();
  }
  if(d<18&&!(s.used[i]&32)){
   glDepthMask(0);glEnable(TEX);glBindTexture(TEX,5);glBlendFunc(770,1);glBegin(7);
   color(0xffbf77,120);tile(x,y,.069,4.7,4.2);quad(x,y,2.77,.8*sn(s.yaw),-.8*cs(s.yaw),.66);
   glEnd();glBlendFunc(770,771);glDisable(TEX);glDepthMask(1);
  }
  if(!(s.used[i]&2)&&d<22)model(5,x,y,0,r);
  if(beacon(i)&&d<85)model(32,x+2.7,y+2*f,0,r);
  glPopMatrix();
  model(d<62?(i%3?59:67):47,x-9*f,y-3*f,0,i*71);
  model(d<65?67:48,x+3,y+9,0,i*37);
  if(d>85)continue;
  if(l.wire>=0){
   float a=x-6*f,b=lots[l.wire].x-6*f,h=avenue(l.row,a)+6*f,k=avenue(l.row,b)+6*f;
   for(int l=0;l<2;l++){
    glBegin(3);color(0x2c2523,181);
    for(int q=0;q<=24;q++){
     float u=q/24.f;
     glVertex3f(a+(b-a)*u,h+(k-h)*u,6.73-.32*l-(.85+.22*l)*4*u*(1-u));
    }glEnd();
   }
  }
  model(52,x-6*f,avenue(l.row,x-6*f)+6*f,0,-90*f);
  model(49,x+4,y-6*f,0,i*11);
  model(49,x-7,y+6*f,0,i*87);
  float a=yardX(i),b=yardY(i);int type=amenity(i);
  model(type==2?42:50+type,a,b,0,r);
  if(type==1&&d<55){glEnable(TEX);glDepthMask(0);smoke(s.yaw,a,b,.12,gameTime+i,.45);glDepthMask(1);glDisable(TEX);}
 }
}
