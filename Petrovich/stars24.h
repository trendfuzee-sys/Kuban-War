static const W *const paths24[][5]={
 {L"Стрелок",L"Отдача ниже на 26%",L"Разброс меньше на 38%",L"Пули лучше пробивают броню",L"Попадание в голову даёт секунду концентрации"},
 {L"Механик",L"Увеличенные магазины для всех стволов",L"Перезарядка быстрее на 21%",L"Точная перезарядка даёт 2,3 с концентрации",L"Рывок восстанавливается быстрее"},
 {L"Защитник",L"Входящий урон ниже на 12%",L"Удар вблизи сильнее на 13 единиц",L"Победа вблизи возвращает ещё 5 здоровья",L"Каждый третий в серии возвращает 9 здоровья"},
 {L"Ходок",L"Восстановление сил +2 в секунду",L"Восстановление сил +4 в секунду",L"Восстановление сил +6 в секунду",L"Восстановление сил +8 в секунду"},
 {L"Снабженец",L"В ящиках по лишнему патрону для пистолета и автомата",L"Из ящика ещё 2 патрона и 1 дробь",L"Из ящика ещё 3 патрона и 1 дробь",L"Из ящика ещё 4 патрона и 2 дроби"},
 {L"Связист",L"На 18% шире зона настройки и ремонта",L"Зона настройки и ремонта шире на 36%",L"Зона настройки и ремонта шире на 53%",L"Зона настройки и ремонта шире на 71%"}
};
static void center24(float x,float y,float h,U c,const W *str){
 float size=0;for(const W *p=str;*p;p++){int k=*p;if(k>=1040&&k<=1103)k-=848;else if(k==1105)k=184;else if(k>255)k=63;size+=widths[1][k];}
 title(x-size*h*.435/44,y,h,c,str);
}
static float dust24(int x,int y){return (mixBits(x*7919u+y*10133u)&65535)/65535.f;}
static float fog24(float x,float y){
 int a=x,b=y;float u=ease(x-a),v=ease(y-b);
 return (dust24(a,b)*(1-u)+dust24(a+1,b)*u)*(1-v)+(dust24(a,b+1)*(1-u)+dust24(a+1,b+1)*u)*v;
}
static void sky24(){
 static B pixels[768*432*3];static int ready;
 if(!ready){
  for(int j=0;j<432;j++)for(int i=0;i<768;i++){
   float x=i/125.f+3,y=j/110.f+8,n=0,a=.56;
   for(int k=0;k<8;k++){n+=a*fog24(x,y);x=x*2.08+5;y=y*2.04+11;a*=.53;}
   float ridge=cap(1-ab(n-.52)*4,0,1),band=cap(1-ab(j-193+53*sn(i*.009)+165*(n-.52))/158,0,1);
   float b=band*band*(.2+.8*ridge*ridge),r=cap((n-.53)*5,0,1),d=dust24(i,j)*5;
   B *p=pixels+3*(j*768+i);p[0]=4+d+b*(9+64*r);p[1]=11+d+b*(104-34*r);p[2]=24+d+b*(117-57*r);
  }
  texture(139,768,432,6407,pixels,0);ready=1;
 }
 screenTex(139,0,720,255);
 glBegin(7);
 for(int i=0;i<2450;i++){
  U seed=mixBits(i*431u);float x=seed%1310-15.f+scroll24*(4+i%10),y=(seed>>13)%720;
  color(i%11?0xb7e6ff:AMBER,68+(seed>>25)+33*sn(gameTime+i));float r=i%17?.62:1.28;tile(x,y,0,r,r);
 }
 glEnd();
 grad(0,0,1280,195,0x030916,225,0,1);grad(0,343,1280,330,0x040c16,0,245,1);
}
static void ray24(float x,float y,float u,float v,float w,U c,int a){
 float k=w/(dist(u-x,v-y)+.01),dx=(y-v)*k,dy=(u-x)*k;
 glBegin(7);color(c,a);glVertex3f(x+dx,y+dy,0);glVertex3f(u+dx,v+dy,0);glVertex3f(u-dx,v-dy,0);glVertex3f(x-dx,y-dy,0);glEnd();
}
static void stars24(int i,float x,float size){
 static const short shape[][8][2]={
 {{-89,67},{-15,32},{35,-21},{108,-87},{-112,-22},{-62,-58},{60,56},{89,11}},
 {{-86,83},{-48,27},{25,-37},{88,-43},{109,-90},{57,-73},{26,-100},{5,-53}},
 {{0,90},{-82,11},{-90,-64},{0,-97},{90,-64},{82,11},{0,-26},{0,24}},
 {{-113,63},{-51,3},{17,47},{92,-55},{36,-29},{-4,-78},{-61,-54},{-95,-87}},
 {{0,87},{-90,24},{-93,-53},{0,-93},{93,-53},{90,24},{0,-9},{0,31}},
 {{0,83},{-26,32},{0,-22},{0,-94},{-55,-62},{-98,-8},{55,-62},{98,-8}}};
 static const int parent[][7]={{0,1,2,1,4,1,6},{0,1,2,3,4,5,6},{0,1,2,3,4,3,6},{0,1,2,2,4,5,6},{0,1,2,3,4,2,6},{0,1,2,2,4,2,6}};
 float xx[8],yy[8];int rank=*rank24(i);
 for(int j=0;j<8;j++){
  xx[j]=x+shape[i][j][0]*size;yy[j]=238+shape[i][j][1]*size;
  if(!j)continue;
  int p=parent[i][j-1];U c=j<rank?AMBER:0x91e4ff;
  for(int b=4;b>=1;b--)ray24(xx[p],yy[p],xx[j],yy[j],size*b*b*.65,c,(j<4?196:104)*size/(b*b));
 }
 if(i==2||i==4)ray24(xx[5],yy[5],xx[0],yy[0],size,PALE,145);
 for(int j=0;j<8;j++){
  float u=xx[j],v=yy[j],r=(j<4?1:.49)*size;int selected=i==path24&&j==node24;U c=j<rank||selected?0xffbc61:0x7dcfff;
  halo(u,v,33*r,33*r,c,112);halo(u,v,12*r,12*r,c,235);
  halo(u,v,26*r,1.8*r,PAPER,250);halo(u,v,2*r,26*r,PAPER,250);ring(u,v,3*r,3*r,1,WHITE,255);
  if(selected)ring(u,v,16+2*sn(gameTime*3),1,1,AMBER,240);
 }
 center24(x,371,31*size,i==path24?PAPER:PALE,paths24[i][0]);
 for(int j=0;j<4;j++)rect(x+(j-2)*31,417,27,3,rank>j?AMBER:0x406379,255);
}
static void talentView25(){
 int i=path24;
 center24(640,116,29,PAPER,paths24[i][0]);
 halo(640,190,50,50,AMBER,209);ring(640,190,5,5,1,PAPER,255);
 for(int j=1;j<=2;j++){
  float sign=j==1?-1:1,px=640,py=190;int chosen=j==branch25;U c=chosen?AMBER:0x79c6e2;
  for(int n=0;n<3;n++){
   float x=640+sign*(126+n*90),y=246+n*54+17*sn(n*2.35+gameTime*.7);
   for(int a=1;a<6;a++)ray24(px,py,x,y,a,c,(chosen?235:136)/(a*a));
   int learned=level25(i,j)>n;
   halo(x,y,learned?49:29,learned?49:29,c,learned?220:128);
   ring(x,y,learned?7:4,7,1,PAPER,255);ring(x,y,14,1.5,1,c,240);
   if(chosen&&learn25>0&&n+1==level25(i,j))ring(x,y,15+68*(1-learn25),2,1,AMBER,230*learn25);
   px=x;py=y;
  }
  float x=640+sign*282;
  rect(x-248,406,496,87,chosen?0x204155:INK,223);
  center24(x,418,23,c,branches25[i][(j-1)*2]);center24(x,457,16,PAPER,branches25[i][(j-1)*2+1]);
 }
 center24(640,524,18,PALE,*rank24(i)<2?L"Нужен второй ранг основного навыка":G25.fork[i]?L"Выбранная специализация сохраняется на весь рейс":L"Можно выбрать один из двух путей. На каждом по три ранга.");
 int ok=train25(i);rect(360,574,560,60,ok?AMBER:0x182b39,250);
 if(allowed25(i)){
  U c=ok?INK:PALE;title(388,594,18,c,ok?L"ENTER    Изучить":L"Не хватает");figure(611,593,19,c,talentCost25(i));body(648,594,17,c,L"деталей");figure(771,593,19,c,talentStock25(i));body(797,594,17,c,L"матер.");
 }else center24(640,594,18,PALE,G25.rank[i]==3?L"Путь освоен":L"Недоступно");
}
static void wheelView24(){
 rect(935,578,280,56,0x1d3b4e,233);center24(1075,596,18,AMBER,branch25?L"B    К созвездиям":L"B    Выбрать путь");
 if(branch25){talentView25();return;}
 if(learn25>0)halo(640,236,190,145,AMBER,134*learn25);
 for(int j=-2;j<=2;j++){
  float q=j+scroll24;if(ab(q)<2)stars24((path24+j+6)%6,640+385*q,1.1-.36*ab(q));
 }
 int i=path24,n=*rank24(i);
 for(int j=0;j<4;j++){
  float x=220+210*j;rect(x,451,204,44,j==node24?0x24465a:0x0d1d2b,225);
  if(j==node24)rect(x,493,204,2,AMBER,255);
  center24(x+102,464,17,j<n?AMBER:PAPER,j==0?L"I   Ученик":j==1?L"II   Умелец":j==2?L"III   Мастер":L"IV   Наставник");
 }
 center24(640,525,22,PAPER,paths24[i][1+node24]);
 static const W *const training[]={L"Побеждай из оружия",L"Чини технику и точно перезаряжайся",L"Спасай семьи и обороняй дворы",L"Выполняй поручения",L"Обыскивай дома",L"Выходи на связь"};
 if(TR.full&&n>0&&n<4){
  center24(598,98,15,PALE,training[i]);figure(795,97,16,AMBER,TR.practice[i]);body(837,98,15,PALE,L"/");figure(854,97,16,PAPER,need24(i));
 }
 int buy=node24==n&&ready24(i);
 rect(360,574,560,60,buy?AMBER:0x182b39,250);
 if(node24==n&&(i>=3||!barred23(i))&&(TR.full||i<3)){
  U c=buy?INK:PALE;title(388,594,18,c,buy?L"ENTER    Изучить":TR.practice[i]<need24(i)?L"Нужна практика":L"Не хватает");figure(611,593,19,c,price24(i));body(648,594,17,c,L"деталей");figure(771,593,19,c,cost24(i));body(797,594,17,c,L"матер.");
 }else center24(640,594,18,PALE,node24<n?L"Навык изучен":node24>n?L"Сначала изучи прошлый ранг":i>=3?L"Доступно в кампании":L"Уже выбрана другая специальность");
 center24(640,647,14,AMBER,i<3?L"Третий ранг закрепит одну из трёх боевых специальностей":L"Походные навыки совместимы с любой специальностью");
}
static void bag24(){
 static const W *const names[]={L"Пистолет",L"Автомат",L"Дробовик",L"Аптечка",L"Собрать аптечку",L"Снарядить патроны",L"Собрать гранату",L"ПКМ",L"РПГ-7",L"Гаечный ключ"};
 int i=row24;
 title(120,119,23,AMBER,L"СНАРЯЖЕНИЕ");title(685,119,23,AMBER,L"ПОЛЕВАЯ МАСТЕРСКАЯ");
 for(int j=0;j<10;j++){
  int gun=j<3?j:j>=7?j-4:-1;float y=158+44*j;int on=j==i;
  rect(115,y,495,41,on?0x28505b:INK,222);if(on)rect(115,y,4,41,AMBER,255);
  title(139,y+11,18,on?PAPER:PALE,names[j]);
  if(gun>=0&&!unlocked(gun))body(489,y+11,16,PALE,L"Закрыто");
  else if((gun>=0&&gun<5)||j==3)figure(531,y+10,18,AMBER,j==3?s.kits:gun==BTL.gun?s.ammo+s.spare:*clip25(gun)+*reserve25(gun));
  if(gun==BTL.gun&&unlocked(gun))body(380,y+11,16,GREEN,L"В руках");
 }
 rect(659,170,502,416,INK,219);title(686,201,30,PAPER,names[i]);
 if(i>=7){
  int g=i-4;
  body(686,279,18,PALE,g==3?L"БМП на спуске в катакомбы":g==4?L"Пост Кровчинского на берегу":L"Двор Петровича");
  if(unlocked(g)&&g!=5){figure(686,338,31,PAPER,g==BTL.gun?s.ammo:*clip25(g));body(758,342,17,PALE,L"в оружии");figure(890,338,31,AMBER,g==BTL.gun?s.spare:*reserve25(g));body(970,342,17,PALE,L"в запасе");}
 }else if(i<3){
  body(686,282,19,PALE,L"Магазин");body(883,282,19,PALE,L"В запасе");
  if(unlocked(i)){figure(686,315,38,AMBER,i==BTL.gun?s.ammo:BTL.clip[i]);figure(883,315,38,AMBER,i==BTL.gun?s.spare:BTL.box[i]);}
  body(686,401,17,PALE,i==0?L"Для одиночных точных выстрелов.":i==1?L"Стреляй короткими очередями.":L"Вблизи сбивает врага с ног.");
 }else if(i==3){
  body(686,282,20,PALE,L"Перевязаться и восстановить здоровье");figure(686,338,34,PAPER,s.hp);body(762,350,18,PALE,L"/ 130");
 }else if(i==5){
  int g=ammo27;
  if(g<0)body(686,290,18,PALE,L"Сначала найди огнестрельное оружие");
  else{
   body(686,261,17,AMBER,L"A / D    Выбрать калибр");title(686,296,22,PAPER,names[g<3?g:g+4]);
   body(686,340,17,PALE,g==4?L"1 заряд    /    8 деталей и 3 материала":g==3?L"18 патронов    /    3 детали и материал":g==2?L"4 патрона    /    3 детали и материал":L"10 патронов    /    3 детали и материал");
   body(686,380,18,PAPER,L"Запас");figure(783,378,22,AMBER,*stock27(g));figure(894,378,22,PALE,limit27(g));body(851,380,19,PALE,L"/");
   body(686,431,18,craftStatus27==4?GREEN:RED,craftStatus27==4?L"Боезапас пополнен":craftStatus27==2?L"Подсумки заполнены":craftStatus27==3?L"Недостаточно материалов или деталей":L"");
  }
 }else{
  body(686,278,20,PALE,i==4?L"4 детали и 2 материала":i==5?L"3 детали и 1 материал":L"5 деталей и 2 материала");
  body(686,337,19,GREEN,i==4?L"+1 аптечка":i==6?L"+1 граната":BTL.gun>=4?L"Выбери другое оружие":BTL.gun==3?L"+10 патронов для ПКМ":BTL.gun==2?L"+4 патрона для дробовика":BTL.gun?L"+10 патронов для автомата":L"+10 патронов для пистолета");
 }
 rect(685,501,446,58,AMBER,244);
 center24(908,519,19,INK,(i<3||i>=7)?(unlocked(i>=7?i-4:i)?L"ENTER    Взять в руки":L"Откроется по сюжету"):i==3?L"ENTER    Использовать":L"ENTER    Собрать");
 body(120,613,18,PALE,L"Гранаты");figure(216,611,20,PAPER,BTL.grenades);body(319,613,18,PALE,L"Обыскано домов");figure(494,611,20,PAPER,TR.searches);
 body(687,613,18,PALE,L"Спасено семей");figure(862,611,20,PAPER,s.oldtown);
}
static void talk24(){
 int i=TR.read?chapterNote24():note24;
 if(!TR.read&&!TR.notes[i]){center24(640,320,24,PAPER,L"Здесь будут храниться разговоры по рации");return;}
 const W *const *a=radio24[i];
 rect(88,121,1104,484,0x07141e,230);rect(88,121,3,484,AMBER,255);
 title(128,148,32,PAPER,a[0]);title(836,158,17,AMBER,episode(4+i/3));
 for(int j=0;j<3;j++){
  title(129,228+96*j,17,j==1?AMBER:GREEN,j==1?L"Петрович":a[5]);
  body(129,258+96*j,20,PAPER,a[6+j]);
 }
 if(TR.read){
  rect(125,524,501,57,0x22414b,255);rect(654,524,501,57,0x22414b,255);
  title(146,544,17,PAPER,L"1   Вызвать своих   /   Следующий отряд меньше");
  title(675,544,17,PAPER,L"2   Взять боезапас   /   Патроны для оружия");
 }else body(129,543,19,AMBER,TR.notes[i]==1?L"На помощь вызвали своих.":L"Забрали запас патронов.");
}
static void showBook24(){
 sky24();if(book24!=1)rect(0,0,1280,720,INK,108);
 title(66,43,21,PAPER,L"ПЕТРОВИЧ");int lv=1;for(int j=0;j<6;j++)lv+=*rank24(j)+G25.rank[j];
 body(212,47,15,AMBER,L"УР.");figure(251,43,20,PAPER,lv);
 for(int j=1;j<=3;j++){
  int active=j==(TR.read?3:book24);float x=360+180*(j-1);
  center24(x+90,44,18,active?AMBER:PALE,j==1?L"K    Навыки":j==2?L"I    Рюкзак":L"N    Журнал");
  if(active)rect(x+27,78,126,2,AMBER,255);
 }
 body(927,47,15,PALE,L"Детали");figure(994,44,18,PAPER,BTL.parts);body(1055,47,15,PALE,L"Материалы");figure(1166,44,18,PAPER,s.essence);
 rect(62,80,1156,1,PALE,74);
 glPushMatrix();if(!TR.read)glTranslatef(0,34*(1-ease(opening25)),0);
 if(book24==1)wheelView24();else if(book24==2)bag24();else talk24();glPopMatrix();
 center24(640,683,16,PALE,TR.read?L"Выбери ответ     /     1   или   2":book24==1&&branch25?L"A   D    Выбор пути        ENTER    Изучить        B    Назад":book24==1?L"A   D    /    Колесо мыши     Вращать             W   S     Выбрать ранг             TAB     Разделы             ESC     Назад":book24==2?L"W   S    /    Колесо мыши     Выбор             TAB     Разделы             ESC     Назад":L"A   D     Листать записи             TAB     Разделы             ESC     Назад");
}
