static int blockFire;
static const W *gunName(int i){return i==0?L"Пистолет":i==1?L"Автомат":L"Дробовик";}
static const W *foeName(int r){
 switch(r){case SPRINTER:return L"Гончий";case GUNNER:return L"Стрелок";case GUARD:return L"Броневик";
 case DIVER:return L"Подрывник";case CALLER:return L"Звонарь";case CAPTAIN:return L"Боцман Эстона";}
 return s.chapter>=9?L"Утопленник":L"Налётчик";
}
static float sizeOfFoe(int r){return r==CAPTAIN?1.56:r==GUARD?1.17:r==SPRINTER?.92:1;}
static int capacity(int g){return (g==0?12:g==1?30:6)+(BTL.up[1]?g==0?6:g==1?12:2:0);}
static float reloadTime(){return (BTL.gun==0?1.03:BTL.gun==1?1.55:1.75)*(BTL.up[1]>=2?.62:1);}
static void arm(){
 for(int i=0;i<3;i++){BTL.clip[i]=capacity(i);BTL.box[i]=(i==0?42:i==1?90:18);}
 s.pistol=1;s.ammo=BTL.clip[0];s.spare=BTL.box[0];s.reload=0;
 BTL.grenades=2;BTL.tag=-1;
}
static void nextFight(){
 int a=BTL.up[0],b=BTL.up[1],c=BTL.up[2],p=BTL.parts,k=s.kills,record=BTL.record;
 departure(s.chapter+1,s.route);BTL.up[0]=a;BTL.up[1]=b;BTL.up[2]=c;BTL.parts=p;BTL.record=record;s.kills=k;
 arm();save(0);notice=0;
}
static void selectGun(int g){
 BTL.clip[BTL.gun]=s.ammo;BTL.box[BTL.gun]=s.spare;
 BTL.gun=g;s.pistol=!g;s.ammo=BTL.clip[g];s.spare=BTL.box[g];s.reload=0;change=.35;sound(2);
}
static void workshop(){
 for(int i=0;i<3;i++)if(tap[49+i]&&BTL.up[i]<2){
  int price=4+4*BTL.up[i];if(BTL.parts<price){sound(3);return;}
  BTL.parts-=price;BTL.up[i]++;sound(4);
 }
}
static void supplies(int n){
 s.spare=cap(s.spare+n,0,320);
 for(int i=0;i<3;i++)if(i!=BTL.gun)BTL.box[i]=cap(BTL.box[i]+(i==BUCK?2:i==RIFLE?9:4),0,320);
}
static void strike(int i,float amount,int close){
 Unit *u=UTS+i;Tactics *a=BTL.ai+i;
 if(u->hp<=0)return;
 s.hit=.14;u->hp-=amount;
 if(u->hp>0){if(close||amount>=45){u->stun=a->role==CAPTAIN?.09:.27;if(a->role!=CAPTAIN)a->lock=0;}return;}
 a->lock=0;s.kills++;BTL.parts++;BTL.chain=BTL.combo>0?BTL.chain+1:1;BTL.combo=4.5;
 if(BTL.record<BTL.chain)BTL.record=BTL.chain;
 if(close||range(u->x,u->y)<5){
  s.hp=cap(s.hp+(close?23:9)+BTL.up[2]*5,0,130);supplies(BTL.gun==BUCK?3:8);
  s.energy=cap(s.energy+24,0,100);
 }else supplies(BTL.gun==BUCK?1:2);
 if(!(s.kills%6)&&BTL.grenades<4)BTL.grenades++;
 if(BTL.chain%3==0){s.hp=cap(s.hp+13,0,130);s.energy=100;s.cool[2]=0;}
 if(a->role==CAPTAIN)say(L"Боцман лёг. Нина, гони автобус через кордон!");
 else if(BTL.parts==4&&!(BTL.up[0]+BTL.up[1]+BTL.up[2]))say(L"Есть четыре детали. Удерживай I и нажми 1, 2 или 3 для улучшения.");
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
static void shoot(){
 int g=BTL.gun,rounds=g==BUCK?10:1;
 for(int k=0;k<rounds;k++){
  float r=k?(k<4?.043:.085)*(ads?.62:1):0;
  float yaw=s.yaw+r*sn(k*2.4),pitch=s.pitch+r*cs(k*2.4);
  float dx=cs(yaw),dy=sn(yaw),near=g==BUCK?27:110;int target=-1,head=0;
  for(int i=0;i<16;i++)if(UTS[i].hp>0){
   float a=UTS[i].x-s.x,b=UTS[i].y-s.y,d=a*dx+b*dy,h=s.z+altitude(s.x,s.y)-altitude(UTS[i].x,UTS[i].y)+d*sn(pitch)/cs(pitch);
   float scale=sizeOfFoe(BTL.ai[i].role);
   if(d>0&&d<near&&ab(a*dy-b*dx)<.4*scale&&h>0&&h<1.92*scale&&clearLine(UTS[i].x,UTS[i].y)){
    target=i;near=d;head=h>1.47*scale;}
  }
  if(breakSeal(dx,dy,pitch,near))continue;
  if(target>=0){
   int type=BTL.ai[target].role;
   float dmg=(g==0?49:g==1?28:20)*(1+.2*BTL.up[0]);
   if(head)dmg*=g==2?1.32:2.22;else if(type==GUARD||type==CAPTAIN)dmg*=.58;
   strike(target,dmg,0);BTL.spark=.13;BTL.sx=s.x+dx*near;BTL.sy=s.y+dy*near;BTL.sz=s.z+altitude(s.x,s.y)-altitude(BTL.sx,BTL.sy)+near*sn(pitch)/cs(pitch);
  }
 }
 s.cool[1]=3;s.ammo--;s.cd=g==0?.23:g==1?.086:.68;BTL.burst=.074;
 s.pitch=cap(s.pitch+(g==0?.013:g==1?.006:.038)*(ads?.45:1),-1.23,1.23);sound(g==BUCK?1:0);
}
static void weapons(float dt){
 BTL.burst-=dt;BTL.spark-=dt;BTL.punch-=dt;BTL.blastTime-=dt;
 if(tap['Q']&&s.cool[0]<=0){
  int j=-1;float best=2.84;
  for(int i=0;i<16;i++)if(UTS[i].hp>0){
   float x=UTS[i].x-s.x,y=UTS[i].y-s.y,d=dist(x,y);
   if(d<best&&x*cs(s.yaw)+y*sn(s.yaw)>.24*d&&clearLine(UTS[i].x,UTS[i].y)){best=d;j=i;}
  }
  if(j>=0){strike(j,UTS[j].hp<BTL.ai[j].max*.35?9999:85+25*BTL.up[2],1);sound(3);}
  s.cool[0]=.57;BTL.punch=.32;
 }
 if(tap['G']&&BTL.grenades&&BTL.blastTime<=0){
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
  }sound(7);
 }
 int size=capacity(BTL.gun);
 if(s.reload>0){s.reload-=dt;if(s.reload<=0){int n=size-s.ammo;if(n>s.spare)n=s.spare;s.ammo+=n;s.spare-=n;}}
 else if((tap['R']||(!s.ammo&&key[1]&&!blockFire))&&s.ammo<size&&s.spare){s.reload=reloadTime();sound(2);}
 else if(!blockFire&&key[1]&&s.ammo&&s.cd<=0&&change<.12&&BTL.punch<=0)shoot();
}
static int threats(){
 int n=0;for(int i=0;i<16;i++)if(UTS[i].hp>0&&BTL.ai[i].group)n++;return n;
}
static int locked(){return threats()>0;}
static int spawnAt(int i,float x,float y,int role,int group){
 // Keep the landing point in a visible, open lane whenever possible.
 float a=angle(x-s.x,y-s.y);
 for(int j=0;j<52;j++){
  float r=9+(j*13+i*5)%9,t=a+((j+i)%2?-1:1)*(.18+.21*((j+i*3)%6));
  if(j>15)t=a+j*2.39;
  if(j>31)r=4+j%5;
  float u=s.x+r*cs(t),v=s.y+r*sn(t);
  if(u<-191||u>287||v<-199||v>199||solid(u,v)||!clearLine(u,v))continue;
  if(s.chapter==11&&s.stage==2&&ab(u-94)<6&&v>1&&v<5.4)continue;
  if(role==CAPTAIN&&j<30&&v>=0)continue;
  if(!clearAt(u,v,1.35))continue;
  float life=(role==GUARD?159:role==CAPTAIN?720:role==SPRINTER?49:role==GUNNER?74:role==CALLER?129:role==DIVER?61:75)*(.84+.12*s.level);
  UTS[i]=(Unit){u,v,life,.7+.12*(i%5),0,0,(t+3.141593)*57.29578};
  BTL.ai[i]=(Tactics){role,group,life};s.fall[i]=0;return 1;
 }
 return 0;
}
static int pack(int n,float x,float y,int group,int lead){
 int total=0;
 for(int i=0;i<16&&total<n;i++)if(UTS[i].hp<=0){
  int k=(i+s.chapter*3+s.stage+BTL.patrol)%7;
  int type=!total?lead:k<2?SPRINTER:k==3&&s.chapter>=5?GUNNER:k==4&&s.chapter>=7?GUARD:k==5&&s.chapter>=9?DIVER:RAIDER;
  total+=spawnAt(i,x,y,type,group);
 }
 if(total)sound(7);return total;
}
typedef struct{int count,lead;const W *warning;} Assault;
static Assault assault(){
 static const Assault waves[8][3]={
  {{0,0,L""},{3,RAIDER,L"Мастерскую грабят. Отбей аккумулятор!"},{3,SPRINTER,L"Они у машины! Прикрой Данила."}},
  {{4,GUNNER,L"Стрелок у клуба. Уходи с линии огня!"},{4,GUARD,L"Броневик у ворот. Целься в голову!"},{3,SPRINTER,L"Нина под огнём. Расчисти выезд."}},
  {{4,GUNNER,L"У общежития засада. Студенты внутри."},{4,GUARD,L"Перекрыли дорогу. Пробейся к тягачу."},{4,GUNNER,L"Сними стрелка у узла связи."}},
  {{3,SPRINTER,L"Перехвати груз у налётчиков."},{4,GUNNER,L"С приёмки бьют по мосту!"},{5,GUARD,L"Зачисти насосную. Жми G по группе!"}},
  {{4,SPRINTER,L"Отбей пост у мародёров."},{5,GUARD,L"Впереди тяжёлая охрана."},{4,GUNNER,L"Открой дорогу к передатчику."}},
  {{4,DIVER,L"Подрывники! Держись за пределами круга."},{5,CALLER,L"Звонарь поднимает мёртвых. Убей его первым!"},{5,DIVER,L"Не дай им подобраться к рации."}},
  {{5,CALLER,L"Пристань захвачена. Останови звонаря."},{4,DIVER,L"Держи маяк. Уходи из зоны взрыва!"},{4,SPRINTER,L"Последний рывок до автобуса!"}},
  {{5,CALLER,L"Узел захвачен. Пробейся к диспетчеру."},{5,GUARD,L"У лебёдки тяжёлая охрана."},{4,CAPTAIN,L"Боцман Эстона у автобуса. Уходи из круга!"}}
 };
 return waves[s.chapter-4][s.stage<3?s.stage:2];
}
static void director(Goal g,float d){
 int tag=s.stage*4+(s.chapter==7&&!s.stage?s.found:0);
 if(tag!=BTL.tag){
  BTL.tag=tag;BTL.phase=BTL.patrol=BTL.second=BTL.panic=0;BTL.travel=d;
  if(s.stage||s.found){supplies(6);s.hp=cap(s.hp+16,0,130);}
 }
 Assault w=assault();if(!w.count)return;
 if(!BTL.phase&&d<=22){
  // Free slots occupied by distant stragglers before a mandatory encounter.
  for(int j=0;j<16;j++)if(!BTL.ai[j].group&&UTS[j].hp>0&&range(UTS[j].x,UTS[j].y)>26)UTS[j]=(Unit){0};
  int n=w.count+(s.level>=3)-(s.level==0);
  if(s.chapter==8&&s.stage==1&&s.posts==1)n-=2;
  if(pack(n,g.x,g.y,1,w.lead)){BTL.phase=1;say(w.warning);}
  else if(d<3.1&&clearAt(s.x,s.y,6))BTL.phase=2;
 }
 if(!BTL.phase&&d>30&&BTL.travel-d>22+65*BTL.patrol&&BTL.patrol<3){
  if(pack(2+(s.level>=2),g.x,g.y,0,BTL.patrol%2?GUNNER:SPRINTER))BTL.patrol++;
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
 s.hp-=amount*(.63+.24*s.level)*(1-.09*BTL.up[2]);BTL.invul=.29;s.hurt=.31;sound(3);
}
static void combat(float dt,Goal g,float distance){
 BTL.combo-=dt;BTL.invul-=dt;
 director(g,distance);
 for(int i=0;i<16;i++){
  Unit *f=UTS+i;Tactics *a=BTL.ai+i;
  if(f->hp<=0)continue;
  int type=a->role,boss=type==CAPTAIN;
  float d=range(f->x,f->y);
  if(!a->group&&d>49){f->hp=0;f->x=0;continue;}
  f->stun-=dt;if(f->stun>0)continue;
  if(a->group&&d>30&&distance<23){
   float hp=f->hp;if(spawnAt(i,g.x,g.y,type,1))f->hp=hp;
   continue;
  }
  float sight=a->group?60:s.cool[1]>0?42:torch?35:key[17]?8:s.chapter>=10?28:22;
  if(d>sight||!clearLine(f->x,f->y)){
   a->lock=0;
   if(a->group&&(a->blind+=dt)>5&&d<38){
    float hp=f->hp;
    if(spawnAt(i,g.x,g.y,type,1))f->hp=hp;
   }continue;
  }
  a->blind=0;f->face=angle(s.x-f->x,s.y-f->y)*57.29578f;
  if(boss&&!BTL.panic&&f->hp<a->max*.5){
   BTL.panic=1;pack(3,f->x,f->y,1,DIVER);say(L"Боцман зовёт утопленников. Не стой на месте!");
  }
  if(a->lock>0){
   a->lock-=dt;if(a->lock>0)continue;
   float miss=range(a->tx,a->ty);
   if(type==CALLER){
    if(threats()<7)pack(2,f->x,f->y,a->group,SPRINTER);
   }else if(type==GUNNER){if(miss<1.38)wound(14);}
   else if(boss){if(miss<3.7)wound(32);sound(7);}
   else if(type==DIVER){if(d<4.2)wound(26);f->hp=0;sound(7);}
   else if(d<2.1)wound(type==GUARD?23:11);
   f->wait=type==CALLER?6.5:type==GUNNER?1.95:boss?(BTL.panic?.75:1.55):1.24;
   continue;
  }
  f->wait-=dt;
  float reach=type==GUNNER?22:type==CALLER?17:boss?19:type==DIVER?3.5:1.57;
  if(d<=reach&&f->wait<=0){
   a->tx=type==DIVER?f->x:s.x;a->ty=type==DIVER?f->y:s.y;
   a->lock=type==CALLER?1.55:type==GUNNER?.86:boss?1.16:type==DIVER?.91:type==GUARD?.57:.28;
   continue;
  }
  float speed=(type==SPRINTER?4.62:type==DIVER?3.72:type==GUARD?1.76:2.52)*(.92+.055*s.level);
  float forward=d>reach?1:type==GUNNER&&d<7?-.6:0,strafe=(i%2?.29:-.29)*(d>4||type==GUNNER);
  float dx=(s.x-f->x)/(d+.01),dy=(s.y-f->y)/(d+.01);
  float vx=dx*forward-dy*strafe,vy=dy*forward+dx*strafe;
  for(int j=0;j<16;j++)if(i!=j&&UTS[j].hp>0){
   float x=f->x-UTS[j].x,y=f->y-UTS[j].y,r=dist(x,y);
   if(r<1.05){vx+=x*(1.05-r)/(r+.01);vy+=y*(1.05-r)/(r+.01);}
  }
  float x=f->x+dt*speed*vx,y=f->y+dt*speed*vy;
  if(!solid(x,f->y))f->x=x;
  if(!solid(f->x,y))f->y=y;
  f->walk+=dt*speed*4.5*dist(vx,vy);
 }
}
