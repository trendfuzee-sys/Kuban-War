static float obstacle26(int j){return 34+43*j;}
static float side26(int j){return j==1||j==2||j==4||j==7?-1.83:1.83;}
static void drive26(float dt){
 __typeof__(s.run) *r=&s.run;
 s.clock+=dt;r->crash=cap(r->crash-dt,0,1);
 r->velocity=cap(r->velocity+dt*(key['W']?9:-2)-dt*key['S']*21,0,24);
 r->steer=blend(r->steer,key['A']-key['D'],7,dt);
 r->lane=cap(r->lane+dt*r->steer*(2+.28*r->velocity),-3.49,3.49);
 r->road+=dt*r->velocity;
 if(r->gate<8&&r->road>=obstacle26(r->gate)-4){
  if(ab(r->lane-side26(r->gate))<2.22){
   sound(3);queue20(field20[32],ENV20,.78,.7,0);r->hits++;r->crash=.8;r->velocity=2;
   r->lane=side26(r->gate)>0?-.75:.75;
  }else queue20(field20[33],ENV20,1.4,.45,.2);
  r->gate++;
 }
 if(r->road>=370){
  r->drive=0;if(r->hits<=2){s.essence++;BTL.parts+=2;}
  say(r->hits<=2?L"Дед. Ни одной склянки не разбил! Забирай запчасти.":L"Дед. Живы все? Тогда выходим. Дальше мост пешком.");
  s.pickup19=0;mReset=blockFire=1;scene(3);save(0);
 }
}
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
  s.yaw=a;r->fin-=dt;float t=cap(1-r->fin/.64,0,1);
  s.pitch=-.31*sn(t*3.14159);BTL.punch=.32*(1-t);
  if(r->fin<=.32&&r->fin+dt>.32&&u->hp>0){strike(r->enemy,9999,1);sound(3);kick=.14;}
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
  r->vault=cap(r->vault-dt,0,1);float t=1-r->vault/.61,u=t*t*(3-2*t);
  s.x=r->x+u*(r->endX-r->x);s.y=r->y+u*(r->endY-r->y);
  s.z=1.62+1.16*sn(t*3.14159);m.reach=sn(t*3.14159);m.vx=m.vy=s.vz=0;
  if(!r->vault)sound(28);
  return 1;
 }
 return 0;
}
