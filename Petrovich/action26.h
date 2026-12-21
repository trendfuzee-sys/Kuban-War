#include "trip27.h"
static void districtRules26(float dt){
 if(!G25.live)return;
 if(s.chapter==7&&s.found&&s.stage<2&&!s.run.lost){
  s.run.strain=cap(s.run.strain+dt*(s.run.slide>0?2.4:key[16]&&key['W']?.49:-.58),0,1);
  if(s.run.strain>=1){
   s.run.lost=1;queue20(field20[32],ENV20,.89,.73,0);
   say(L"Стекло побилось. На талон хватит, но премии уже не будет.");
  }
 }
 if(below22()&&s.stage==1){
  s.run.strain=cap(s.run.strain+(torch?-.24:.13)*dt,0,1);
  if(s.run.strain>=1){
   s.run.strain=0;pack(2,s.x+8,axis22(s.x+8),1,SPRINTER);
   say(L"Богдан. Не гаси фонарь, они подбираются в темноте!");
  }
 }
}
static int actions26(float dt){
 __typeof__(s.run) *r=&s.run;
 if(r->fin>0){
  Unit *u=UTS+r->enemy;float a=angle(u->x-s.x,u->y-s.y);
  s.yaw+=angle(cs(a-s.yaw),sn(a-s.yaw))*blend(0,1,19,dt);float old=1.68-r->fin;r->fin=cap(r->fin-dt,0,1.68);float t=1.68-r->fin;
  static const float strikes[]={.24,.63,1.07,1.44};
  float swing=0;
  for(int j=0;j<4;j++){
   float c=strikes[j],q=cap(1-ab(t-c)/.19,0,1);
   swing+=q*q*(3-2*q);
   if(old<c&&t>=c){
    sound(3);kick=.07+.019*j;
    if(j==0)queue20(field20[42],BATTLE20,1,.6,0);
    else queue20(field20[39+(j&1)],BATTLE20,.68+.13*j,.48,.12*sn(j*9));
    if(j>1)spill29(r->enemy,.23,1);
    queue20(field20[j==0?33:29],BATTLE20,.81+.09*j,.8,0);
    if(!j)P27.leg[r->enemy]=1;
    if(j==1&&u->hp>0)strike(r->enemy,9999,1);
   }
  }
  if(t>.63){P27.leg[r->enemy]=0;s.fall[r->enemy]=(t-.63)*1.7;}
  float goalPitch=-.53*sn(ease33(t/.56)*3.14159)-.58*ease33((t-.56)/.36)*ease33((1.68-t)/.32);
  s.pitch=blend(s.pitch,goalPitch,24,dt);kick=blend(kick,0,16,dt);
  P27.impact=swing;BTL.punch=r->fin>0?.15:0;
  return 1;
 }
 if(tap[32]&&r->vault<=0&&!below22()&&m.air<.03){
  for(int i=0;i<100;i++)if(fence26(i)){
   Lot l=lots[i];float y=localY(l,s.x,s.y),sign=y>0?-1:1;
   if(ab(y)>1.45||ab(localX(l,s.x,s.y)-8.55)>1.99||sign*(sn(s.yaw)*l.c-cs(s.yaw)*l.t)<.5)continue;
   float x=s.x-l.t*(sign*1.35-y),b=s.y+l.c*(sign*1.35-y);
   if(solid(x,b))continue;
   r->x=s.x;r->y=s.y;r->endX=x;r->endY=b;r->vault=.61;queue20(field20[34],ENV20,.73,.6,0);break;
  }
 }
 if(r->vault>0){
  r->vault=cap(r->vault-dt,0,1);float t=1-r->vault/.61,u=ease33(t);
  s.x=r->x+u*(r->endX-r->x);s.y=r->y+u*(r->endY-r->y);
  float lift=ease33(t/.49)*(1-ease33((t-.49)/.51));
  s.z=1.62+1.16*lift;m.reach=1-u;m.vx=m.vy=s.vz=0;
  m.roll=blend(m.roll,-4.2*lift*opt[15]*.25,18,dt);
  m.pace=blend(m.pace,0,16,dt);
  if(!r->vault){m.lv=-1.42;m.duck=0;sound(28);}
  return 1;
 }
 return 0;
}
