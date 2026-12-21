// The route advances in metres. Only the displayed stretch of road is generated.
static int region27(float x){return (int)cap(x/1080,0,7);}
static int tunnel27(float x){return (x>=2368&&x<2992)||(x>=6608&&x<7072);}
static float bend27(float x){return 12*sn(.014*x)+6*sn(.021*x+1)+16*sn(x*.005);}
static float slope27(float x){
 return .8*sn(x*.019)+1.4*sn(x*.008)+cap(x-3180,0,1030)*.112-cap(x-4740,0,1230)*.094;
}
static float obstacle26(int j){return 118+j*138+(int)(mixBits(99+j)%55);}
static float side26(int j){return (mixBits(4+j)&1?1:-1)*(j%6==4?1.65:2.13);}
#include "traffic29.h"
static int chase27(){int j=region27(s.run.road);return s.run.drive==1&&(j==1||j==4||j==7);}
typedef struct {float lane,bank,pitch,speed,road,pull;int mode;} Ride34;
static Ride34 ride34;
static void track34(float dt){
 float v=s.run.velocity,u=s.run.road,steer=s.run.steer;
 int mode=s.run.drive;
 if(ride34.mode!=mode||ab(u-ride34.road)>3||u<ride34.road){
  ride34=(Ride34){s.run.lane,0,0,v,u,chase27(),mode};
 }
 float moving=ease33(v/12);
 ride34.pull=blend(ride34.pull,chase27(),3.4,dt);
 ride34.lane=blend(ride34.lane,s.run.lane,mode==2?22:8.5,dt);
 ride34.bank=blend(ride34.bank,moving*steer*(mode==2?-16:2.6),7.4,dt);
 float brake=cap((ride34.speed-v)/dt,-10,24);
 ride34.pitch=blend(ride34.pitch,brake*.083,7,dt);
 ride34.speed=v;ride34.road=u;
}
static void startRide27(int mode){
 ride34.mode=0;
 s.run.drive=mode;s.run.road=s.run.velocity=s.run.lane=s.run.steer=s.run.crash=0;
 s.run.gate=s.run.hits=P27.checkpoint=P27.escapes=0;P27.trip=P27.chase=0;save(0);
}
static void drive26(float dt){
 __typeof__(s.run) *r=&s.run;int bike=r->drive==2;
 int section=region27(r->road);
 s.clock+=dt;r->crash=cap(r->crash-dt,0,1);
 float vmax=bike?22:18;
 r->velocity=cap(r->velocity+dt*(key['W']?7.3:-2.1)-dt*key['S']*17,0,vmax);
 r->steer=blend(r->steer,key['A']-key['D'],8,dt);
 r->lane=cap(r->lane+dt*r->steer*(bike?.54:.43)*r->velocity,-3.45,3.45);
 r->road+=dt*r->velocity;P27.trip+=dt;flow29();
 if(tap[116])save(1);
 if(section>P27.checkpoint){P27.checkpoint=section;save(0);}
 if(chase27()){
  P27.chase=cap(P27.chase+dt*(r->velocity<13?.19:-.045),0,1);
  if(P27.chase>=1){r->hits++;P27.chase=.42;r->crash=.63;sound(0);}
 }else P27.chase=0;
 int j=r->gate;
 if(r->road>=obstacle26(j)-3){
  int missed=ab(r->lane-side26(j))<(bike?1.46:2.42);
  if(j%8==6&&r->velocity>12)missed=1;
  if(missed){
   sound(3);queue20(field20[32],ENV20,.78,.7,0);r->hits++;r->crash=.81;r->velocity*=.44;
   r->lane=clearLane29(j);
  }else{
   if(chase27()){P27.escapes++;P27.chase=cap(P27.chase-.35,0,1);sound(0);}
   queue20(field20[33],ENV20,1.4,.45,.2);
  }
  r->gate++;
 }
 track34(dt);
 if(r->road>=(bike?1010:8640)){
  r->drive=0;mReset=blockFire=1;
  if(bike){P27.bike=2;s.essence+=2;BTL.parts+=3;say(L"Фельдшер. Успели! Я к раненому. В кофре бинты, забирай.");s.kits++;}
  else{if(r->hits<12){s.essence++;BTL.parts+=2;}if(P27.escapes>=9)BTL.parts+=3;scene(3);}
  save(0);
 }
}
