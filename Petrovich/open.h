// One lot on each side of the road, five east-west roads.
typedef struct {float x,y,f;} Lot;
static Lot lots[100];
static int district;
static const W *feedback;
static float until;
static void plan(){
 if(district==s.chapter)return;
 district=s.chapter;
 for(int i=0;i<100;i++){
  int f=i%2?-1:1;
  U h=(i+111*s.chapter)*2654435761u;h^=h>>16;
  int row=i/20-2;float x=-168+48*(i/2%10)+(int)(h%15)-7;
  float road=avenue(row,x);
  float setback=(URBAN?13:15)+(int)((h>>8)%(URBAN?6:10));
  float y=road+f*setback;
  if(channelY()<300&&ab(y-channelY())<16)y=channelY()+(y<channelY()?-16:16);
  lots[i]=(Lot){x,y,f};
 }
}
static int kind(int i){return (i*7+s.chapter*3+i/10)%4;}
static int beacon(int i){return i==14||i==63||i==89;}
static int stations(){return !!(s.used[14]&4)+!!(s.used[63]&4)+!!(s.used[89]&4);}
static int amenity(int i){return (i/2+i+s.chapter)%3;}
static float yardX(int i){return lots[i].x+10*lots[i].f;}
static float yardY(int i){return lots[i].y-4*lots[i].f;}
static void say(const W *str){feedback=str;until=gameTime+3.4f;}
static int solid(float x,float y){
 if(water(x,y))return 1;
 if((s.chapter==7&&ab(x-144)<1.2&&ab(y+71)<1.2)||(s.chapter==10&&ab(x-46)<1.2&&ab(y-9)<1.2))return 1;
 if(s.chapter==5||s.chapter==8||s.chapter==11){
  float a=ab(x-(s.chapter==11?96:0)),b=ab(y-(s.chapter==8?80:s.chapter==11?-80:-40));
  if(b<1.09&&a>4.65&&a<14.2)return 1;
  if(s.stage<2&&s.chapter!=8&&b<.34&&a<4.2)return 1;
 }
 for(int i=0;i<100;i++){
  Lot l=lots[i];float a=ab(x-l.x),b=(y-l.y)*l.f;
  if(a>14||ab(b)>13)continue;
  if(a<6.26&&b>-5.26&&b<5.26){
   if(b<-4.48)return a>.89||!(s.used[i]&1);
   return a>4.52||b>3.65;
  }
  if(amenity(i)==2 ? (ab(x-yardX(i))<2.43&&ab(y-yardY(i))<1.38):dist(x-yardX(i),y-yardY(i))<.94)return 1;
  if(dist(x-l.x+6*l.f,y-avenue(i/20-2,l.x-6*l.f)-6*l.f)<.38)return 1;
  if(dist(x-l.x+9*l.f,b+3)<.52||dist(x-l.x-3,b-9)<.52)return 1;
 }
 return 0;
}
static int clearLine(float x,float y){
 float dx=x-s.x,dy=y-s.y;int n=1+(int)(dist(dx,dy)*3);
 for(int j=1;j<n;j++)if(solid(s.x+dx*j/n,s.y+dy*j/n))return 0;
 return 1;
}
static const W *scrap(int i){
 switch((i+s.chapter)%8){
 case 0:return L"Записка. «Коля, ключ у соседей. Соседи уехали. Не знаю, что ещё сказать»."; 
 case 1:return L"На чеке за хлеб чужим почерком дописано «Двое до поворота. Денег не брать».";
 case 2:return L"В тетради механика последняя запись. «Петровичу за стартер я всё ещё должен».";
 case 3:return L"Кто-то обвёл на карте просёлок и подписал «После дождя только пешком».";
 case 4:return L"Объявление. «Водителям с полным баком просьба не хвастаться».";
 case 5:return L"На обороте фотографии «Первое лето на море. Ещё поедем».";
 case 6:return L"Список покупок. Спички, свечи, батарейки. Ниже детским почерком «И коту еды».";
 default:return L"Под стопкой газет лежит старый билет. Маршрут тот же, что у Нины.";
 }
}
static const W *useLot(int act){
 Goal g=goal();if(range(g.x,g.y)<=3.1)return 0;
 for(int i=0;i<100;i++){
  Lot l=lots[i];B *v=s.used+i;
  if(ab(s.x-l.x)>14||ab(s.y-l.y)>9)continue;
  if(range(l.x,l.y-4.9*l.f)<2.45){
   if(act){
    if((*v&1)&&ab(s.y-l.y+4.9*l.f)<.55)say(L"Отойди от порога на шаг.");
    else {*v^=1;sound(2);}
   }
   return *v&1?L"E    Закрыть дверь":L"E    Открыть дверь";
  }
  if(range(l.x,l.y)<2.35){
   if(*v&2)return L"Ящик пуст";
   if(act){
    *v|=2;sound(4);
    if(ARMED&&kind(i)>=2){s.spare+=18;say(L"Нашёл в ящике 18 патронов.");}
    else{s.kits+=1+(kind(i)==1);say(kind(i)==1?L"Медпункт. Взял две аптечки.":L"Взял аптечку. Для лечения нажми H.");}
   }
   return L"E    Обыскать ящик";
  }
  if(beacon(i)&&range(l.x+2.7,l.y+2*l.f)<2.3){
   if(*v&4)return L"Сигнал передан";
   if(act){*v|=4;sound(4);
    if(stations()==3){s.route|=1<<(s.chapter-2);say(L"Нина приняла координаты. Ещё один человек в автобусе.");}
    else say(L"Есть сигнал. Остальные передатчики отмечены на карте.");
   }
   return L"E    Настроить передатчик";
  }
  if(ab(s.x-l.x)<4.65&&ab(s.y-l.y)<3.8&&ab(s.x-l.x)>3.1){
   if(act)say(scrap(i));
   return L"E    Прочитать записку на полке";
  }
  if(range(yardX(i),yardY(i))<3.25){
   int a=amenity(i);
   if(a==2&&(*v&8))return L"Машина осмотрена";
   if(act){
    if(!a){s.hp=cap(s.hp+25,0,130);say(L"Вода из колодца восстановила здоровье.");}
    if(a==1){s.energy=100;say(L"Погрелся у костра. Силы восстановлены.");}
    if(a==2){*v|=8;if(ARMED){s.spare+=12;say(L"В бардачке нашёл 12 патронов.");}else{s.kits++;say(L"Забрал автомобильную аптечку.");}}
    sound(4);
   }
   return !a?L"E    Напиться из колодца":a==1?L"E    Отдохнуть у костра":L"E    Обыскать машину";
  }
 }
 if(s.chapter!=4&&range(s.chapter==11?93:7,s.chapter==11?1:-2)<2.8){
  if(act)say(stations()==3?L"Нина. «Все три сигнала слышала. Человека забрала. Поехали, Петрович!»":L"Нина. «В домах остались три передатчика. Дай сигнал с каждого, я найду человека».");
  return L"E    Спросить Нину о выживших";
 }
 if(s.x<-190||s.x>286||ab(s.y)>198)return L"Край района. Дальше дорога перекрыта.";
 return 0;
}

static void recoverPosition(){
 plan();if(!solid(s.x,s.y))return;
 for(int r=1;r<80;r++)for(int j=0;j<32;j++){
  float x=cap(s.x+.42*r*cs(j*.19635),-192,288),y=cap(s.y+.42*r*sn(j*.19635),-200,200);
  if(!solid(x,y)){s.x=x;s.y=y;return;}
 }
}
