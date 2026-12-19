#include "lines.h"
#define PET (s.chapter>=4)
#define ARMED (s.chapter==5||s.chapter>=10)
#define FROZEN 0
static int people(){int n=0;for(int i=2;i<=9;i++)n+=(s.route>>i)&1;return 8+n+((s.route&1)?3:0)+((s.route&2)?2:0);}
static void scene(int n){s.scene=n+1;page=5;notice=0;}
static void stopover(int step){s.stage=step;s.hold=0;save(0);sound(4);}
static void walkers(int n,float x,float y){
 for(int i=0;i<n;i++)UTS[i]=(Unit){x+(i%2?1:-1)*(6+i*1.6f),y+(i%3-1)*3,57+s.level*8,1,0,0,180};
 sound(7);
}
static void departure(int chapter,int route){
 torch=0;mReset=1;s=empty;page=1;s.chapter=chapter;s.route=route;s.level=diff;s.z=1.62;s.hp=130;s.energy=100;s.pistol=1;
 s.ammo=ARMED?12:0;s.spare=ARMED?24:0;s.kits=1+!!(route&1);s.fort=-1;ads=0;change=0;hideHUD=0;
 for(int i=0;i<6;i++)blast[i]=0;
 if(chapter==11)walkers(5,42,0);
 scene(2*(chapter-4));save(0);notice=0;
}
static void converse(){
 int id=s.scene-1;
 if(id==2||id==12){
  if(!tap['1']&&!tap['2'])return;
  s.reinforced=tap['1'];s.scene=0;page=1;
  if(id==2)walkers(s.reinforced?4:2,40,0);
  if(id==12)walkers(4,43,0);
  stopover(s.reinforced?0:2);return;
 }
 if(!tap[13])return;
 if(id==15){page=6;s.stage=3;save(0);notice=0;return;}
 if(id%2){departure(s.chapter+1,s.route);return;}
 s.scene=0;page=1;save(0);notice=0;
}
typedef struct {float x,y;const W *text;const W *tag;} Goal;
#include "events.h"
static Goal goal(){
 int k=s.stage;
 switch(s.chapter){
 case 4:
 if(!k)return (Goal){7,1,L"Выйти к калитке. Поговорить с Данилом",L"ДАНИЛ"};
 if(k==1)return (Goal){96,-80,L"Взять аккумулятор у мастерской",L"БАТАРЕЯ"};
 return (Goal){12,1,L"Поставить аккумулятор и завести машину",L"МОТОР"};
 case 5:
 if(!k)return (Goal){52,-80,L"Забрать троих у клуба",L"КЛУБ"};
 if(k==1)return (Goal){0,-41,L"Открыть запасные ворота",L"ВОРОТА"};
 return (Goal){9,2,L"Вернуться к Нине. Автобус уходит",L"НИНА"};
 case 6:
 if(!k)return (Goal){-48,80,L"Сверить накладную у общежития",L"БУМАГИ"};
 if(k==1)return (Goal){54,-2,L"Запустить тягач и освободить проезд",L"ТЯГАЧ"};
 return (Goal){144,80,L"Принять сводку из катакомб",L"РАЦИЯ"};
 case 7:
 if(!k){
 if(s.found==0)return (Goal){-96,0,L"Стеклотара у рынка   1 / 3",L"ТАРА"};
 if(s.found==1)return (Goal){-144,0,L"Подобрать бутылки у остановки   2 / 3",L"ТАРА"};
 return (Goal){-96,-80,L"Последний ящик за мостом   3 / 3",L"ТАРА"};}
 if(k==1)return (Goal){-48,-80,L"Обменять стеклотару на талон",L"ПРИЁМКА"};
 return (Goal){144,-80,L"Проверить воду у спиртзавода",L"НАСОС"};
 case 8:
 if(!k)return (Goal){0,80,L"Предъявить квитанцию сборщику дани",L"ПОСТ"};
 if(k==1&&s.posts==1)return (Goal){48,80,L"Забрать одеяла у ближнего поста",L"ОДЕЯЛА"};
 if(k==1)return (Goal){144,160,L"Забрать одеяла у обочины",L"ОБОЧИНА"};
 return (Goal){96,80,L"Передать Нине путь к побережью",L"РАЦИЯ"};
 case 9:
 if(!k)return (Goal){96,80,L"Найти топливо в общежитии",L"СКЛАД"};
 if(k==1)return (Goal){192,0,L"Запустить резервный генератор",L"МОТОР"};
 return (Goal){144,-80,L"Настроить связь с подвалом",L"РАЦИЯ"};
 case 10:
 if(!k)return (Goal){46,1,L"Включить маяк у пристани",L"МАЯК"};
 if(k==1)return (Goal){46,1,L"Оставаться у маяка. Отогнать мертвецов",L"МАЯК"};
 return (Goal){10,-2,L"Увести автобус в последнее укрепление",L"АВТОБУС"};
 default:
 if(!k)return (Goal){-48,-80,L"Получить разрешение на эвакуацию",L"РАЦИЯ"};
 if(k==1)return (Goal){96,-81,L"Запустить лебёдку и поднять шлагбаум",L"ЛЕБЁДКА"};
 return (Goal){94,1,L"Довести людей до автобуса",L"ВЫХОД"};
 }
}
static void survival(float dt){
 if(ARMED){
  if(tap['Q']&&s.cool[0]<=0){
   int best=-1;float d=2.7;
   for(int i=0;i<16;i++)if(UTS[i].hp>0){
    float r=range(UTS[i].x,UTS[i].y);
    if(r<d&&clearLine(UTS[i].x,UTS[i].y)&&((UTS[i].x-s.x)*cs(s.yaw)+(UTS[i].y-s.y)*sn(s.yaw)>-.1)){d=r;best=i;}
   }
   if(best>=0){UTS[best].hp-=66;UTS[best].stun=.77;s.hit=.22;sound(3);}s.cool[0]=.8;
  }
  for(int i=0;i<16;i++){
   Unit *f=UTS+i;if(f->hp<=0)continue;f->stun-=dt;if(f->stun>0)continue;
   f->wait-=dt;float d=range(f->x,f->y);
   float sight=s.chapter>=10?28:22;
   if(s.cool[1]>0)sight=42;
   else if(torch)sight=35;
   else if(key[17]&&!(s.chapter==10&&s.stage==1))sight=8;
   if(d>sight||!clearLine(f->x,f->y))continue;
   f->face=angle(s.x-f->x,s.y-f->y)*57.29578f;
   if(d>1.45){float speed=1.5+i%3*.21+s.level*.1+(i%4==2&&d<5?.98:0);
   float t=dt*speed/d,strafe=d>4?(i%2?.32:-.32):0;
   float x=f->x+t*(s.x-f->x-strafe*(s.y-f->y)),y=f->y+t*(s.y-f->y+strafe*(s.x-f->x));
   if(!solid(x,f->y))f->x=x;
   if(!solid(f->x,y))f->y=y;
   f->walk+=dt*speed*4.5;}
   else if(f->wait<=0){s.hp-=7+s.level*3;s.hurt=.31;f->wait=1.6;sound(3);}
  }
  if(s.hp<=0){page=3;notice=0;return;}
 }
 Goal g=goal();float d=range(g.x,g.y);
 if(special(d))return;
 if(s.chapter==5&&s.stage==1&&!s.wave&&d<25){s.wave=1;reinforce(6,3,0,-42);say(L"У ворот засада. Держись подальше от ограды.");}
 if(s.chapter==11&&s.stage==1&&!s.wave&&d<21){s.wave=1;reinforce(6,4,96,-82);say(L"Мертвецы у лебёдки. Освободи проезд.");}
 if((s.chapter==5||s.chapter==11)&&s.stage==1&&d<3.1&&!clearAt(g.x,g.y,5)){s.hold=0;return;}
 
 if(s.chapter==10&&s.stage==1){
  if(d<7&&clearAt(46,1,5.5))s.hold+=dt;
  if(s.hold>=7&&!s.wave){s.wave=1;reinforce(6,3,46,1);say(L"Вторая волна! Не отходи от маяка.");}
  if(s.hold>=14&&s.wave==1){s.wave=2;reinforce(9,3,46,1);say(L"Последняя волна. До сигнала шесть секунд.");}
  if(s.hold>=20){s.route|=2;stopover(2);}
  return;
 }
 if(d>3.1||!key['E']){s.hold=0;return;}
 s.hold+=dt;
 if(s.hold<(s.chapter==4&&s.stage==2?4.f:s.stage==1?2.f:.65f))return;
 s.hold=0;
 if(s.chapter==7&&s.stage==0&&s.found<2){s.found++;sound(4);save(0);return;}
 if(s.chapter==5&&s.stage==0)s.route|=1;
 if(s.chapter==10&&s.stage==0)walkers(6,46,1);
 if(s.stage<2){stopover(s.stage+1);return;}
 scene(2*(s.chapter-4)+1);save(0);notice=0;
}
