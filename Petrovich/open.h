// Lots follow local street tangents. World/local transforms also serve doors and collision.
typedef struct {float x,y,f,c,t,deg;int row,wire;} Lot;
static Lot lots[100];
static int district,danil26,hall26;
static int solid(float,float);
static const W *feedback;
static float until;
static float localX(Lot l,float x,float y){return (x-l.x)*l.c+(y-l.y)*l.t;}
static float localY(Lot l,float x,float y){return (y-l.y)*l.c-(x-l.x)*l.t;}
static float entryX(Lot l,float d){return l.x+d*l.f*l.t;}
static float entryY(Lot l,float d){return l.y-d*l.f*l.c;}
static float poleY(Lot l){return avenue(l.row,l.x-6*l.f)+6*l.f;}
static void grade13(){
 static float weight[237][281];
 for(int j=0;j<237;j++)for(int i=0;i<281;i++){weight[j][i]=0;relief[j][i]=hillside(i*2-232,j*2-236);}
 for(int n=0;n<100;n++){
  Lot l=lots[n];float z=hillside(l.x,l.y);
  for(int j=(int)((l.y+236)/2)-9;j<=(int)((l.y+236)/2)+9;j++)
  for(int i=(int)((l.x+232)/2)-9;i<=(int)((l.x+232)/2)+9;i++){
   float x=i*2-232,y=j*2-236;
   float a=ab(localX(l,x,y))-8,b=ab(localY(l,x,y))-7;
   float w=smooth13((a>b?a:b)/8);
   // An overlapping yard may blend shoulders but never displace a foundation.
   if(w>=1||weight[j][i]>=1)continue;
   float t=(1-w)*(1-w),prev=weight[j][i];
   relief[j][i]=(1-t)*relief[j][i]+t*(z*(1-prev)+relief[j][i]*prev);
   weight[j][i]=prev+(1-prev)*t;
   if(w<=0)relief[j][i]=z;
  }
 }
}
static int reserved13(float x,float y){
 if(s.chapter==4)return ab(y-ponura(x))<bank(x)+15||(ab(y+80)<13&&ab(x-96)<16)||(ab(y)<13&&x>-14&&x<26);
 if(ab(y-channelY())<21)return 1;
 if(ab(y)<14&&x>-18&&x<121)return 1;
 if(ab(y+40)<13&&ab(x)<32)return 1;
 if(ab(y+80)<13&&ab(x-96)<32)return 1;
 if(ab(y-80)<13&&ab(x)<32)return 1;
 for(int k=-3;k<=5;k++)if(ab(x-48*k)<15){
  for(int j=-1;j<=2;j++)if(ab(y-80*j)<14)return 1;
 }
 return 0;
}
static float core15(float x,float y){
 float dx=(x-48)*.84;
 return dx*dx+y*y;
}
static void plan(){
 if(district==s.chapter)return;
 district=s.chapter;
 for(int i=0;i<100;i++){
  if(s.chapter==10){
   int row=i/20,col=i%20,f=row%2?1:-1;
   float x=-179+24*col,y=-179+row*40;
   if(row==2)y=-96;else if(row==1||row==3)y+=3*sn(i*32.1);
   if(!row&&ab(x-46)>40&&col%3!=1){y=16;row=4;f=1;}
   lots[i]=(Lot){x,y,f,1,0,0,(row+1)/2-2,-1};continue;
  }
  U h=mixBits(109*s.chapter+i*2371);
  for(int attempt=0;;attempt++){
   h=mixBits(h+113+attempt);int f=h&1?1:-1,row=(h>>2)%5-2;
   float x=-173+(int)((h>>6)%442);
   int side=(h>>20)%10;
   float setback=(URBAN?13:15)+((h>>16)%(URBAN?13:20));
   if(side<2)setback+=9;
   if(s.chapter==4){
    x=-169+24*(int)((h>>7)%19)+(int)(h%9)-4;
    setback=14+(h>>13)%12;
    if(attempt>350){x=-174+(int)((h>>6)%440);setback=13+((h>>16)%18);}
   }
   float y=avenue(row,x)+f*setback;
   if(i<48&&attempt<240&&core15(x,y)>13900)continue;
   if(attempt<110&&(!link13(0,row,x)||(!i&&row!=0)))continue;
   if(x< -177||x>273||ab(y)>183||reserved13(x,y))continue;
   int ok=1;
   for(int k=-4;k<=6;k++)if(attempt<2500&&lane(k)&&link13(1,k,y)&&ab(x-sideStreet(k,y))<11){ok=0;break;}
   if(!ok)continue;
   int center=core15(x,y)<14500;
   for(int k=0;k<i;k++)if(ab(x-lots[k].x)<(center||s.chapter==4?22:attempt<900?29:26)&&ab(y-lots[k].y)<(center||s.chapter==4?19:attempt<900?24:21)){ok=0;break;}
   if(!ok)continue;
   float a=cap(angle(10,avenue(row,x+5)-avenue(row,x-5)), -.31,.31)+((int)(h%13)-6)*.012;
   if(s.chapter==4&&i!=3)a+=.12*sn(i*13.72);if(i==42)a=0;
   lots[i]=(Lot){x,y,f,cs(a),sn(a),a*57.29578,row,-1};
   break;
  }
 }
 for(int i=0;i<100;i++){
  Lot *l=&lots[i];float best=72;
  for(int j=0;j<100;j++){
   float d=lots[j].x-l->x;
   if(d>0&&d<best&&lots[j].row==l->row&&lots[j].f==l->f){l->wire=j;best=d;}
  }
 }
 grade13();
 float near=9999,dorm=9999;danil26=-1;hall26=-1;
 for(int i=0;i<100;i++){
  Lot l=lots[i];float x=entryX(l,8),y=entryY(l,8);
  float d=dist(x-7,y-1),q=dist(x-(s.chapter==9?96:-48),y-80);
  if(q<dorm){dorm=q;hall26=i;}
  if(i!=3&&d<near&&!solid(x,y)){near=d;danil26=i;}
 }
}
static int kind(int i){
 if(s.chapter==4&&(i==3||i==danil26))return 0;
 if((s.chapter==6||s.chapter==9)&&i==hall26)return 3;
 U seed=mixBits(i+917*s.chapter);float d=core15(lots[i].x,lots[i].y);
 if(d>20800&&seed%6!=1)return 0;
 if(d<11200)return 1+seed%3;
 return seed%4;
}
static int beacon(int i){return i==14||i==63||i==89;}
static int stations(){return !!(s.used[14]&4)+!!(s.used[63]&4)+!!(s.used[89]&4);}
static int amenity(int i){return mixBits(i*17+s.chapter*23)%3;}
static float yardX(int i){return lots[i].x+10*lots[i].f;}
static float yardY(int i){return lots[i].y-4*lots[i].f;}
static void say(const W *str){feedback=str;until=gameTime+3.4f;}
// The quest marker remains on the accessible side of each parked vehicle.
typedef struct {int mesh;float x,y,heading;} Vehicle;
static Vehicle transport16(){
 switch(s.chapter){
 case 4:return (Vehicle){53,12,2.86,180};
 case 5:return (Vehicle){91,9,3.8,0};
 case 6:return (Vehicle){92,54,s.stage>=2?-10:-4,0};
 case 10:return (Vehicle){91,10,-3.8,0};
 case 11:return (Vehicle){91,94,3,0};
 default:return (Vehicle){0};
 }
}
static float wreckX18(int j){return j==0?25:j==1?-29:72;}
static float wreckY18(int j){return avenue(0,wreckX18(j))+(j==1?1:-1)*(laneWidth(0)-1.12);}
static int wreck18(int j){return roadside(0,wreckX18(j))&&!water(wreckX18(j),wreckY18(j));}
static int cover18(float x,float y){
 if(below22())return 0;
 Road18 *r=&s.road;
 if(!r->mode||r->mode==3)return 0;
 return (ab(x-r->x+2)<1.22&&ab(y-r->y-1.5)<.58)||(ab(x-r->x-2)<1.22&&ab(y-r->y+1.5)<.58);
}
static int wing26(int i){
 if(!G25.live)return 0;
 if(s.chapter==4)return i==3?55:i==danil26?56:0;
 return (s.chapter==6||s.chapter==9)&&i==hall26?54:0;
}
static int fence26(int i){return G25.live&&(s.chapter==4||s.chapter==5||s.chapter==10)&&i%3==0;}
static int structure14(float x,float y){
 if(below22())return rock22(x,y);
 for(int i=0;i<3;i++)if(ab(x-wreckX18(i))<2.54&&ab(y-wreckY18(i))<1.26&&wreck18(i))return 1;
 Vehicle car=transport16();
 if(car.mesh&&ab(x-car.x)<(car.mesh==53?2.48:3.86)&&ab(y-car.y)<(car.mesh==53?1.27:1.38))return 1;
 if((s.chapter==7&&ab(x-144)<1.2&&ab(y+71)<1.2)||(s.chapter==10&&ab(x-40)<1.2&&ab(y-27)<1.2))return 1;
 if(s.chapter==5||s.chapter==8||s.chapter==11){
  float a=ab(x-(s.chapter==11?96:0)),b=ab(y-(s.chapter==8?80:s.chapter==11?-80:-40));
  if(b<1.09&&a>4.65&&a<14.2)return 1;
  if(s.stage<2&&s.chapter!=8&&b<.34&&a<4.2)return 1;
 }
 for(int i=0;i<100;i++){
  Lot l=lots[i];float a=ab(x-l.x),b=(y-l.y)*l.f;
  if(a>14||ab(b)>13)continue;
  a=ab(localX(l,x,y));b=localY(l,x,y)*l.f;
  int wing=wing26(i);
  if(wing&&b>5&&b<(wing==54?10.3:wing==55?8.6:9.9)&&a<(wing==54?7.2:3.3))return 1;
  if(fence26(i)&&ab(localX(l,x,y)-8.55)<2.06&&ab(b)<.33)return 1;
  if(a<6.26&&b>-5.26&&b<5.26){
   if(b<-4.48)return a>.89||!(s.used[i]&1);
   float u=localX(l,x,y);
   if(G25.live){
    if(u< -3.72&&b<-.18)return 1;
    if(u>3.44&&b< -2.96)return 1;
    if((i==danil26&&s.chapter==4)&&ab(u-.4)<.91&&b>2.66)return 1;
   }
   if(u>3.15&&u<4.37&&ab(b)<1.64)return 1;
   if(u< -2.63&&u> -4.18&&ab(b-1.6)<1.27)return 1;
   return a>4.52||b>3.65;
  }
  if(amenity(i)==2 ? (ab(x-yardX(i))<2.43&&ab(y-yardY(i))<1.38):dist(x-yardX(i),y-yardY(i))<.94)return 1;
  if(dist(x-l.x+6*l.f,y-poleY(l))<.38)return 1;
  if(dist(x-l.x+9*l.f,(y-l.y)*l.f+3)<.52||dist(x-l.x-3,y-l.y-9)<.52)return 1;
 }
 return 0;
}
static int solid(float x,float y){return water(x,y)||structure14(x,y)||cover18(x,y);}
static int clearLine(float x,float y){
 float z=altitude(s.x,s.y)+s.z,end=altitude(x,y)+1.4;
 float dx=x-s.x,dy=y-s.y;int n=1+(int)(dist(dx,dy)*3);
 for(int j=1;j<n;j++){
  float t=(float)j/n,u=s.x+dx*t,v=s.y+dy*t;
  if(structure14(u,v)||altitude(u,v)+(cover18(u,v)?1.16:0)>z+(end-z)*t)return 0;
 }
 return 1;
}
#include "life15.h"
static const W *scrap(int i){
 if(beacon(i)||i%3==0)return paper15();
 switch((i+s.chapter)%8){
 case 0:return L"Записка. «Коля, ключ у соседей. Соседи уехали. Не знаю, что ещё сказать»."; 
 case 1:return L"На чеке за хлеб чужим почерком дописано «Двое до поворота. Денег не брать».";
 case 2:return L"В тетради механика последняя запись. «Петровичу за стартер я всё ещё должен».";
 case 3:return L"Кто-то обвёл на карте просёлок и подписал «После дождя только пешком».";
 case 4:return L"Объявление. «Водителям с полным баком просьба не хвастаться».";
 case 5:return L"На обороте фотографии «Первое лето на море. Ещё поедем».";
 case 6:return L"Список покупок. Спички, свечи, батарейки. Ниже детским почерком «И коту еды».";
 default:return L"Под стопкой газет лежит старый билет. Маршрут тот же, что у Данила.";
 }
}
#include "cabin14.h"
static int darkCabin(){int i=cabin();return i>=0&&(s.used[i]&32);}
static const W *useLot(int act){
 if(below22())return 0;
 Goal g=goal();if(range(g.x,g.y)<=3.1)return 0;
 for(int i=0;i<100;i++){
  Lot l=lots[i];B *v=s.used+i;
  if(ab(s.x-l.x)>14||ab(s.y-l.y)>9)continue;
  if(range(entryX(l,4.9),entryY(l,4.9))<2.45){
   if(*v&16)return L"B    Снять засов";
   if(act){
    if((*v&1)&&ab(localY(l,s.x,s.y)+4.9*l.f)<.55)say(L"Отойди от порога на шаг.");
    else {*v^=1;queue20(field20[(*v&1)?34:35],ENV20,.87,.7,0);}
   }
   return *v&1?L"E    Закрыть дверь":wing26(i)==55?L"E    Дом Петровича":wing26(i)==56?L"E    Дом Данила":wing26(i)==54?L"E    Общежитие, вахта":L"E    Открыть дверь";
  }
  if((!beacon(i)||(*v&4))&&(*v&1)&&ab(localX(l,s.x,s.y)-3.4)<1.32&&ab(localY(l,s.x,s.y))<1.04){
   if(s.run.visited[i])return L"Уже осмотрено";
   int k=kind(i);
   if(act){
    s.run.visited[i]=1;queue20(field20[k==1?37:36],ENV20,.9,.8,0);
    if(k==0){s.energy=100;say(L"В термосе ещё тёплый чай. Выносливость восстановлена.");}
    if(k==1){s.kits++;say(L"В нижнем отделении нашлась перевязочная сумка.");}
    if(k==2){BTL.parts+=2;say(L"В ящике мастера две подходящие детали.");}
    if(k==3){TR.support++;say(L"В журнале дежурного частота патруля. Данил отвлечёт одного.");}
   }
   return k==0?L"E    Налить чай":k==1?L"E    Открыть медицинский шкаф":k==2?L"E    Разобрать запчасти":L"E    Изучить журнал дежурного";
  }
  if(range(l.x,l.y)<2.35){
   if(*v&2)return L"Ящик пуст";
   if(act){
    *v|=2;sound(4);
    if(occupied(i)){
     *v|=64;s.mag[1]++;supplies(9);s.cool[1]=3;
     say(L"Хозяйка. Там всё, что у меня было! Соседи уже позвали охрану.");
     return L"Припасы забраны";
    }
    s.essence++;BTL.parts+=2;
    if(TR.full){
     TR.searches++;BTL.parts+=level25(4,2);
     if(unlocked(3)){int *q=BTL.gun==3?&s.spare:reserve25(3);*q=cap(*q+14,0,150);}
     if(unlocked(4)&&TR.searches%3==0){int *q=BTL.gun==4?&s.spare:reserve25(4);*q=cap(*q+1,0,5);}TR.practice[4]++;
     for(int j=0;j<3;j++)if(unlocked(j)){
      int *stock=j==BTL.gun?&s.spare:&BTL.box[j];
      if(*stock<(j==2?32:100))*stock=cap(*stock+(j==2?2+TR.more[1]/2:(j?10:7)+TR.more[1]+2*level25(4,1)),0,j==2?32:100);
     }
     if(kind(i)<2)s.kits++;
     if(kind(i)==1)s.essence++;
     if(!(TR.searches%4)&&BTL.grenades<4)BTL.grenades++;
     say(kind(i)<2?L"Боезапас, аптечка и материалы.":L"Патроны для доступного оружия, две детали и материал.");
    }else if(ARMED&&kind(i)>=2){supplies(12);say(L"Тайник. Материалы +1, детали +2 и боезапас.");}
    else{s.kits++;if(kind(i)==1)s.essence++;say(kind(i)==1?L"Медпункт. Аптечка, материалы +2 и детали +2.":L"Аптечка, материалы +1 и детали +2.");}
   }
   return occupied(i)?L"E    Забрать чужое     T / J    Помочь семье":L"E    Обыскать ящик";
  }
  if(beacon(i)&&dist(localX(l,s.x,s.y)-2.7,localY(l,s.x,s.y)-2*l.f)<2.3){
   if(*v&4)return L"Сигнал передан";
   if(act){*v|=4;sound(4);
    if(stations()==3){s.route|=1<<(s.chapter-2);say(L"Данил принял координаты. Ещё один человек в автобусе.");}
    else say(L"Есть сигнал. Остальные передатчики отмечены на карте.");
   }
   return L"E    Настроить передатчик";
  }
  if(ab(localX(l,s.x,s.y))<4.65&&ab(localY(l,s.x,s.y))<3.8&&ab(localX(l,s.x,s.y))>3.1){
   if(act)say(scrap(i));
   return L"E    Прочитать записку на полке";
  }
  if(range(yardX(i),yardY(i))<3.25){
   int a=amenity(i);
   if(a==2&&(*v&8))return L"Машина осмотрена";
   if(act){
    if(!a){s.hp=cap(s.hp+25,0,130);say(L"Вода из колодца восстановила здоровье.");}
    if(a==1){s.energy=100;say(L"Погрелся у костра. Силы восстановлены.");}
    if(a==2){*v|=8;if(ARMED){s.spare+=8;BTL.parts+=2;say(L"В бардачке восемь патронов и две детали.");}else{s.kits++;say(L"Забрал автомобильную аптечку.");}}
    sound(4);
   }
   return !a?L"E    Напиться из колодца":a==1?L"E    Отдохнуть у костра":L"E    Обыскать машину";
  }
 }
 if(s.chapter!=4&&range(s.chapter==11?93:7,s.chapter==11?1:-2)<2.8){
  if(act)say(stations()==3?L"Данил. «Все три сигнала слышал. Человека забрал. Поехали, Петрович!»":L"Данил. «В домах остались три передатчика. Дай сигнал с каждого, я найду человека».");
  return L"E    Спросить Данила о выживших";
 }
 if(s.x<-190||s.x>286||ab(s.y)>198)return L"Край района. Дальше дорога перекрыта.";
 return 0;
}

static void recoverPosition(){
 plan();
 if(below22()&&rock22(s.x,s.y)){
  s.x=s.stage==1?96:192;s.y=s.yaw=s.pitch=0;torch=1;
  s.road=empty.road;BTL.phase=0;for(int i=0;i<16;i++)UTS[i].hp=0;
 }
 if(!solid(s.x,s.y))return;
 for(int r=1;r<80;r++)for(int j=0;j<32;j++){
  float x=cap(s.x+.42*r*cs(j*.19635),-192,288),y=cap(s.y+.42*r*sn(j*.19635),-200,200);
  if(!solid(x,y)){s.x=x;s.y=y;return;}
 }
}
