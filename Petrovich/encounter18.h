// An encounter belongs to a leg of the journey. Its actors are not quest locks.
static void wound(float amount);
static int indoors();
static void blast18(float x,float y,float power){
 BTL.bx=x;BTL.by=y;BTL.blastTime=.82;sound(7);s.cool[1]=3;
 float d=range(x,y);
 if(d<5&&clearLine(x,y))wound((5-d)*power);
 for(int i=0;i<16;i++)if(UTS[i].hp>0){
  float r=dist(x-UTS[i].x,y-UTS[i].y);
  if(r<6.5&&segmentFree(x,y,UTS[i].x,UTS[i].y)){
   strike(i,(6.5-r)*power*4,0);
   float impulse=cap((6.5-r)*power*.14,0,9)/(r+.07);
   P27.vx[i]=(UTS[i].x-x)*impulse;P27.vy[i]=(UTS[i].y-y)*impulse;
   if(UTS[i].hp<=0)UTS[i].face=angle(x-UTS[i].x,y-UTS[i].y)*57.29578;
  }
 }
}
static void finish18(int win){
 Road18 *r=&s.road;
 r->timer=0;r->fuse=0;r->done=1;
 if(win){
  BTL.parts+=2;supplies(TR.full?6:BTL.gun==BUCK?4:14);s.energy=100;
  if(r->mode==1)s.kits++;
  if(r->mode==2&&s.chapter>=5&&BTL.grenades<4)BTL.grenades++;
  sound(4);say(r->mode==1?L"Груз спасён. Аптечка, боезапас и две детали.":L"Путь расчищен. Боезапас, выносливость и две детали.");
 }else say(L"Группу обошли. Продолжай рейс.");
}
static void grenade18(float x,float y){
 Road18 *r=&s.road;
 if(r->timer>0&&r->mode==2&&dist(x-r->x,y-r->y)<4.2&&segmentFree(x,y,r->x,r->y)){
  blast18(r->x,r->y,11);finish18(1);
 }
}
static int barrel18(float dx,float dy,float pitch,float near){
 Road18 *r=&s.road;if(r->timer<=0||r->mode!=2)return 0;
 float x=r->x-s.x,y=r->y-s.y,t=x*dx+y*dy;
 float h=s.z+altitude(s.x,s.y)-altitude(r->x,r->y)+t*sn(pitch)/cs(pitch);
 if(t<=0||t>=near||ab(x*dy-y*dx)>.35||h<-.14||h>1||!clearLine(r->x,r->y))return 0;
 blast18(r->x,r->y,11);finish18(1);return 1;
}
static void start18(float x,float y,int mode){
 Road18 *r=&s.road;r->mode=mode;r->x=x;r->y=y;r->timer=mode==3?15:24;r->fuse=0;r->leader=-1;
 int count=0;
 for(int i=15;i>=0&&count<(s.level>=3?4:3);i--)if(UTS[i].hp<=0){
  int type=!count?(mode==4?GUNNER:mode==3?DIVER:GUARD):count==1?SPRINTER:s.chapter>=9?DIVER:RAIDER;
  if(!post(i,x,y,type,0,0))continue;
  if(mode==2&&count<2){
   float a=x+2.7f,b=y+(count?2.45f:.12f);
   if(!solid(a,b)&&clearAt(a,b,1.1)&&segmentFree(x,y,a,b)){UTS[i].x=a;UTS[i].y=b;}
  }
  if(!count)r->leader=i;
  UTS[i].stun=1.07;BTL.ai[i].tx=x;BTL.ai[i].ty=y;count++;
 }
 if(mode==4&&r->leader<0){r->timer=0;r->done=1;return;}
 say(mode==1?L"Данил. Наш ящик! Прикрой груз шесть секунд. Можно уйти без него.":
 mode==2?L"Данил. У заслона бочка с горючим! Стреляй по ней издалека.":
 mode==3?L"Данил. Дорогу накрывают! Уходи из красных кругов и прорывайся!":
 L"Данил. У них корректировщик. Сними отмеченного стрелка, пока он не вызвал помощь!");
 sound(7);
}
static void route18(Goal g,float d,float dt){
 Road18 *r=&s.road;
 int tag=field24()?100+TR.step:1+s.stage*8+(s.chapter==7&&!s.stage?s.found:0);
 if(tag!=r->tag){*r=(Road18){.tag=tag,.start=d,.leader=-1};}
 if(r->done||r->start<56)return;
 if(r->timer<=0){
  if(d<29||r->start-d<(field24()?r->start*.39:13)||indoors())return;
  float a=angle(g.x-s.x,g.y-s.y);
  for(int j=0;j<13;j++){
   float b=a+(j%2?1:-1)*.19*j,x=s.x+11*cs(b),y=s.y+11*sn(b);
   if(x<-186||x>282||ab(y)>193||!segmentFree(s.x,s.y,x,y)||!clearLine(x,y))continue;
   int ok=1;
   for(int k=-3;k<=3;k++)for(int l=-2;l<=2;l++)if(solid(x+k,y+l))ok=0;
   if(!ok||!clearAt(x,y,4)||!clearAt(x-2,y+1.5,1.35)||!clearAt(x+2,y-1.5,1.35))continue;
   int mode=1+(s.chapter*3+s.stage+s.found)%4;
   if(field24())mode=1+((TR.step/2+s.chapter)%4);else if(s.chapter==4&&s.stage==1)mode=2;
   start18(x,y,mode);break;
  }
  return;
 }
 float q=range(r->x,r->y);
 r->timer-=dt;
 if(r->mode==4&&r->leader>=0&&UTS[r->leader].hp<=0){finish18(1);return;}
 if(r->timer<=0){
  if(r->mode==4&&q<30)pack(2,r->x,r->y,0,SPRINTER);
  finish18(0);return;
 }
 if(r->mode==1){
  if(q<4.2)r->hold+=dt;
  if(r->hold>=6){finish18(1);return;}
  if(r->hold>2.5&&!r->wave){r->wave=1;pack(2,r->x,r->y,0,SPRINTER);say(L"Данил. Ещё двое на фланге!");}
 }
 if(r->mode==3){
  if(r->start-d>42||d<15){finish18(1);return;}
  if(r->fuse>0){
   r->fuse-=dt;
   if(r->fuse<=0){blast18(r->tx,r->ty,7);r->wave++;}
  }else if(!indoors()&&r->timer<14-r->wave*3){
   r->tx=s.x;r->ty=s.y;r->fuse=1.72;sound(2);
  }
 }
 if(q>42||d<12){
  finish18(0);
 }
}
