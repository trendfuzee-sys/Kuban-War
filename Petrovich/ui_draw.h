#define PAPER 0xfff4db
#define INK 0x0a1013
#define AMBER 0xeeb873
#define RED 0xf47d60
#define PALE 0xb9c9c7
static void txt(float x,float y,float h,U c,const W *str,int bold,float scale){
 glEnable(TEX);glBindTexture(TEX,80+bold);color(c,255);glBegin(7);
 for(;*str;str++){
  int k=*str;if(k>=1040&&k<=1103)k-=848;else if(k==1105)k=184;else if(k==1025)k=168;else if(k==8212)k=151;else if(k==8211)k=150;else if(k>255)k=63;
  float u=(k%16)/16.f,v=(k/16)/16.f,a=x-3*h*scale/44,b=y-h*.23f,r=a+h*scale*64/44,t=b+h*64/44;
  glTexCoord2f(u,v);glVertex3f(a,b,0);glTexCoord2f(u+.0625,v);glVertex3f(r,b,0);
  glTexCoord2f(u+.0625,v+.0625);glVertex3f(r,t,0);glTexCoord2f(u,v+.0625);glVertex3f(a,t,0);
  x+=widths[bold][k]*scale*h/44;
 }
 glEnd();glDisable(TEX);
}
#define title(x,y,h,c,t) txt(x,y,h,c,t,1,.87)
#define body(x,y,h,c,t) txt(x,y,h,c,t,0,.94)
static void figure(float x,float y,int h,U c,int n){
 W buf[12];int i=11;buf[i]=0;do{buf[--i]='0'+n%10;n/=10;}while(n);title(x,y,h,c,buf+i);
}
static void grad(float x,float y,float w,float h,U c,int a,int b,int vertical){
 glBegin(7);color(c,a);glVertex3f(x,y,0);color(c,vertical?a:b);glVertex3f(x+w,y,0);
 color(c,b);glVertex3f(x+w,y+h,0);color(c,vertical?b:a);glVertex3f(x,y+h,0);glEnd();
}
#include "brass.h"
static float intro(float delay){return opt[8]?ease((age-delay)*4.5f):1;}
static const W *menuText(int i){
 if(arena20&&((page==2&&i==1)||(page==3&&!i)))return L"Начать арену заново";
 if(page==3)return i==0?L"С контрольной точки":i==1?L"Быстрая загрузка":i==2?L"Главное меню":L"Выйти на рабочий стол";
 return i==0?L"Продолжить":i==1?(page?L"Сохранить":L"Новая игра"):i==2?L"Быстрая загрузка":i==3?L"Настройки":i==4?L"Управление":page?L"Главное меню":L"Выйти из игры";
}
static const W *setting(int i){
 return i==0?L"Сложность новой игры":i==1?L"Чувствительность мыши":i==2?L"Угол обзора":i==3?L"Яркость":i==4?L"На весь экран":i==5?L"Музыка":i==6?L"Звуковые эффекты":i==7?L"Инверсия мыши по вертикали":i==8?L"Анимации интерфейса":i==9?L"Прицел":i==10?L"Сбросить настройки":L"Назад";
}
static const W *level(int i){return i==0?L"Прогулка":i==1?L"Обычная":i==2?L"Тяжёлая":i==3?L"Выживание":L"Кошмар";}
static void focusBar(){
 float y=topRow()+(opt[8]?slide:sel)*rowStep();
 grad(leftRow(),y,rowWidth(),rowStep()-5,0xb68049,132,0,0);
 grad(leftRow(),y,rowWidth(),1,AMBER,180,0,0);
 rect(leftRow(),y+7,3,rowStep()-18,AMBER,255);
}
static const W *extra(int k){
 return k==11?L"Масштаб интерфейса":k==12?L"Непрозрачность интерфейса":k==13?L"Мини-карта":k==14?L"Покачивание при ходьбе":k==15?L"Наклон в поворотах":k==16?L"Прыжки и приземление":k==17?L"Дыхание":k==18?L"Движение рук и реакция на урон":k==19?L"Расширение обзора при беге":L"Размытие при повороте";
}
static void settings(){
 rect(0,0,1280,720,INK,201);plate(178,26,924,669,0x172327,240);
 for(int i=0;i<3;i++){
  int x=220+280*i;U c=advanced==i?AMBER:PALE;
  if(advanced==i)grad(x,42,276,54,0x714c2c,72,168,1);
  title(x+22,59,19,c,i==0?L"ОСНОВНЫЕ":i==1?L"КАМЕРА И ИНТЕРФЕЙС":L"ЗВУК");
  rect(x,96,276,advanced==i?3:1,c,advanced==i?255:82);
 }
 focusBar();
 if(advanced==2){
  static const W *names[]={L"Общая громкость",L"Музыка",L"Оружие и бой",L"Окружение",L"Шаги",L"Интерфейс"};
  body(245,116,15,PALE,L"Перетаскивайте ползунок мышью или меняйте громкость стрелками.");
  for(int i=0;i<6;i++){
   float y=topRow()+rowStep()*i+21;int v=opt[21+i];U c=sel==i?AMBER:PAPER;
   title(245,y,20,c,names[i]);
   int muted=!opt[21]||(i==1&&!opt[5])||(i>=2&&i<=4&&!opt[6]);
   rect(542,y+6,400,7,0x425257,255);rect(542,y+6,4*v,7,muted?RED:sel==i?AMBER:GREEN,255);
   for(int j=0;j<=10;j++)rect(542+j*40,y+17,1,4,PALE,145);
   rect(538+4*v,y-2,8,23,c,255);figure(974,y,18,c,v);title(1014,y,17,c,L"%");
  }
  title(245,573,19,PAPER,L"Назад");
  title(542,573,16,ready21?GREEN:PALE,ready21?L"МУЗЫКАЛЬНЫЙ ПАКЕТ":L"ВСТРОЕННАЯ МУЗЫКА");
  if(ready21){figure(908,572,17,AMBER,request21+1);body(944,573,15,PALE,extended26?L"/ 23":L"/ 12");}
  if(!opt[5]||!opt[6])body(245,613,15,RED,L"В основных настройках отключена музыка или эффекты.");
  body(222,657,15,PALE,L"TAB   Вкладки     ENTER   Проба эффекта     0   Сброс звука     ESC   Назад");
  return;
 }
 for(int i=0;i<13;i++){
  int y=topRow()+rowStep()*i+9,j=i+11*advanced;U c=sel==i?AMBER:PAPER;
  title(245,y,18,c,i==12?L"Назад":i==11?(advanced?L"Основные настройки":L"Камера и интерфейс"):i==10?(advanced?L"Сбросить настройки":L"Качество окружения"):advanced?extra(j):setting(i));
  if(j>20||i>=11)continue;
  title(660,y,18,c,L"<");title(1010,y,18,c,L">");
  int o=opt[j];
  if(!j)title(783,y,18,c,level(o));
  else if(j==10)title(783,y,18,c,o==0?L"Низкое":o==1?L"Среднее":o==2?L"Высокое":L"Ультра");
  else if(ceiling(j)>1){
   int v=j==1?25+15*o:j==2?75+5*o:j==11?80+10*o:j==12?40+15*o:o*25;
   rect(705,y+7,189,5,0x39464a,255);rect(705,y+7,189.f*o/ceiling(j),5,c,255);
   figure(920,y,18,c,v);title(959,y,17,c,j==2?L"°":L"%");
  }else title(795,y,18,c,o?L"Вкл.":L"Выкл.");
 }
 body(222,662,15,PALE,L"TAB   Вкладки      A / D   Изменить      W / S   Выбрать      0   Сбросить      ESC   Назад");
}
static void helpRow(int j,const W *k,const W *t){
 int x=j<7?177:662,y=160+(j%7)*54;
 title(x,y,17,AMBER,k);body(x+144,y,18,PAPER,t);
}
static void controls(){
 rect(0,0,1280,720,INK,210);plate(123,59,1034,602,0x172327,240);
 title(176,85,36,PAPER,L"УПРАВЛЕНИЕ");rect(176,136,922,1,PALE,80);
 body(177,565,15,AMBER,L"В доме     B   Засов       Y   Свет       T   Отдать аптечку       J   Отдать 10 патронов       F2   Изгиб экрана");
 body(177,534,17,GREEN,L"I    Рюкзак     K    Навыки     N    Журнал       V    Осмотреть оружие       C    Подкат       L    Фонарь");helpRow(0,L"W A S D",L"Движение");helpRow(1,L"SHIFT",L"Бег / распахнуть дверь");helpRow(2,L"CTRL",L"Присесть");helpRow(3,L"Пробел",L"Прыжок / через ограду");
 helpRow(4,L"E",L"Действие / удержать у цели");helpRow(5,L"H",L"Аптечка");helpRow(6,L"TAB",L"Удерживать карту");
 helpRow(7,L"ЛКМ / ПКМ",L"Огонь / прицеливание");helpRow(8,L"R / F",L"Зарядить / быстро сменить");helpRow(9,L"Q",L"Добить    G  Граната    1–6  Оружие");
 helpRow(10,L"F5",L"Быстрое сохранение");helpRow(11,L"F8 / F9",L"Контрольная точка / загрузка");helpRow(12,L"F1",L"Скрыть интерфейс");helpRow(13,L"ESC",L"Пауза");
 focusBar();title(194,602,20,AMBER,L"Назад");
}
static void modal(){
 rect(0,0,1280,720,INK,184);plate(310,213,660,310,0x172327,249);rect(310,213,660,3,AMBER,255);
 title(355,255,31,PAPER,confirm==1?L"Новая игра?":confirm==2?L"Вернуться в меню?":L"Завершить игру?");
 body(355,313,18,PALE,confirm==1?L"Контрольная точка будет заменена.":!page?L"Игра закроется.":L"Несохранённый прогресс будет потерян.");
 focusBar();title(380,389,20,sel?PAPER:AMBER,L"Отмена");
 title(380,445,20,sel?AMBER:PAPER,confirm==1?L"Начать заново":confirm==2?L"Вернуться в меню":L"Выйти из игры");
}
static void home(){
 grad(0,0,1280,720,0x06161a,135,0,1);grad(0,410,1280,310,0x050e10,0,220,1);
 grad(0,0,945,720,0x051317,255,0,0);grad(0,0,595,720,0x051317,246,0,0);
 grad(0,0,610,720,0x071010,190,0,0);
 grad(465,0,150,720,INK,120,0,0);embroidery(26,0,720);
 if(!page){
  for(int j=0;j<52;j++){
   float t=phase06(j*.613f+(opt[8]?elapsed*.065f:0));
   rect(555+phase06(j*.756f)*688+18*sn(7*t+j),714-510*t,j%3+1,2,AMBER,140*sn(t*3.14));
  }
  chapterBadge(97,57);title(131,49,17,AMBER,L"ВОЙНА ЗА КУБАНЬ");
  txt(72,89,78,0x100d0b,L"БЕЗ НОМЕРА",1,.77);
  txt(69,87,78,0x8c633c,L"БЕЗ НОМЕРА",1,.77);
  txt(69,84,78,PAPER,L"БЕЗ НОМЕРА",1,.77);
  rect(76,173,449,1,AMBER,156);
  body(76,188,23,PALE,L"История Петровича");
  title(945,638,15,PAPER,L"НОВОТИТАРОВСКАЯ");rect(945,664,250,2,PAPER,100);
  rect(945,664,31,2,AMBER,255);body(1159,636,15,AMBER,L"3.4");
  body(675,670,13,PALE,L"УАЗ, ЛАЗ, КамАЗ, ГАЗ   /   Yo.Ri, Alt, Brout, LeroyCake   /   CC BY 4.0");
  body(675,687,13,PALE,L"FPS pistol animations  ·  Cransh, bumstrum, raimeiyonke  ·  CC BY 4.0");
 }else{
  title(75,63,17,AMBER,L"ИСТОРИЯ ПЕТРОВИЧА");title(70,101,63,PAPER,page==2?L"ПАУЗА":L"ВЫ ПОГИБЛИ");
  if(arena20){title(76,187,22,RED,L"МЯСОРУБКА");title(76,221,17,PAPER,L"ВОЛНА");figure(153,219,20,AMBER,wave20);title(225,221,17,PAPER,L"УБИТО");figure(305,219,20,AMBER,s.kills);}
  else{body(76,187,23,PAPER,episode(s.chapter));body(76,221,17,PALE,goal().text);}
 }
 focusBar();
 for(int i=0;i<countRows();i++){
  int y=topRow()+i*56+14,disabled=(!page&&!i&&!available)||(i==(page==3?1:2)&&!quick);
  float x=98+(i==sel?10:0)-35*(1-intro(i*.025f));
  title(x,y,22,disabled?0x809090:sel==i?AMBER:PAPER,menuText(i));
  if(sel==i)rect(84,y+10,9,2,AMBER,233);
 }
 if(!page){
 plate(592,456,617,75,0x231815,225);rect(592,456,4,75,RED,255);
 title(617,468,22,mx>=592&&mx<=1209&&my>=456&&my<531?AMBER:PAPER,L"F6     МЯСОРУБКА");
 body(618,499,16,PALE,L"Бесконечные волны   /   Все стволы   /   Босс в каждой волне");
 plate(592,546,617,56,0x16221f,185);
 title(617,563,16,GREEN,cacheJob?L"Подготовка районов     /     ESC    Остановить":cacheError==1?L"Нет места или доступа к папке. Проверьте диск.":cacheError==2?L"Все восемь районов подготовлены":L"P    Подготовить все районы на диске   /   +17,18 ГБ");
 if(cacheJob)rect(616,592,566,4,0x395055,255);if(cacheJob)rect(616,592,566*cacheDone/4096.f,4,AMBER,255);}
 if(notice>0)body(75,611,18,AMBER,caption(info));
 body(75,657,16,PALE,L"W / S    Выбор       ENTER    Принять       ESC    Назад");
}
#include "opening23.h"
#include "film19.h"
static void dialogue(){
 int id=s.scene-1;
 grad(0,0,1280,270,INK,219,0,1);
 if(!(id%2)){
  grad(0,0,1160,182,INK,235,0,0);rect(82,53,2,93,AMBER,198);
  title(104,51,16,AMBER,place15(id/2));
  for(int j=0;j<4;j++)body(104,82+24*j,17,PAPER,contextLine(id/2,j));
 }
 grad(0,202,1280,130,INK,0,239,1);fabric13(0,332,1280,388,0,0x0e1618,249,1);embroidery(27,332,388);grad(80,332,1100,1,AMBER,172,0,0);
 rect(80,292,5,39,AMBER,255);title(102,292,34,PAPER,line(id,0));
 for(int i=0;i<3;i++){
  float x=82-(1-intro(.045f*i))*42;
  title(x,371+67*i,16,AMBER,line(id,2*i+1));
  body(x+209,367+67*i,21,PAPER,spoken15(id,i*2+2));
  grad(x+209,408+67*i,867,1,PALE,52,0,0);
 }
 focusBar();
 if(choices())for(int i=0;i<2;i++){figure(99,587+51*i,19,AMBER,i+1);title(139,587+51*i,19,i==sel?AMBER:PAPER,line(id,7+i));}
 else title(105,616,19,AMBER,L"Продолжить       ENTER");
}
static void ending(){
 rect(0,0,1280,720,INK,224);title(92,69,18,AMBER,L"ЗА КОРДОНОМ    /    ПОСЛЕ ШТОРМА");
 title(89,118,54,PAPER,L"За пределами Кубани");
 title(92,222,22,GREEN,L"В автобусе вместе с Петровичем");figure(525,215,34,GREEN,people());
 body(92,298,21,PAPER,s.route&1?L"Трое от клуба вернулись с вами.":L"У клуба никого. На двери список эвакуированных. Дождь размыл чернила.");
 body(92,342,21,PAPER,s.route&2?L"Двое с пристани помогают Данилу выгрузить вещи.":L"Данил записал двоих с пристани в розыск.");
 if(s.mag[0]||s.mag[1]){
  body(92,382,17,GREEN,L"Жителей спасено");figure(286,379,20,PAPER,s.mag[0]);body(410,382,17,AMBER,L"Дворов разграблено");figure(614,379,20,PAPER,s.mag[1]);
 }
 body(92,420,21,AMBER,L"Флагман уничтожен. Адмирала никто не нашёл. Перемирие пока держится.");
 body(92,491,21,PAPER,L"Автобус пересёк границу края. Паша встречает людей у старой автостанции.");
 body(92,531,21,PAPER,L"Петрович не глушит мотор. В станице ещё ждут обратного рейса.");
 focusBar();title(112,636,19,AMBER,L"Вернуться в меню");
}
static void center24(float,float,float,U,const W*);
#include "radar.h"
 if(pickup25()){
  if(d<=3){plate(442,448,396,47,INK,228);title(491,462,18,PAPER,L"E     Взаимодействовать");}
  if(gameTime<until&&feedback){plate(115,519,1050,42,INK,221);body(134,530,18,PAPER,feedback);}
  return;
 }
 if(field24()){
  if(!job24()&&s.chapter<10&&!TR.wave&&d<55)body(50,121,15,PALE,L"CTRL    Подкрадись без фонаря, чтобы обойти охрану");
  int t=job24();body(50,96,16,AMBER,radio24[chapterNote24()][0]);figure(336,96,16,PAPER,TR.step/4+1);body(353,96,16,PALE,L"/ 3");
  const W *q=d>2.65?useLot(0):G25.live&&t==2&&!P27.accept?L"E    Узнать, что случилось":locked()?L"Устрани отряд у цели":TR.wave<waves24()?L"Подготовься к атаке":!t?L"E    Открыть картотеку":t==1?(printer27()?L"E    Осмотреть принтер":L"E    Проверить проводку"):t==2?L"E    Поговорить после боя":L"E    Настроить приёмник";
  if(d<16&&locked()){title(487,125,18,RED,L"Противников рядом");figure(709,124,20,PAPER,threats());}
  if(q){plate(379,456,522,44,INK,224);title(402,469,18,PAPER,q);}
  if(!G25.live&&d<=2.65&&!locked()&&(t==1||t==3)){
   float w=band24()*(t==1?1:.6);rect(417,413,450,20,INK,222);rect(417+(target24()-w)*450,413,900*w,20,GREEN,255);rect(415+450*(t==1?sweep24():TR.dial),407,4,32,PAPER,255);
  }
  if(gameTime<until&&feedback){plate(115,519,1050,42,INK,221);body(134,530,18,PAPER,feedback);}
  if(s.hurt>0)rect(0,0,1280,720,0x990d05,s.hurt*260);
  return;
 }
 int beaconNow=s.chapter==10&&s.stage==1;
 const W *p=beaconNow&&d<7?L"Защищайте маяк":d<=3.1&&!beaconNow?L"Удерживайте E":useLot(0);
 if(d<=3.1&&instruction())p=instruction();
 if((locked()||seals())&&d<7)p=0;
 if(d<=3.1&&(receiver14()||winch14()))p=0;
 if(arena20)p=0;else activity14(d);
 if(G25.live&&!locked()&&d<3.1&&s.chapter==5&&!s.stage)p=P27.club?L"Дождись Веру и мальчишек":L"E    Поговорить с Верой";
 if(G25.live&&!locked()&&d<3.1&&s.chapter==8&&s.stage==1&&!P27.bike)p=L"E    Выслушать фельдшера";
 if(G25.live&&!locked()&&below22()&&s.stage==2&&!P27.radio&&s.x>215)p=L"E    Прислушаться к стуку снизу";
 if(seals()&&d<24&&!locked()&&gameTime>=until)p=L"Расстреляйте фиолетовые печати";
 if(seals())for(int i=0;i<3;i++)if(!(BTL.final&(1<<i)))mark(runeX(i),runeY(i),2.6,0xe29cff,L"",lensNow());
 if(!locked()&&!seals()&&d<=3.1&&puzzle())for(int i=0;i<3;i++)rect(419+150*i,448,145,5,i<s.pending?GREEN:INK,255);
 if(!locked()&&!seals()&&d<=3.1&&puzzle()&&s.pending==3){
  rect(419,413,450,21,INK,225);rect(419+450*(mark19()-band19()),413,900*band19(),21,GREEN,255);
  rect(417+450*pulse19(),408,4,31,PAPER,255);
 }
 if(p){
  plate(342,456,596,44,0x172327,215);center24(640,469,17,PAPER,p);
  float limit=beaconNow?20:s.chapter==4&&s.stage==2?4:s.stage==1?2:.65f;
  rect(418,497,450*cap(s.hold/limit,0,1),3,AMBER,255);
 }
 if(gameTime>=until&&s.progress[2]>=1&&s.progress[2]<13&&s.hurt<=0&&s.hold<=0){
  int j=1+2*(int)((s.progress[2]-1)*.25f);
  grad(146,516,991,61,INK,234,157,0);rect(146,516,2,61,AMBER,222);
  title(166,524,14,AMBER,talk15(s.chapter-4,j));body(166,546,19,PAPER,talk15(s.chapter-4,j+1));
 }
 if(gameTime<until&&feedback){plate(115,519,1050,42,0x172327,220);body(134,530,18,PAPER,feedback);}
 if(notice>0){rect(36,125,234,37,INK,195);title(52,136,15,GREEN,caption(info));}
 if(s.hurt>0)rect(0,0,1280,720,0x990d05,s.hurt*260);
}
static void atlas(){
 if(key[9]){
  rect(0,0,1280,720,INK,245);plate(49,77,738,618,0x93724b,245);
  title(58,30,30,AMBER,episode(s.chapter));rect(58,86,720,600,0x263936,255);
  fabric13(58,86,720,600,0,0x405549,226,1);
  // One-metre elevation contours in the same coordinates as the roads.
  glBegin(1);color(0xdbbf87,68);
  for(int j=-198;j<200;j+=3)for(int i=-190;i<287;i+=3){
   float a=altitude(i,j)+30,b=altitude(i+3,j)+30,c=altitude(i,j+3)+30;
   float x=346+i*1.5,y=386-j*1.5;
   if((int)a!=(int)b){glVertex3f(x,y,0);glVertex3f(x,y-4.5,0);}
   if((int)a!=(int)c){glVertex3f(x,y,0);glVertex3f(x+4.5,y,0);}
  }glEnd();
  chart(346,386,1.5,0);
  if(s.chapter==7){float y=386-channelY()*1.5;rect(58,y-8,720,16,0x32789f,255);
  for(int j=-4;j<=6;j++)if(lane(j))rect(341+j*72,y-9,11,18,0xc3a275,255);}
  if(s.chapter==4){
   title(197,235,13,PAPER,L"КОММУНАРОВ");title(418,351,13,PAPER,L"ЛЕНИНА");
   title(231,466,14,0xc1f2ff,L"ПОНУРА");title(503,513,13,PAPER,L"ЗАРЕЧНАЯ");
   title(385,151,13,PAPER,L"КРАЙНЯЯ");
   for(int j=-2;j<=4;j+=3)rect(341+j*72,386-1.5*ponura(j*48)-13,10,26,AMBER,228);
  }
  body(820,517,18,GREEN,zone());
  for(int i=0;i<100;i++){
   if(below22())break;
   Lot l=lots[i];float x=346+l.x*1.5,y=386-l.y*1.5;
   glPushMatrix();glTranslatef(x,y,0);glRotatef(-l.deg,0,0,1);glTranslatef(-x,-y,0);
   rect(x-9,y-7,18,14,(s.used[i]&2)?0x516259:0xb9ae8e,255);
   rect(x-2,y+7*l.f-1,4,3,DARK,255);glPopMatrix();
   rect(344+1.5*yardX(i),384-1.5*yardY(i),5,5,amenity(i)==0?0x57b8ff:amenity(i)==1?0xf0874b:WHITE,255);
   if(occupied(i))rect(x-5,y-5,10,10,GREEN,255);
   if(beacon(i)&&!(s.used[i]&4))rect(x-6,y-6,12,12,0xd18aff,255);
  }
  Goal g=goal();rect(338+1.5*g.x,378-1.5*g.y,16,16,GOLD,255);
  float x=346+s.x*1.5,y=386-s.y*1.5;
  rect(x-6,y-6,12,12,GREEN,255);for(int i=6;i<20;i++)rect(x+i*cs(s.yaw)-1,y-i*sn(s.yaw)-1,3,3,GREEN,255);
  title(820,85,32,PAPER,L"КАРТА РАЙОНА");rect(820,123,385,1,PALE,100);
  body(820,140,19,GREEN,L"Петрович");body(820,175,19,GOLD,g.tag);figure(1040,175,19,GOLD,range(g.x,g.y));body(1090,175,19,GOLD,L"м");
  body(820,230,18,0xb9ae8e,L"Здание с припасами");
  body(820,260,18,0x57b8ff,L"Колодец");body(820,290,18,0xf0874b,L"Костёр");body(820,320,18,WHITE,L"Машина во дворе");
  title(820,392,20,0xd18aff,L"Передатчики");figure(1040,392,20,WHITE,stations());body(1065,392,20,WHITE,L"/ 3");
  body(820,437,17,WHITE,L"Передай Данилу три сигнала, чтобы");
  body(820,464,17,WHITE,L"она забрала ещё одного жителя.");
  body(820,555,18,GOLD,L"480 × 400 м");body(820,627,18,GREEN,L"Отпусти TAB, чтобы вернуться");
  return;
 }
}
#include "stars24.h"
#include "panel27.h"
static void interface(){
 if(page==1&&P27.modal){panel27();return;}
 if(page==1&&s.run.drive){if(!hideHUD)roadHUD27();return;}
 if(page==1&&G25.cut){
  int i=G25.cut;float t=G25.time;
  rect(0,0,1280,68,INK,255);rect(0,623,1280,97,INK,255);
  title(64,25,17,AMBER,storyGoal25().tag);body(1003,26,15,PALE,L"ПРОБЕЛ    Пропустить");
  center24(640,656,20,PAPER,i==1?L"Петрович. С добрым утром. Теперь ещё и отмывать.":i==2?(t<4?L"Данил. У забора копай. Батя закопал, когда из Чечни вернулся.":L"Петрович. ТТ в промасленной тряпке. Твой батя знал, как хранить."):i==3?(t<2.1?L"Дед. Куда полез? Там Витька на ступеньках лежит.":t<3.32?L"Петрович. Живой?":t<5?L"Дед. Руку перетянули. На, держи.":L"Дед. Я с ним побуду. А ты веди."):i==4?(t<1.6?L"Петрович. Эй, командир…":t<3.63?L"Данил. Петрович, он уже холодный.":L"Петрович. Номер с жетона запиши. Я автомат возьму."):i==5?(t<2.16?L"Данил. Тут даже боком не пролезешь.":t<4.68?L"Петрович. Посвети сюда. Видишь, крепление повело?":L"Петрович. Всё, пошёл. Ленту подхвати!"):t<2.7?L"Боец Кровчинского. Правительственный танк на дороге! Ложись!":t<5.4?L"Данил. Попал! Стой, кто это со стороны воды?":t<8.7?L"Петрович. Сзади! Уходи оттуда!":L"Данил. Его уже не вытащить. Забирай РПГ и беги к причалу!");
  if(i==6)rect(0,68,1280,555,0xffcd88,202*cap(1-ab(t-2.7)*3,0,1));
  return;
 }
 if(page==1&&(book24||TR.read)){showBook24();return;}
 static float mapTime;
 static int wasMap;
 int map=page==1&&key[9];
 if(wasMap!=map){mapTime=elapsed;wasMap=map;}
 float k=intro(0);
 if(opt[8]&&page==1&&mapTime>0)k*=ease((elapsed-mapTime)*7);
 glPushMatrix();glTranslatef(0,map?0:(1-k)*5,0);
 if(sub==1){settings();if(notice>0&&info==3)body(670,663,15,AMBER,caption(3));}
 else if(sub==2)controls();
 else if(sub==3)modal();
 else if(page==5){if(dawn23())opening23();else if(film19())interlude19();else dialogue();}
 else if(page==6)ending();
 else if(page==1){if(key[9])atlas();else if(!TR.full&&key['I'])inventory();else if(!hideHUD){opacity=.4+.15*opt[12];hud();opacity=1;}}
 else home();
 if(opt[8]&&page==5&&s.scene==1&&age<.8){float fade=1-ease(age*1.25);rect(0,0,1280,720,INK,175*fade);rect(0,0,1280,72*fade,0,255);rect(0,720-72*fade,1280,72*fade,0,255);}
 glPopMatrix();
 if(k<1)rect(0,0,1280,720,INK,145*(1-k));
}
