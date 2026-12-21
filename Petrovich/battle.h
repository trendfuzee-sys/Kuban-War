#include "cases14.h"
#include "chiefs19.h"
static int blockFire,wave20;
#define fury20 s.flash
static int darkCabin();
static int unlocked(int gun){
 if(arena20)return gun<6;
 if(G25.live)return !!(G25.mask&(1<<gun));
 if(!gun||arena20)return gun<3;
 if(gun>2)return 0;
 if(gun==BUCK)return s.chapter>4||(s.chapter==4&&s.stage>=2);
 return s.chapter>=7||(s.chapter==6&&s.stage>=2)||(s.route&1);
}
static void cycleWeapon();
static void awardGun(int gun);
static float kick,sideKick,heat,shove;
static const W *gunName(int i){return i==5?(G25.mask?L"Гаечный ключ":L"Пустые руки"):i==4?L"РПГ-7":i==3?L"ПКМ":i==0?L"Пистолет":i==1?L"Автомат":L"Дробовик";}
static const W *foeName(int r){
 switch(r){case HOUND:return L"Борз";case SCOPE:return L"Линза";case MORTAR:return L"Кочегар";case BELL:return L"Регент";case REBEL:return L"Казак-бунтарь";case SPRINTER:return L"Разведчик";case GUNNER:return L"Стрелок";case GUARD:return L"Броневик";
 case DIVER:return L"Подрывник";case CALLER:return L"Звонарь";case CAPTAIN:return L"Боцман Эстона";}
 return s.chapter>=10?L"Утопленник Эстона":L"Налётчик";
}
static float sizeOfFoe(int r){return r==CAPTAIN?1.12:chief19(r)?1.055:r==GUARD?1.04:r==SPRINTER?.96:1;}
static int capacity(int g){return g==3?50:g>=4?1:(g==0?12:g==1?30:6)+(BTL.up[1]?g==0?6:g==1?12:2:0);}
static float reloadTime(){return (1-.07*level25(1,1))*(BTL.gun==3?5.4:BTL.gun==4?4.6:G25.live||arena20?(BTL.gun==0?1.76:BTL.gun==1?2.45:.73):(BTL.gun==0?1.03:BTL.gun==1?1.55:1.75))*(BTL.up[1]>=2?.79:1);}
static int *clip25(int i){return i<3?BTL.clip+i:G25.clip+i-3;}
static int *reserve25(int i){return i<3?BTL.box+i:G25.box+i-3;}
static void arm(){
 for(int i=0;i<3;i++){BTL.clip[i]=capacity(i);BTL.box[i]=(TR.full?(i==0?18:i==1?28:6):i==0?42:i==1?90:18);}
 fury20=0;s.pistol=1;s.ammo=BTL.clip[0];s.spare=BTL.box[0];s.reload=0;
 if(G25.live){
  G25.clip[0]=50;G25.box[0]=25;G25.clip[1]=1;G25.box[1]=2;
  if(!(G25.mask&1)){BTL.gun=KEY25;s.ammo=s.spare=s.pistol=0;}
 }
 BTL.grenades=s.chapter>=6?2:0;BTL.tag=-1;heat=kick=sideKick=shove=0;
}
static void nextFight(){
 int rescued=s.mag[0],loss=s.mag[1],path=s.aspect,stock=s.essence,families=s.oldtown;
 int a=BTL.up[0],b=BTL.up[1],c=BTL.up[2],p=BTL.parts,k=s.kills,record=BTL.record;
 Gear25 old=G25;Trail24 past=TR;departure(s.chapter+1,s.route);G25.live=old.live;G25.mask=old.mask;for(int j=0;j<6;j++){G25.rank[j]=old.rank[j];G25.fork[j]=old.fork[j];}TR=past;TR.step=TR.stop=0;BTL.up[0]=a;BTL.up[1]=b;BTL.up[2]=c;BTL.parts=p;BTL.record=record;s.kills=k;
 s.aspect=path;s.essence=stock;s.oldtown=families;
 s.mag[0]=rescued;s.mag[1]=loss;arm();if(families>=2)s.kits++;if(families>=4)BTL.grenades++;save(0);notice=0;
}
static float switchLength33=.35;
static int previous33;
static void selectGun(int g){
 if(!unlocked(g)||G25.pin)return;
 previous33=BTL.gun;switchLength33=.35;
 *clip25(BTL.gun)=s.ammo;*reserve25(BTL.gun)=s.spare;
 if(g!=BTL.gun)s.run.last=BTL.gun+1;s.pickup19=0;BTL.gun=g;s.pistol=!g;s.ammo=*clip25(g);s.spare=*reserve25(g);s.reload=0;change=.35;sound(2);
}
static void restore14(){
 if(BTL.gun<0||BTL.gun>5){arm();return;}
 if(!unlocked(BTL.gun)){selectGun(0);change=0;}
 if(!TR.full&&s.chapter==4)BTL.grenades=0;
}
static void cycleWeapon(){
 for(int j=1;j<6;j++){int g=(BTL.gun+j)%6;if(unlocked(g)){selectGun(g);return;}}
 say(L"Другого оружия пока нет.");
}
static void awardGun(int gun){
 if(!unlocked(gun))return;
 selectGun(gun);BTL.burst=0;s.pickup19=1.28;change=0;
 say(gun==BUCK?L"Петрович. Дедов дробовик! Хорошо, хоть его не утащили.   F   Смена оружия":L"Данил. Держи автомат из ящика охраны. Береги патроны!");
}
#include "skills23.h"
static void supplies(int n){
 if(BTL.gun==KEY25||BTL.gun==RPG25){
  if(unlocked(0))*reserve25(0)=cap(*reserve25(0)+n,0,100);
  return;
 }
 if(TR.full){int limit=BTL.gun==BUCK?32:100;if(s.spare<limit)s.spare=cap(s.spare+(BTL.gun==BUCK?(n+2)/3:n),0,limit);return;}
 s.spare=cap(s.spare+n,0,320);
 for(int i=0;i<3;i++)if(i!=BTL.gun&&unlocked(i))BTL.box[i]=cap(BTL.box[i]+(i==BUCK?2:i==RIFLE?9:4),0,320);
}
typedef struct {float x,y,z,t;int chapter,blue,big;} Spot29;
static Spot29 spots29[36];static U splatIndex29;
static void spill29(int i,float z,int big){
 Unit f=UTS[i];int role=BTL.ai[i].role;
 int blue=!arena20&&s.chapter>=10&&(role==RAIDER||role==DIVER||role==CALLER||role==BELL||role==CAPTAIN);
 spots29[splatIndex29++%36]=(Spot29){f.x,f.y,z,s.clock,s.chapter,blue,big};
}
static void strike(int i,float amount,int close){
 Unit *u=UTS+i;Tactics *a=BTL.ai+i;
 if(u->hp<=0)return;
 s.hit=.14;u->hp-=amount;
 if(close||amount>=9)spill29(i,close?1.12:cap(s.z+range(u->x,u->y)*sn(s.pitch),.22,1.78),close||u->hp<=0);

 if(u->hp<=0){
  float d=range(u->x,u->y)+.01;
  float speed=cap((close?2.45:BTL.gun==BUCK?1.26:.61)+amount*.008,.72,4.6);
  P27.vx[i]=(u->x-s.x)*speed/d;P27.vy[i]=(u->y-s.y)*speed/d;
  u->face=angle(-P27.vx[i],-P27.vy[i])*57.29578;
  s.fall[i]=.001;
 }
 if(u->hp>0&&(close||BTL.gun==BUCK)&&!chief19(a->role)){
  float d=range(u->x,u->y)+.01;
  float k=close?.46:.048,x=u->x+(u->x-s.x)*k/d,y=u->y+(u->y-s.y)*k/d;
  if(!solid(x,y)){u->x=x;u->y=y;}
 }
 if(u->hp>0){if(close||amount>=45){u->stun=chief19(a->role)?.09:.27;if(!chief19(a->role))a->lock=0;}return;}
 a->lock=0;TR.practice[close?2:0]++;s.kills++;if(arena20||s.kills%2)BTL.parts++;BTL.chain=BTL.combo>0?BTL.chain+1:1;BTL.combo=4.5;
 if(BTL.record<BTL.chain)BTL.record=BTL.chain;
 if(close||range(u->x,u->y)<5){
  s.hp=cap(s.hp+(close?8:1)+(BTL.up[2]>=3?5:0),0,130);if(!TR.full||close)supplies(TR.full?2:BTL.gun==BUCK?1:4);
  s.energy=cap(s.energy+24,0,100);
 }else if(!TR.full&&!(s.kills%3))supplies(BTL.gun==BUCK?1:3);
 if(!TR.full&&s.chapter>=5&&!(s.kills%8)&&BTL.grenades<4)BTL.grenades++;
 if(BTL.chain%3==0){s.hp=cap(s.hp+(BTL.up[2]>=4?9:3),0,130);s.energy=100;s.cool[2]=0;}
 if(chief19(a->role)){BTL.parts+=3;supplies(6);s.focus18=2.2;}
 if(BTL.chain%5==0){fury20=4;s.energy=100;s.cool[2]=0;if(!TR.full)supplies(10);}
 if(arena20&&close){s.cool[2]=0;supplies(8);}
 if(!arena20&&a->role==CAPTAIN)say(L"Боцман лёг. Данил, гони автобус через кордон!");
 else if(BTL.parts==4&&!(BTL.up[0]+BTL.up[1]+BTL.up[2]))say(L"Есть четыре детали. K — навыки, I — рюкзак, N — журнал.");
}
static float runeX(int j){return 187+j*5;}
static float runeY(int j){return j==1?-3:3;}
static int seals(){return s.chapter==9&&s.stage==1&&BTL.final!=7;}
static int breakSeal(float dx,float dy,float pitch,float near){
 if(!seals())return 0;
 for(int j=0;j<3;j++)if(!(BTL.final&(1<<j))){
  float x=runeX(j)-s.x,y=runeY(j)-s.y,t=x*dx+y*dy;
  if(t>.02&&t<near&&ab(x*dy-y*dx)<.7&&ab(s.z+altitude(s.x,s.y)-altitude(runeX(j),runeY(j))+t*sn(pitch)/cs(pitch)-1.62)<.74&&clearLine(runeX(j),runeY(j))){
   BTL.final|=1<<j;BTL.parts++;BTL.blastTime=.39;BTL.bx=runeX(j);BTL.by=runeY(j);s.hit=.2;
   if(!seals())say(L"Связь с подвалом оборвана. Запускай генератор!");
   return 1;
  }
 }
 return 0;
}
static int barrel18(float,float,float,float);
static void grenade18(float,float);
static void ballistic25(float);
static void shoot(){
 if(BTL.gun==RPG25){
  if(G25.rocket)return;
  G25.rocket=1;G25.flight=0;G25.rx=s.x;G25.ry=s.y;G25.rz=s.z+altitude(s.x,s.y)-.12;
  G25.dx=cs(s.yaw)*cs(s.pitch);G25.dy=sn(s.yaw)*cs(s.pitch);G25.dz=sn(s.pitch);
  s.ammo--;s.cd=.9;BTL.burst=.12;kick=.082;sound(7);return;
 }
 int g=BTL.gun,rounds=g==BUCK?10:1;
 for(int k=0;k<rounds;k++){
  float r=k?(k<4?.043:.085)*(ads?.62:1):0;
  float spread=s.focus18>0?0:(ads?.002:.006)*heat+(key[16]?.018:0);
  spread*=1-.12*level25(0,1);if(BTL.up[0]>=2)spread*=.62;
  float yaw=s.yaw+r*sn(k*2.4)+spread*sn(s.clock*53),pitch=s.pitch+r*cs(k*2.4)+spread*cs(s.clock*71);
  float dx=cs(yaw),dy=sn(yaw),near=g==BUCK?27:110;int target=-1,head=0,leg=0;
  for(int i=0;i<16;i++)if(UTS[i].hp>0){
   float a=UTS[i].x-s.x,b=UTS[i].y-s.y,d=a*dx+b*dy,h=s.z+altitude(s.x,s.y)-altitude(UTS[i].x,UTS[i].y)+d*sn(pitch)/cs(pitch);
   float scale=sizeOfFoe(BTL.ai[i].role);
   if(d>0&&d<near&&ab(a*dy-b*dx)<.4*scale&&h>0&&h<(P27.leg[i]>.2?1.54:1.92)*scale&&clearLine(UTS[i].x,UTS[i].y)){
    target=i;near=d;head=h>(P27.leg[i]>.2?1.08:1.47)*scale;leg=h<.73*scale;}
  }
  if(barrel18(dx,dy,pitch,near))continue;
  if(breakSeal(dx,dy,pitch,near))continue;
  if(target>=0){
   int type=BTL.ai[target].role;
   float dmg=(g==0?37:g==1?26:g==3?34:14);
   if(g==BUCK)dmg*=cap(1.27-near*.045,.32,1);
   int armored=(G25.live||arena20)&&(type==GUARD||type==CAPTAIN||type==MORTAR);
   if(head)dmg*=armored?1.48:g==BUCK?1.12:2.24;
   else if(leg){
    dmg*=.67;
    if(!chief19(type)&&P27.leg[target]<=0){
     P27.leg[target]=1.06;UTS[target].stun=.76;BTL.ai[target].lock=0;
    }
   }else if(armored)dmg*=g==PKM25?.65:BTL.up[0]>=3?.52:.32;
   P27.alert[target]=1;
   if(!k){
    float pan=cap((UTS[target].x-s.x)*sn(s.yaw)-(UTS[target].y-s.y)*cs(s.yaw),-1,1);
    queue20(field20[type==GUARD||type==MORTAR?5:21+variant20++%3],BATTLE20,head?1.31:.8,.42,pan*.6);
   }
   if(!k&&head&&BTL.up[0]==4)s.focus18=1.1;
   strike(target,dmg*(s.focus18>0?1.15f:1),0);BTL.spark=.13;BTL.sx=s.x+dx*near;BTL.sy=s.y+dy*near;BTL.sz=s.z+altitude(s.x,s.y)-altitude(BTL.sx,BTL.sy)+near*sn(pitch)/cs(pitch);
  }
 }
 eject14(g==BUCK);s.cool[1]=3;s.ammo--;s.cd=(g==0?.23:g==1?.086:g==3?.079:.68)*(fury20>0?.66:arena20?.87:1);BTL.burst=.074;
 float rise=(g==0?.028:g==1?.016+.003*heat:g==3?.024+.004*heat:.063)*(ads?.64:1);
 rise*=1-.10*level25(0,2);if(BTL.up[0])rise*=.74;
 float sway=rise*.42*sn(s.clock*27+s.ammo*2.1);
 s.pitch=cap(s.pitch+rise,-1.23,1.23);s.yaw+=sway;
 kick+=rise*.8;sideKick+=sway*.85;heat=cap(heat+(g==1?.87:1.35),0,5);sound(g==BUCK?1:0);
}
static float reloadMark19(){return BTL.gun==BUCK?.61:BTL.gun==RIFLE?.53:.46;}
static float tolerance19(){return .115-.012*s.level;}
static void weapons(float dt){
 s.pickup19=cap(s.pickup19-dt,0,1.28);
 s.bonus19=cap(s.bonus19-dt,0,2);
 if(key[1]||ads||tap['Q']||tap['R']||tap['G'])s.pickup19=0;
 brassStep(dt);
 float amount=cap(dt*10,0,1);
 s.pitch=cap(s.pitch-kick*amount,-1.23,1.23);s.yaw-=sideKick*amount;
 kick*=1-amount;sideKick*=1-amount;heat=cap(heat-dt*4.4,0,5);shove*=1-amount;
 BTL.burst-=dt;BTL.spark-=dt;BTL.punch-=dt;BTL.blastTime-=dt;
 if(G25.live||arena20)ballistic25(dt);
 if(G25.pin||G25.cut||(G25.live&&!G25.mask))return;
 if((tap['Q']||(BTL.gun==KEY25&&key[1]&&!blockFire))&&s.cool[0]<=0){
  int j=-1;float best=2.84;
  for(int i=0;i<16;i++)if(UTS[i].hp>0){
   float x=UTS[i].x-s.x,y=UTS[i].y-s.y,d=dist(x,y);
   if(d<best&&x*cs(s.yaw)+y*sn(s.yaw)>.24*d&&clearLine(UTS[i].x,UTS[i].y)){best=d;j=i;}
  }
  if(j>=0&&G25.live&&tap['Q']&&key[17]&&P27.alert[j]<.5&&best<1.85&&!chief19(BTL.ai[j].role)&&BTL.ai[j].role!=GUARD){
   float a=UTS[j].face*.01745329;
   if((s.x-UTS[j].x)*cs(a)+(s.y-UTS[j].y)*sn(a)<-.45*best){
    strike(j,9999,1);s.cool[0]=.61;BTL.punch=.32;TR.practice[3]++;queue20(field20[29],MOVE20,.84,.42,0);return;
   }
  }
  if(j>=0&&tap['Q']&&UTS[j].hp<BTL.ai[j].max*.35&&(G25.live||arena20)){
   s.run.enemy=j;s.run.fin=1.68;UTS[j].stun=1.75;BTL.punch=.31;s.cool[0]=1.76;s.reload=0;return;
  }
  if(j>=0){strike(j,UTS[j].hp<BTL.ai[j].max*.35?9999:69+(BTL.up[2]>=2?13:0),1);sound(3);}
  s.cool[0]=.57*(1-.09*level25(2,1));BTL.punch=.32;
 }
 if(BTL.gun==KEY25)return;
 if(!G25.live&&!arena20&&tap['G']&&BTL.grenades&&BTL.blastTime<=0){
  float t=0;
  for(float u=.2;u<=21;u+=.2){
   if(solid(s.x+cs(s.yaw)*u,s.y+sn(s.yaw)*u)||s.z+altitude(s.x,s.y)-altitude(s.x+cs(s.yaw)*u,s.y+sn(s.yaw)*u)+u*sn(s.pitch)-.004*u*u<0)break;
   t=u;
   int found=0;for(int i=0;i<16;i++)if(UTS[i].hp>0&&dist(UTS[i].x-s.x-cs(s.yaw)*t,UTS[i].y-s.y-sn(s.yaw)*t)<.8)found=1;
   if(found)break;
  }
  BTL.bx=s.x+cs(s.yaw)*t;BTL.by=s.y+sn(s.yaw)*t;BTL.blastTime=.62;BTL.grenades--;s.cool[1]=3;
  for(int i=0;i<16;i++)if(UTS[i].hp>0){
   float d=dist(UTS[i].x-BTL.bx,UTS[i].y-BTL.by);
   if(d<6.4&&clearLine(UTS[i].x,UTS[i].y))strike(i,220-24*d,0);
  }sound(7);grenade18(BTL.bx,BTL.by);
 }
 int size=capacity(BTL.gun);
 if(s.reload>0){
  if((G25.live||arena20)&&BTL.gun==BUCK&&key[1]&&s.ammo&&!blockFire){s.reload=0;return;}
  if(tap['R']&&!s.reloadTried19){
   s.reloadTried19=1;
   if(ab(1-s.reload/reloadTime()-reloadMark19())<=tolerance19()){
    TR.practice[1]++;s.reload=(G25.live||arena20)?s.reload*.53:0;s.focus18=BTL.up[1]>=3?2.3:.9;s.bonus19=.85;sound(4);
   }else{sound(17);if(G25.live||arena20)s.reload+=.38;}
  }
  s.reload-=dt*(fury20>0?1.7:1);if(s.reload<=0){int n=size-s.ammo;if(n>s.spare)n=s.spare;if((G25.live||arena20)&&BTL.gun==BUCK)n=1;
  s.ammo+=n;s.spare-=n;
  if((G25.live||arena20)&&BTL.gun==BUCK&&s.ammo<size&&s.spare){s.reload=reloadTime();s.reloadTried19=0;sound(2);}}}
 else if((tap['R']||(!G25.live&&!arena20&&!s.ammo&&key[1]&&!blockFire))&&s.ammo<size&&s.spare){s.reloadTried19=0;s.reload=reloadTime();sound(2);}
 else if(!blockFire&&key[1]&&s.ammo&&s.cd<=0&&change<switchLength33*.34&&BTL.punch<=0)shoot();
}
static int threats(){
 int n=0;for(int i=0;i<16;i++)if(UTS[i].hp>0&&BTL.ai[i].group==1)n++;return n;
}
static int locked(){return threats()>0;}
static int segmentFree(float x,float y,float u,float v){
 int n=1+(int)(dist(u-x,v-y)*1.8);
 for(int j=1;j<=n;j++)if(solid(x+(u-x)*j/n,y+(v-y)*j/n))return 0;
 return 1;
}
static float vitality(int role){
 float hp=role==HOUND?340:role==SCOPE?430:role==MORTAR?650:role==BELL?730:role==GUARD?209:role==CAPTAIN?1010:role==SPRINTER?74:role==GUNNER?105:role==CALLER?172:role==DIVER?82:role==REBEL?138:101;
 return hp*(.98+.15*s.level)*(chief19(role)?1.12:1)*(s.chapter>=7?1.07:1);
}
static int post(int i,float x,float y,int role,int group,int reserve){
 // Anchor guards to the objective. Reinforcements enter from its outer roads.
 for(int j=0;j<90;j++){
  float t=i*2.39+j*.82+s.chapter*.71;
  float r=(reserve?20:7)+(i*5+j*3)%9;
  if(j>55)r=reserve?14:4+j%5;
  float u=x+r*cs(t),v=y+r*sn(t);
  if(s.chapter==10&&group&&s.stage<2&&v>30)continue;
  if(u<-191||u>287||v<-199||v>199||!clearAt(u,v,1.9)||range(u,v)<4)continue;
  if(s.chapter==11&&s.stage==2&&ab(u-94)<6&&v>1&&v<5.4)continue;
  if(role==CAPTAIN&&v>0&&j<34)continue;
  if((arena20||G25.live)&&((!below22()&&water(u,v))||solid(u,v)))continue;
  if(arena20||G25.live){
   float d=range(u,v),dot=(u-s.x)*cs(s.yaw)+(v-s.y)*sn(s.yaw);
   if(d<(arena20?8:6)||(dot>-.08*d&&clearLine(u,v)))continue;
  }
  if(!segmentFree(x,y,u,v))continue;
  float life=vitality(role)*(arena20?1+.037*wave20:1);
  UTS[i]=(Unit){u,v,life,.49+.16*(i%5),0,0,(t+3.141593)*57.29578};
  P27.vx[i]=P27.vy[i]=P27.alert[i]=P27.leg[i]=P27.shot[i]=0;
  BTL.ai[i]=(Tactics){role,group,life,0,u,v,0};s.fall[i]=0;return 1;
 }
 return 0;
}
static int call32(int group){
 int count=0;
 for(int i=0;i<16;i++)if(UTS[i].hp>0&&BTL.ai[i].group==group){
  BTL.ai[i].group=1;count++;
 }
 return count;
}
static int pack(int n,float x,float y,int group,int lead){
 if(G25.live&&!arena20){
  int called=0;
  for(int i=0;i<16&&called<n;i++)if(UTS[i].hp>0&&!chief19(BTL.ai[i].role)&&
    dist(UTS[i].x-x,UTS[i].y-y)<39&&P27.alert[i]<.8){
    P27.alert[i]=1;BTL.ai[i].tx=s.x;BTL.ai[i].ty=s.y;called++;
  }
  return called;
 }
 int total=0;
 for(int i=0;i<16&&total<n;i++)if(UTS[i].hp<=0&&!(s.road.mode==4&&s.road.timer>0&&i==s.road.leader)){
  int k=(i+s.chapter*3+s.stage)%7;
  int type=!total?lead:k<2?SPRINTER:k==3&&s.chapter>=5?GUNNER:k==4&&s.chapter>=7?GUARD:k==5&&s.chapter>=9?DIVER:k==6&&s.chapter<9?REBEL:RAIDER;
  if(G25.live&&s.chapter==10&&!chief19(type)&&type!=CALLER)type=i%4==0?DIVER:RAIDER;
  total+=post(i,x,y,type,group,BTL.phase!=0);
 }
 if(total&&range(x,y)<35)sound(2);return total;
}
static void patrols(Goal g){
 int n=0;
 for(int i=15;i>=9&&n<5;i--)if(UTS[i].hp<=0){
  float t=.14+.174*n;
  float x=s.x+(g.x-s.x)*t,y=s.y+(g.y-s.y)*t;
  if(s.chapter==4){
   x=(s.stage==1?1-t:t)*7+(s.stage==1?t:1-t)*96;
   y=n<2?avenue(0,x):avenue(-1,x);if(n==2){x=48;y=ponura(48);}
  }
  if(below22())y=axis22(x);
  if(!solid(x,y))post(i,x,y,n==1?REBEL:n%2?GUNNER:RAIDER,0,0);
  n++;
 }
}
typedef struct{int count,lead;const W *warning;} Assault;
static Assault assault(){
 static const Assault waves[8][3]={
  {{0,0,L""},{3,HOUND,L"Данил. Борз у мастерской. Шагни вбок, когда он пригнётся!"},{3,SPRINTER,L"Они у машины! Прикрой Данила."}},
  {{4,GUNNER,L"Стрелок у клуба. Уходи с линии огня!"},{4,GUARD,L"Броневик у ворот. Целься в голову!"},{3,SPRINTER,L"Данил под огнём. Расчисти выезд."}},
  {{4,REBEL,L"Отступники пошли против Данила. Студенты в осаде!"},{4,GUARD,L"Перекрыли дорогу. Пробейся к тягачу."},{4,SCOPE,L"Линза. Вижу тебя, механик. А вот ты меня видишь?"}},
  {{3,SPRINTER,L"Перехвати груз у налётчиков."},{4,GUNNER,L"С приёмки бьют по мосту!"},{5,MORTAR,L"Данил. Кочегар пристрелял насосную. Беги из круга!"}},
  {{4,SPRINTER,L"Отбей пост у мародёров."},{5,GUARD,L"Впереди тяжёлая охрана."},{4,GUNNER,L"Открой дорогу к передатчику."}},
  {{4,DIVER,L"Подрывники! Держись за пределами круга."},{5,BELL,L"Богдан. Регент приманивает их звоном. Бей издалека!"},{5,DIVER,L"Не дай им подобраться к рации."}},
  {{5,CALLER,L"Пристань захвачена. Останови звонаря."},{4,DIVER,L"Держи маяк. Уходи из зоны взрыва!"},{4,SPRINTER,L"Последний рывок до автобуса!"}},
  {{5,CALLER,L"Узел захвачен. Пробейся к диспетчеру."},{5,GUARD,L"У лебёдки тяжёлая охрана."},{4,CAPTAIN,L"Боцман Эстона у автобуса. Уходи из круга!"}}
 };
 return waves[s.chapter-4][s.stage<3?s.stage:2];
}
#include "encounter18.h"
static void pressure25(Goal,float);
static void dispatch32(Goal,float);
static void director(Goal g,float d,float dt){
 int tag=s.stage*4+(s.chapter==7&&!s.stage?s.found:0);
 if(tag!=BTL.tag){
  s.mag[4]=0;s.progress[1]=0;BTL.tag=tag;BTL.phase=BTL.patrol=BTL.second=BTL.panic=0;BTL.travel=d;
  if(s.stage||s.found){if(!TR.full)supplies(6);s.hp=cap(s.hp+3,0,130);}
 }
 if(G25.live){dispatch32(g,d);return;}
 Assault w=assault();if(!w.count)return;
 if(!BTL.phase){
  int n=w.count+(s.level>=3)+(s.level==4)-(s.level==0)+(s.level>0&&s.chapter>=5)+(s.level>=2&&s.chapter>=8);
  if(G25.live&&s.chapter==10)n+=6;
  if(s.chapter==8&&s.stage==1&&s.posts==1)n-=2;
  if(s.mag[2]&&n>2){n--;s.mag[2]=0;}else if(s.mag[1]>0&&n<7)n++;
  if(pack(n,g.x,g.y,1,w.lead)){
   BTL.phase=1;
   if(G25.live&&s.chapter==10&&s.stage<2){
    for(int j=0;j<16;j++)if(UTS[j].hp>0&&BTL.ai[j].group){
     float coast=46+(j%2?1:-1)*(2.6+1.54*(j/2));
     if(!solid(coast,29.4)){UTS[j].x=coast;UTS[j].y=29.4;UTS[j].stun=.17*j;}
    }
   }
  }
  else if(d<3.1)BTL.phase=2;
  if(d>45)patrols(g);
 }
 if(!BTL.patrol&&d<30){BTL.patrol=1;say(w.warning);}
 if(BTL.phase==1&&s.chapter>=5&&s.mag[4]<2&&d<35&&threats()>=2){
  s.progress[1]+=dt;
  if(s.progress[1]>13-s.level&&threats()<7){
   s.progress[1]=0;s.mag[4]++;pack(2,g.x,g.y,1,s.chapter>=9?DIVER:REBEL);
   say(s.chapter>=9?L"Данил. Из тумана идут ещё двое!":L"Данил. Казаки идут на выстрелы! Долго там ещё?");
  }
 }
 if(s.chapter==6&&s.stage==1&&BTL.phase==1&&!BTL.second&&threats()<=1){
  BTL.second=1;pack(3,g.x,g.y,1,SPRINTER);say(L"Вторая группа у тягача. Не дай им зайти в тыл!");
 }
 if(BTL.phase==1&&!locked()){
  if(!BTL.second&&((s.chapter==9&&s.stage==1)||(s.chapter==7&&s.stage==2))){
   BTL.second=1;pack(3,g.x,g.y,1,s.chapter==9?DIVER:SPRINTER);say(L"Подкрепление с фланга! Ещё один отряд.");
  }else{BTL.phase=2;
   say(seals()?L"Стреляй по трём фиолетовым печатям вокруг генератора.":L"Путь свободен. Двигайся к цели.");}
 }
}
static void wound(float amount){
 if(BTL.invul>0||s.cool[2]>1.09)return;
 s.hp-=amount*(arena20?1+.045*wave20:1)*(.94+.39*s.level)*(BTL.up[2]?.88:1);BTL.invul=.17;shove=1;s.hurt=.31;sound(3);
}
#include "attacks19.h"
#include "arena20.h"

static void combat(float dt,Goal g,float distance){
 fury20=cap(fury20-dt,0,4);
 s.focus18=cap(s.focus18-dt,0,2.2);BTL.combo-=dt;BTL.invul-=dt;
 if(arena20){horde20(dt);g.x=s.x;g.y=s.y;}else if(field24()){
  pressure25(g,distance);
  deploy24(g,distance);
 }else{director(g,distance,dt);}
 if(s.focus18>0)dt*=.53;
 for(int i=0;i<16;i++){
  Unit *f=UTS+i;Tactics *a=BTL.ai+i;
  if(f->hp<=0)continue;
  int type=a->role,boss=chief19(type);
  float d=range(f->x,f->y);
  if(arena20&&d>46&&!clearLine(f->x,f->y)){
   float hp=f->hp,max=a->max;
   if(post(i,s.x,s.y,type,1,1)){f->hp=hp;a->max=max;continue;}
  }
  P27.leg[i]=cap(P27.leg[i]-dt,0,2);P27.shot[i]=cap(P27.shot[i]-dt,0,1);f->stun-=dt;if(f->stun>0)continue;
  if(rushing19(f,a,dt))continue;
  float sight=arena20?65:s.cool[1]>0?48:torch?39:darkCabin()?6:key[17]?10:a->group?35:27;
  int visible=d<sight&&clearLine(f->x,f->y);
  if(G25.live&&!arena20&&!boss){
   float facing=f->face*.017453293;
   float front=((s.x-f->x)*cs(facing)+(s.y-f->y)*sn(facing))/(d+.01);
   int loud=s.cool[1]>0||torch;
   float rate=loud||d<2.1?50:front>.37?(key[17]?1.28:3.85):d<5&&!key[17]?1.7:-.75;
   P27.alert[i]=cap(P27.alert[i]+dt*(visible?rate:-.37),0,1);
   if(P27.alert[i]<.58)visible=0;
   if(visible&&P27.alert[i]>.88){
    for(int k=0;k<16;k++)if(i!=k&&UTS[k].hp>0&&P27.alert[k]<.55&&
        dist(f->x-UTS[k].x,f->y-UTS[k].y)<11){
     P27.alert[k]=.56;
     if(!BTL.ai[k].lock){BTL.ai[k].tx=s.x;BTL.ai[k].ty=s.y;}
    }
   }
  }
  if(!visible){
   a->lock=0;
   if((boss||arena20||below22()||(a->group==1&&d<19&&s.cool[1]>0))&&d<sight&&d>2&&flankMove20(f,i,dt))continue;
   int active=a->group==1;float x=active?g.x:a->tx,y=active?g.y:a->ty;
   float p=s.clock*.44+i*3.1;
   if(d<53&&a->max>0){
    float tx=x+3*cs(p),ty=y+2*sn(p);
    if(active&&d<30){tx=x+2.7*cs(i*2.4);ty=y+2.7*sn(i*2.4);}
    float q=dist(tx-f->x,ty-f->y);
    if(q>.5){
     float u=f->x+(tx-f->x)*dt*1.74/q,v=f->y+(ty-f->y)*dt*1.74/q;
     if(!solid(u,v)){f->x=u;f->y=v;}
     else if(!solid(f->x,v))f->y=v;
     else if(!solid(u,f->y))f->x=u;
     else continue;
     f->walk+=dt*9;
     float turn=angle(tx-f->x,ty-f->y)-f->face*.017453293;
     f->face+=cap(angle(cs(turn),sn(turn)),-dt*4,dt*4)*57.29578;
    }
   }
   continue;
  }
  a->blind=0;
  float turn=angle(s.x-f->x,s.y-f->y)-f->face*.017453293;
  f->face+=cap(angle(cs(turn),sn(turn)),-dt*6,dt*6)*57.29578;
  if(type==REBEL&&f->wait<=0&&d>3){
   int rival=-1;float best=3.8;
   for(int j=0;j<16;j++)if(j!=i&&UTS[j].hp>0&&BTL.ai[j].role!=REBEL&&!chief19(BTL.ai[j].role)){
    float r=dist(f->x-UTS[j].x,f->y-UTS[j].y);
    if(r<best&&segmentFree(f->x,f->y,UTS[j].x,UTS[j].y)){rival=j;best=r;}
   }
   if(rival>=0){UTS[rival].hp-=24;UTS[rival].stun=.25;f->face=angle(UTS[rival].x-f->x,UTS[rival].y-f->y)*57.29578;f->wait=1.6;sound(3);continue;}
  }
  if(boss&&!BTL.panic&&f->hp<a->max*.5){
   phase19(f,type);
  }
  if(a->lock>0){
   a->lock-=dt;if(a->lock>0)continue;
   float miss=range(a->tx,a->ty);
   if(type==CALLER){
    if(threats()<7)pack(2,f->x,f->y,a->group,SPRINTER);
   }else if(type==GUNNER){
    float dx=a->tx-f->x,dy=a->ty-f->y;
    float off=ab((s.x-f->x)*dy-(s.y-f->y)*dx)/(dist(dx,dy)+.01);
    P27.shot[i]=.085;sound(0);
    if(off<.39&&segmentFree(f->x,f->y,s.x,s.y)&&(!key[17]||s.clock-(int)s.clock>.33))wound(12);
   }
   else if(boss){impact19(f,a,miss);continue;}
   else if(type==DIVER){if(d<4.2)wound(26);if(s.chapter>=10)f->hp=0;else f->stun=1.4;sound(7);}
   else if(d<2.1)wound(type==GUARD?29:type==REBEL?22:14);
   f->wait=type==CALLER?6.5:type==GUNNER?.91:1.24;
   continue;
  }
  f->wait-=dt;
  float reach=type==GUNNER?22:type==CALLER?17:type==HOUND?12:type==SCOPE?32:type==BELL?10:boss?19:type==DIVER?3.5:1.57;
  if(d<=reach&&f->wait<=0){
   a->tx=(type==DIVER||type==BELL)?f->x:s.x;a->ty=(type==DIVER||type==BELL)?f->y:s.y;
   if(boss)aim20(f,a);
   a->lock=type==CALLER?1.55:type==GUNNER?.245:boss?windup19(type):type==DIVER?.91:type==GUARD?.57:.28;
   continue;
  }
  float speed=(arena20?1+cap(.028*wave20,0,.62):1)*(type==REBEL&&d<9?5.4:type==SPRINTER?5.12:type==DIVER?3.72:type==GUARD?1.76:2.52)*(.92+.055*s.level);
  float forward=d>reach?1:(type==GUNNER||type==SCOPE)&&d<7?-.6:0,strafe=(i%2?.29:-.29)*(d>4||type==GUNNER);
  if(arena20)speed*=1.23;
  if(!boss&&d>5&&d<19&&type==SPRINTER){
   float lead=cap(d*.065,0,.8);
   strafe+=cap(((s.x-f->x)*paceY20-(s.y-f->y)*paceX20)*lead/(d*d),-.48,.48);
  }
  if(type==GUNNER&&d<reach&&d>6)strafe=.65*sn(s.clock*1.6+i);
  if(boss){
   float side=sn(s.clock*1.72+i)>0?1:-1;
   if(type==SCOPE||type==MORTAR){
    forward=d>reach?1:d<(type==SCOPE?13:9)?-.73:0;
    strafe=side*(d>reach?.29:.84);
   }else if(type==BELL){forward=d>4.4?1:0;strafe=side*.28;}
   else if(type==CAPTAIN){forward=d>5?.83:0;strafe=side*.58;}
   else{forward=d>5?1:0;strafe=side*.43;}
   speed*=BTL.panic?1.55:1.19;
  }
  float dx=(s.x-f->x)/(d+.01),dy=(s.y-f->y)/(d+.01);
  float vx=dx*forward-dy*strafe,vy=dy*forward+dx*strafe;
  for(int j=0;j<16;j++)if(i!=j&&UTS[j].hp>0){
   float x=f->x-UTS[j].x,y=f->y-UTS[j].y,r=dist(x,y);
   if(r<1.05){vx+=x*(1.05-r)/(r+.01);vy+=y*(1.05-r)/(r+.01);}
  }
  float blend27=cap(dt*8.6,0,1);
  P27.vx[i]+=(speed*vx-P27.vx[i])*blend27;P27.vy[i]+=(speed*vy-P27.vy[i])*blend27;
  float ox=f->x,oy=f->y;
  float x=ox+dt*P27.vx[i],y=oy+dt*P27.vy[i];
  if(!solid(x,f->y))f->x=x;
  if(!solid(f->x,y))f->y=y;
  f->walk+=dist(f->x-ox,f->y-oy)*14.25;
 }
}
