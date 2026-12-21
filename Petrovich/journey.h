#include "lines.h"
#define PET (s.chapter>=4)
#define ARMED PET
#define FROZEN 0
static int people(){int n=0;for(int i=2;i<=9;i++)n+=(s.route>>i)&1;return 8+s.mag[0]+n+((s.route&1)?3:0)+((s.route&2)?2:0);}
static void scene(int n){s.scene=n+1;page=5;notice=0;}
static void stopover(int step){s.stage=step;leg24();s.hold=0;s.warm=0;save(0);sound(4);}
static void nextFight();
static void departure(int chapter,int route){
 torch=0;mReset=1;s=empty;page=1;s.chapter=chapter;s.route=route;s.level=diff;s.z=1.62;s.hp=130;s.energy=100;s.pistol=1;
 s.ammo=ARMED?12:0;s.spare=ARMED?24:0;s.kits=1+!!(route&1);s.fort=-1;ads=0;change=0;hideHUD=0;
 for(int i=0;i<6;i++)blast[i]=0;
 arm();
 scene(2*(chapter-4));save(0);notice=0;
}
static void begin25();
static void converse(){
 int id=s.scene-1;
 if(id==2||id==12){
  if(!tap['1']&&!tap['2'])return;
  s.reinforced=tap['1'];s.scene=0;page=1;

  stopover(s.reinforced?0:2);return;
 }
 if(!tap[13])return;
 if(id==15){page=6;s.stage=3;save(0);notice=0;return;}
 if(id%2){nextFight();return;}
 s.scene=0;page=1;leg24();if(pickup25()==1)begin25();save(0);notice=0;
}
typedef struct {float x,y;const W *text;const W *tag;} Goal;
static Goal objective24(),storyGoal25();
static void advance24(float,float);
static void deploy24(Goal,float);
#include "events.h"
static Goal mainGoal32();
static Goal goal(){
 if(pickup25())return storyGoal25();
 if(field24())return objective24();
 return mainGoal32();
}
static Goal mainGoal32(){
 int k=s.stage;
 switch(s.chapter){
 case 4:
 if(!k)return (Goal){7,1,L"Узнать у Данила, как вывезти семьи",L"ДАНИЛ"};
 if(k==1)return (Goal){96,-80,L"Взять аккумулятор у мастерской",L"БАТАРЕЯ"};
 return (Goal){12,1,L"Поставить аккумулятор и завести машину",L"МОТОР"};
 case 5:
 if(!k)return (Goal){52,-80,L"Забрать троих у клуба",L"КЛУБ"};
 if(k==1)return (Goal){0,-41,L"Открыть запасные ворота",L"ВОРОТА"};
 return (Goal){9,2,L"Вернуться к Данилу. Автобус уходит",L"ДАНИЛ"};
 case 6:
 if(!k)return (Goal){-48,80,L"Снять засаду у общежития",L"БУМАГИ"};
 if(k==1)return (Goal){54,-2,L"Запустить тягач и освободить проезд",L"ТЯГАЧ"};
 return (Goal){144,80,L"Принять сводку из катакомб",L"РАЦИЯ"};
 case 7:
 if(!k){
 if(s.found==0)return (Goal){-96,0,L"Отбить ящик у рынка   1 / 3",L"ТАРА"};
 if(s.found==1)return (Goal){-144,0,L"Выбить налётчиков с остановки   2 / 3",L"ТАРА"};
 return (Goal){-96,-80,L"Прорваться за мост   3 / 3",L"ТАРА"};}
 if(k==1)return (Goal){-48,-80,L"Обменять стеклотару на талон",L"ПРИЁМКА"};
 return (Goal){144,-80,L"Проверить воду у спиртзавода",L"НАСОС"};
 case 8:
 if(!k)return (Goal){0,80,L"Предъявить квитанцию сборщику дани",L"ПОСТ"};
 if(k==1&&s.posts==1)return (Goal){48,80,L"Забрать одеяла у ближнего поста",L"ОДЕЯЛА"};
 if(k==1)return (Goal){144,160,L"Забрать одеяла у обочины",L"ОБОЧИНА"};
 return (Goal){96,80,L"Передать Данилу путь к побережью",L"РАЦИЯ"};
 case 9:
 if(!k)return (Goal){96,80,L"Найти топливо в общежитии",L"СКЛАД"};
 if(k==1)return (Goal){192,0,L"Запустить резервный генератор",L"МОТОР"};
 return (Goal){256,0,L"Выйти на связь из дальнего убежища",L"РАЦИЯ"};
 case 10:
 if(!k)return (Goal){46,36,L"Включить маяк у пристани",L"МАЯК"};
 if(k==1)return (Goal){46,36,L"Оставаться у маяка. Отогнать мертвецов",L"МАЯК"};
 return (Goal){10,-2,L"Увести автобус в последнее укрепление",L"АВТОБУС"};
 default:
 if(!k)return (Goal){-48,-80,L"Получить разрешение на эвакуацию",L"РАЦИЯ"};
 if(k==1)return (Goal){96,-81,L"Запустить лебёдку и поднять шлагбаум",L"ЛЕБЁДКА"};
 return (Goal){94,1,L"Пробить кордон и вывести автобус",L"ВЫХОД"};
 }
}
#include "battle.h"
#include "choice14.h"
static void ask27(int);
static void survival(float dt){
 Goal g=goal();float d=range(g.x,g.y);
 if(pickup25()){
  if(d<3&&tap['E']&&!G25.pin&&!G25.thrown&&!G25.rocket){G25.cut=pickup25();G25.time=0;s.reload=0;blockFire=1;sound(4);}
  return;
 }
 combat(dt,g,d);
 if(s.hp<=0){page=3;notice=0;return;}
 if(arena20)return;
 if(field24()){advance24(d,dt);return;}
 if(locked()||seals()){if(s.chapter!=10||s.stage!=1)s.hold=0;return;}
 if(G25.live&&s.chapter==5&&!s.stage&&P27.club!=2){
  if(P27.club==1){
   P27.clubTime+=dt;
   if(P27.clubTime>5){P27.club=2;s.route|=1;BTL.grenades=2+(s.oldtown>=4);stopover(1);}
  }else if(d<=3.1&&(tap['E']||key['E']))ask27(6);
  return;
 }
 if(G25.live&&s.chapter==8&&s.stage==1&&!P27.bike&&d<=3.1&&(tap['E']||key['E'])){ask27(7);return;}
 if(G25.live&&below22()&&s.stage==2&&!P27.radio&&s.x>215&&(tap['E']||key['E'])){ask27(8);return;}
 if(trial14(d,dt)||special(d))return;
 if(s.chapter==10&&s.stage==1){
  if(d<7)s.hold+=dt;
  if(s.hold>=7&&!s.wave){s.wave=1;if(G25.live?call32(81):pack(6,46,36,1,0))say(L"Вторая волна! Не отходи от маяка.");}
  if(s.hold>=14&&s.wave==1){s.wave=2;if(G25.live?call32(82):pack(8,46,36,1,CALLER))say(L"Последняя волна. Сначала убери звонаря.");}
  if(s.hold>=20){s.route|=2;stopover(2);}
  return;
 }
 if(d>3.1||(!key['E']&&s.hold<5)){s.hold=0;return;}
 s.hold+=dt;
 if(s.hold<(s.chapter==4&&s.stage==2?4.f:s.stage==1?2.f:.65f))return;
 s.hold=0;
 if(s.chapter==4&&!s.stage)say(L"Данил. Аккумулятор сняли. Запасной в мастерской. Осторожно, там люди Борза.");
 if(G25.live&&s.chapter==7&&s.stage==1){
  if(!s.run.lost){BTL.parts+=4;say(L"Приёмщик. Все целы. За такое стекло ещё и запчастей накину.");}
  else say(L"Приёмщик. Талон твой. А за бой я вычел, уж извини.");
 }
 if(s.chapter==7&&s.stage==0&&s.found<2){s.found++;sound(4);save(0);return;}
 if(s.chapter==5&&s.stage==0){s.route|=1;if(!G25.live)awardGun(RIFLE);BTL.grenades=2+(s.oldtown>=4);}

 if(s.stage<2){
  int old=unlocked(RIFLE);
  s.stage++;
  if(below22()&&s.stage==1){
   s.x=96;s.y=s.pitch=s.yaw=0;torch=1;s.road=empty.road;
   for(int i=0;i<16;i++)UTS[i]=(Unit){0};
   say(L"Данил. Спускайся под общежитие. За поворотом засада.");
  }
  if(s.chapter==4&&s.stage==2)if(!G25.live)awardGun(BUCK);
  if(!old&&unlocked(RIFLE))if(!G25.live)awardGun(RIFLE);
  stopover(s.stage);return;
 }
 scene(2*(s.chapter-4)+1);save(0);notice=0;
}
// The odometer for the current conversation travels with the save.
static float until;
static void passenger15(float dt){
 if(field24()||page!=1||s.progress[2]>=13||s.hurt>0||s.hold>0||gameTime<until)return;
 int c=s.chapter;
 if((c==4&&s.stage<2)||((c==7||c==8||c==9)&&!s.stage)||(c==11&&s.stage<2))return;
 s.progress[2]+=dt;
}
