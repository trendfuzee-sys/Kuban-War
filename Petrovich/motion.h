typedef struct {
 float slide,inspectPose,pitchLag,lastPitch,handLift,handSpeed,foot,walkCycle;
 float vx,vy,duck,air,landing,lv,pace,yaw,twist,lean,breathe,exhaust,cy,cz,roll,aim,reach,inspect,wall,rush,inside,exposure,life,stam,hurt;
 int chapter,step;
} Body;
static Body m,idle;
static float blend(float v,float target,float f,float dt){
 float t=f*dt;
 return target+(v-target)/(1+t+t*t*(.5f+t*.16667f));
}
#include "movement33.h"
static int indoors(){
 if(below22())return 1;
 for(int i=0;i<100;i++)if(ab(localX(lots[i],s.x,s.y))<5.9&&ab(localY(lots[i],s.x,s.y))<4.9)return 1;
 return 0;
}
static float rain,wet,bolt,parX,parY;
static void resetView(){
 m=idle;m.life=s.hp;m.stam=s.energy;m.yaw=s.yaw;m.lastPitch=s.pitch;for(int i=0;i<16;i++)gait33[i]=rest33;rain=wet=s.chapter>=9?.64:s.chapter==5?.34:0;bolt=0;bob=0;mReset=0;
}
static float normalLens(){
 float f=(75+5*opt[2]+5*m.rush*.25f*opt[19])*.008726646f;
 return 640*cs(f)/sn(f);
}
static void locomotion(float dt){
 float a=key['W']-key['S'],b=key['A']-key['D'],co=cs(s.yaw),si=sn(s.yaw);
 ads=key[2]&&ARMED;int crouch=key[17],sprint=key[16]&&s.energy>1&&a>0&&!ads&&!crouch;
 if(m.chapter!=s.chapter){m=idle;m.chapter=s.chapter;m.life=s.hp;m.stam=s.energy;m.yaw=s.yaw;m.lastPitch=s.pitch;m.air=cap(s.z-1.62,0,1.1);m.duck=cap((1.62-s.z)/.55,0,1);}
 s.cool[1]=cap(s.cool[1]-dt,0,3);s.cool[2]=cap(s.cool[2]-dt*(BTL.up[1]>=4&&s.cool[2]<1.09?2.36:1),0,2);
 s.run.slide=cap(s.run.slide-dt,0,1);
 if(tap['C']&&s.energy>=26-4*level25(3,2)&&!s.cool[2]&&m.air<.01&&!crouch){
  float k=16/(a&&b?1.414214:1);
  if(!a&&!b)a=1;s.run.slide=.68;queue20(field20[33],ENV20,.64,.65,0);
  m.vx=k*(a*co-b*si);m.vy=k*(a*si+b*co);s.cool[2]=1.25;s.energy-=fury20>0?8:26-4*level25(3,2);
  m.lv=-.68;sound(28);
  // Reward a dodge inside a live attack's last quarter second.
  int evade=s.road.fuse>0&&s.road.fuse<.26&&range(s.road.tx,s.road.ty)<5;
  for(int j=0;j<16;j++){
   Tactics t=BTL.ai[j];
   float w=flank19(t.role);
   if(UTS[j].hp>0&&t.role!=CALLER&&t.lock>0&&t.lock<.23&&(range(t.tx,t.ty)<(chief19(t.role)?radius19(t.role):t.role==DIVER?4.2:1.55)||
      (w&&(range(t.tx-w,t.ty)<2.45||range(t.tx+w,t.ty)<2.45))))evade=1;
  }
  if(evade){s.focus18=2.2;BTL.invul=.37;s.energy=cap(s.energy+18,0,100);s.cool[0]=0;heat=0;}

 }
 if(sprint||s.cool[2]>1.09)s.cool[1]=cap(s.cool[1],.55,3);
 float speed=(crouch?1.85:ads?2.45:sprint?7:a<0?3.7:4.3)/(a&&b?1.414214:1);
 float ax=(a*co-b*si)*speed,ay=(a*si+b*co)*speed;
 float grade=altitude(s.x+ax*.14,s.y+ay*.14)-altitude(s.x,s.y);
 float grip=cap(1-grade*.89,.64,1.15);
 ax*=grip;ay*=grip;
 float dx=s.x,dy=s.y;
 int count=(int)(dt*180)+1;float h=dt/count;
 for(int k=0;k<count;k++){
  if(s.run.slide>0){ax=ay=0;crouch=1;}
  float f=s.run.slide>0?2.45:m.air>.02?7:19-5*wet;
  m.vx=blend(m.vx,ax,f,h);m.vy=blend(m.vy,ay,f,h);
  float x=cap(s.x+m.vx*h,-192,288),y=cap(s.y+m.vy*h,-200,200);
  if(!solid(x,s.y))s.x=x;else m.vx=0;
  if(!solid(s.x,y))s.y=y;else m.vy=0;
  m.duck=blend(m.duck,s.run.slide>0?1.46:crouch?1:0,10,h);
  if(!k&&tap[32]&&m.air==0&&!crouch){s.vz=4;m.lv=-1.05;}
  s.vz-=11*h;m.air+=s.vz*h;
  if(m.air<=0){if(s.vz<-1){m.lv+=s.vz*.79f;if(s.cd<-.26)sound(28);}m.air=0;s.vz=0;}
  m.lv+=(-165*m.landing-18*m.lv)*h;m.landing+=m.lv*h;
 }
 float travel=dist(dx-s.x,dy-s.y),v=travel/dt;
 s.energy=cap(s.energy+dt*(sprint&&v>2?-17*(1-.12*level25(3,1)):11+2*TR.more[0]),0,100);
 m.aim=blend(m.aim,ads,17,dt);m.rush=blend(m.rush,sprint&&v>4,6,dt);
 m.lean=blend(m.lean,(-si*m.vx+co*m.vy)/5,9,dt);
 m.twist=blend(m.twist,cap(angle(cs(s.yaw-m.yaw),sn(s.yaw-m.yaw))/dt,-3,3),13,dt);m.yaw=s.yaw;
 m.pitchLag=blend(m.pitchLag,cap((s.pitch-m.lastPitch)/dt,-2,2),12,dt);m.lastPitch=s.pitch;
 m.slide=blend(m.slide,ease33(s.run.slide/.23),17,dt);
 m.pace=blend(m.pace,m.air>.02||s.run.slide>0?0:cap(v/4.3,0,1.35),12,dt);
 m.inside=indoors();m.exposure=blend(m.exposure,m.inside,2.4,dt);
 if(!m.air&&s.run.slide<=0){
  m.walkCycle+=travel/(crouch?1.38:sprint?2.45:2.08);m.walkCycle-=(int)m.walkCycle;
  bob+=travel*(crouch?2.75:sprint?1.66:2.08);
  int foot=(int)(bob/3.141593f);
  if(foot!=m.step){
   m.foot=cap(v/5,0,1);
   float rx=ab(s.x-48*(int)((s.x+504)/48)+480),ry=ab(s.y-80*(int)((s.y+440)/80)+400);
   if(!m.inside&&(ICE||ab(s.y-channelY())<6))queue20(field20[(ICE?12:15)+variant20++%3],MOVE20,.94,.52,0);
   else sound(19+(m.inside?4:rx<3.8||ry<5?0:2)+(foot&1));
  }m.step=foot;
 }
 if(!arena20&&tap['E'])useLot(1);
 if(tap['E']||tap['H']||tap['B']||tap['T']||tap['Y'])m.reach=1;
 if(tap['V']&&ARMED)m.inspect=1;
 m.reach=cap(m.reach-dt*2.35,0,1);m.inspect=cap(m.inspect-dt*.72,0,1);
 if(ads||key[1]||s.reload>0)m.inspect=0;
 m.inspectPose=blend(m.inspectPose,sn(3.141593*ease33(m.inspect)),21,dt);
 m.foot=blend(m.foot,0,17,dt);
 int steps=1+(int)(dt*120);float substep=dt/steps;
 for(int k=0;k<steps;k++){
  float target=cap(-m.landing*.31-.011*m.foot-.012*m.pitchLag,-.048,.052);
  m.handSpeed+=substep*(245*(target-m.handLift)-23*m.handSpeed);
  m.handLift+=m.handSpeed*substep;
 }
 m.wall=blend(m.wall,solid(s.x+.67*co,s.y+.67*si),13,dt);
 m.exhaust=blend(m.exhaust,1-s.energy*.01,2,dt);
 m.breathe+=dt*(1.9+3.4*m.exhaust);
 float p=m.pace*(1-.82*m.aim)*opt[14]*.25;
 m.cy=blend(m.cy,.021*sn(bob)*p+.034*m.duck*opt[15]*.25,24,dt);
 m.cz=blend(m.cz,-.024*cs(2*bob)*p+(.004+.012*m.exhaust)*sn(m.breathe)*opt[17]*.25+
     m.landing*opt[16]*.25-.03*sn(m.reach*3.14159)*opt[18]*.25,28,dt);
 m.roll=blend(m.roll,(cap(m.lean,-1,1)*1.32+.19*m.twist-2.6*m.slide)*opt[15]*.25+.34*sn(bob)*p+s.hurt*4*opt[18]*.25*(s.hurt>0),24,dt);
 s.z=1.62-.55*m.duck+m.air;
 m.life=blend(m.life,s.hp,9,dt);m.stam=blend(m.stam,s.energy,12,dt);
 if(below22()){rain=wet=bolt=0;return;}
 float target=s.chapter>=9?.64+.35*sn(s.clock*.08):s.chapter==5?.34+.28*sn(s.clock*.12):0;
 rain=blend(rain,target,1.2,dt);wet=blend(wet,rain,.29,dt);
 bolt=cap(bolt-dt*4,0,1);
 if(s.chapter>=9&&(int)((s.clock+6)/18)!=(int)((s.clock+6-dt)/18)){bolt=1;if(s.cd<-.5)sound(27);}
}
