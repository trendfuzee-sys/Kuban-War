static void chart(float cx,float cy,float z,int dial){
 glBegin(7);
 if(below22()){
  color(0xa6a090,214);
  for(int i=1;i<23;i++){
   float x=cx+z*(80+i*8),y=cy-z*joint22(i),b=cy-z*joint22(i+1);
   if(dial&&dist(x-1158,y-115)>69)continue;
   glVertex3f(x,y-z*4,0);glVertex3f(x+8*z,b-z*4,0);glVertex3f(x+8*z,b+z*4,0);glVertex3f(x,y+z*4,0);
  }
  glEnd();return;
 }
 if(s.chapter==10){
  for(int i=-192;i<288;i+=4)for(int j=31;j<199;j+=4){
   float x=cx+i*z,y=cy-j*z;
   if(dial&&dist(x-1158,y-115)>75)continue;
   color(0x416577,202);tile(x,y,0,2*z,2*z);
  }
  if(!dial||dist(cx+46*z-1158,cy-40*z-115)<63){color(AMBER,228);tile(cx+46*z,cy-40*z,0,3*z,11*z);}
 }
 if(s.chapter==4){
  for(int t=-192;t<288;t+=2){
   float x=cx+z*t,y=cy-z*ponura(t),v=cy-z*ponura(t+2),w=z*bank(t),b=z*bank(t+2);
   if(dial&&dist(x-1158,y-115)>69)continue;
   color(0x41879e,246);glVertex3f(x,y-w,0);glVertex3f(x+2*z,v-b,0);glVertex3f(x+2*z,v+b,0);glVertex3f(x,y+w,0);
  }
 }
 for(int v=0;v<=1;v++)for(int j=v?-4:-2;j<=(v?6:2);j++){
  if(v&&!lane(j))continue;
  color(j?0x778580:0xafa995,177);
  for(int t=v?-200:-192;t<(v?200:288);t+=4){
   if(!link13(v,j,t+2))continue;
   float a=v?sideStreet(j,t):avenue(j,t),b=v?sideStreet(j,t+4):avenue(j,t+4);
   float x=cx+z*(v?a:t),y=cy-z*(v?t:a),u=cx+z*(v?b:t+4),w=cy-z*(v?t+4:b);
   if(dial&&dist(x-1158,y-115)>77)continue;
   float dx=v?z*2:0,dy=v?0:z*2.7;
   glVertex3f(x-dx,y-dy,0);glVertex3f(x+dx,y+dy,0);glVertex3f(u+dx,w+dy,0);glVertex3f(u-dx,w-dy,0);
  }
 }
 glEnd();
}
static void ring(float x,float y,float r,float width,float part,U c,int alpha){
 glBegin(8);color(c,alpha);
 for(int j=0;j<=96;j++){
  float t=6.283185f*part*j/96;
  for(int k=0;k<2;k++)glVertex3f(x+sn(t)*(r-width*k),y-cs(t)*(r-width*k),0);
 }glEnd();
}
static void radar(){
 float x=1158,y=115,z=1.65;
 ring(x+2,y+4,91,91,1,INK,108);ring(x,y,91,91,1,0x101b19,205);
 ring(x,y,89,1.4,1,PALE,167);
 chart(x-s.x*z,y+s.y*z,z,1);
 float cy=(s.y-channelY())*z;
 if(s.chapter==7&&ab(cy)<78)for(int j=-77;j<=77;j+=2)if(dist(j,cy)<75){
 float wx=s.x+j/z;rect(x+j,y+cy-7,2,14,water(wx,channelY())?0x416577:AMBER,228);}
 if(!below22())for(int i=0;i<100;i++){
  float dx=(lots[i].x-s.x)*z,dy=(s.y-lots[i].y)*z;
  if(dist(dx,dy)>71)continue;
  rect(x+dx-7,y+dy-5,14,11,beacon(i)&&!(s.used[i]&4)?0xca97cf:occupied(i)?GREEN:s.used[i]&2?0x556266:0x9ca49a,146);
 }
 for(int j=0;j<16;j++)if(UTS[j].hp>0&&range(UTS[j].x,UTS[j].y)<46)
 ring(x+(UTS[j].x-s.x)*z,y-(UTS[j].y-s.y)*z,3,3,1,RED,255);
 ring(x,y,84,1,1,AMBER,146);
 glBegin(1);for(int i=0;i<60;i++){
  float a=i*.10472,r=i%5?88:92;color(PAPER,i%5?130:240);
  glVertex3f(x+86*sn(a),y+86*cs(a),0);glVertex3f(x+r*sn(a),y+r*cs(a),0);
 }glEnd();
 title(x-5,33,14,PAPER,L"С");
 Goal g=goal();float dx=g.x-s.x,dy=s.y-g.y,k=cap(75/(.01+dist(dx,dy)),0,z);
 if(!arena20)ring(x+dx*k,y+dy*k,6+sn(gameTime*4),1.6,1,AMBER,255);
 glPushMatrix();glTranslatef(x,y,0);glRotatef(-s.yaw*57.29578,0,0,1);
 color(PAPER,255);glBegin(4);glVertex3f(10,0,0);glVertex3f(-6,6,0);glVertex3f(-6,-6,0);glEnd();glPopMatrix();
}
#include "pathui23.h"
static void inventory(){
 rect(0,0,1280,720,INK,212);plate(104,67,1072,586,0x182528,250);
 title(149,103,34,PAPER,L"МАСТЕРСКАЯ");title(555,115,16,GREEN,L"МАТЕРИАЛЫ");figure(689,107,25,GREEN,s.essence);title(893,115,17,AMBER,L"ДЕТАЛИ");figure(1038,104,30,AMBER,BTL.parts);
 rect(150,165,978,1,AMBER,135);
 for(int i=0;i<3;i++){
  int x=150+i*335;
  title(x,194,20,i==BTL.gun?AMBER:PALE,gunName(i));
  if(!unlocked(i)){body(x,229,15,AMBER,i==BUCK?L"Найти в мастерской":L"Спасти людей или завести тягач");}
  else{figure(x,227,29,PAPER,i==BTL.gun?s.ammo:BTL.clip[i]);title(x+56,235,17,PALE,L"/");figure(x+81,235,18,PALE,i==BTL.gun?s.spare:BTL.box[i]);}
  pathCard23(i,x);
 }
 title(150,507,15,GREEN,L"АПТЕЧКИ");figure(252,504,19,PAPER,s.kits);
 title(350,507,15,GREEN,L"ГРАНАТЫ");figure(449,504,19,PAPER,BTL.grenades);
 title(540,507,15,GREEN,L"В АВТОБУСЕ");figure(663,504,19,PAPER,people());
 title(737,507,15,GREEN,L"СВЯЗЬ");figure(813,504,19,PAPER,stations());title(839,507,15,PALE,L"/ 3");
 title(910,507,15,GREEN,L"УСТРАНЕНО");figure(1042,504,19,PAPER,s.kills);
 body(150,561,17,AMBER,L"1 / 2 / 3    Купить ранг. Первые два доступны всем. Третий закрепляет один путь до конца игры.");
 body(150,594,16,PALE,arena20?L"Арена. Для улучшений достаточно деталей.":L"Материалы ищи в домах. Помоги двум семьям ради аптечки в каждой новой главе, четырём — ради гранаты.");
 if(!arena20)body(150,619,15,GREEN,L"4    Собрать аптечку за 2 материала и 4 детали. Можно носить до четырёх самодельных аптечек.");
 if(!arena20){title(762,115,14,GREEN,L"СЕМЬИ");figure(834,111,19,GREEN,s.oldtown);}
}
static void combatHUD(){
 int n=threats(),aim=-1;float near=65;
 for(int i=0;i<16;i++)if(UTS[i].hp>0){
  Unit f=UTS[i];Tactics a=BTL.ai[i];
  float x=f.x-s.x,y=f.y-s.y,d=dist(x,y);
  if(chief19(a.role)&&d<48){
   grad(434,24,388,55,INK,171,0,1);title(448,34,18,PAPER,foeName(a.role));
   if(a.lock>0)body(602,36,14,AMBER,warning19(a.role));
   else title(737,35,15,AMBER,BTL.panic?L"II ФАЗА":L"I ФАЗА");
   rect(443,64,370,5,INK,238);rect(443,64,370*f.hp/a.max,5,0xc283eb,255);
  }
  if(a.lock>0&&a.role!=GUNNER){
   float t=angle(x,y)-s.yaw;
   ring(640-sn(t)*94,360-cs(t)*94,6,3,1,a.role==CALLER?GREEN:RED,255);
  }
  if(d<near&&x*cs(s.yaw)+y*sn(s.yaw)>0&&ab(y*cs(s.yaw)-x*sn(s.yaw))<.55&&clearLine(f.x,f.y)){near=d;aim=i;}
 }
 if(!arena20&&!field24()&&n&&range(goal().x,goal().y)<43){title(52,90,14,AMBER,L"ЗАЧИСТКА");figure(157,88,17,PAPER,n);}
 if(!arena20&&n&&range(goal().x,goal().y)<4&&aim<0){
  float nearest=100;int k=-1;
  for(int j=0;j<16;j++)if(UTS[j].hp>0&&BTL.ai[j].group&&range(UTS[j].x,UTS[j].y)<nearest){
   nearest=range(UTS[j].x,UTS[j].y);k=j;
  }
  if(k>=0)mark(UTS[k].x,UTS[k].y,2.4,RED,L"",lensNow());
 }
 if(aim>=0){
  Tactics a=BTL.ai[aim];halo(640,314,119,26,INK,201);
  title(589,306,14,a.lock>0?RED:PAPER,near<2.8&&UTS[aim].hp<a.max*.35?L"Q    ДОБИТЬ":foeName(a.role));
 }
 if(BTL.combo>0&&BTL.chain>1){
  title(594,124,16,AMBER,L"СЕРИЯ");figure(666,119,23,PAPER,BTL.chain);rect(592,150,108*BTL.combo/4.5,2,AMBER,244);
 }
 title(897,640,14,PALE,L"G");figure(919,634,22,AMBER,BTL.grenades);
 title(976,640,14,PALE,L"I");figure(992,634,22,GREEN,BTL.parts);
}
#include "dial14.h"
static void hud(){
 Goal g=goal();float d=range(g.x,g.y);
 float scale=.8+.1*opt[11];
 float tr[]={scale,0,0,0,0,scale,0,0,0,0,1,0,640*(1-scale),360*(1-scale),0,1};
 glPushMatrix();glMultMatrixf(tr);
 halo(0,25,576,142,INK,243);
 grad(20,21,450,69,INK,180,0,0);
 rect(35,34,2,47,AMBER,235);
 if(arena20){
  title(51,32,17,RED,L"МЯСОРУБКА");title(201,32,16,PAPER,L"ВОЛНА");figure(272,29,20,AMBER,wave20);
  title(51,59,15,PAPER,L"УБИТО");figure(121,57,18,GREEN,s.kills);
  title(201,59,15,PAPER,break20>0?L"СТАРТ":L"ВРАГИ");figure(272,57,18,PAPER,break20>0?(int)(break20+.99):threats());
 }else{
 title(51,32,14,AMBER,L"0");figure(61,32,14,AMBER,s.chapter-3);
 rect(83,40,28,1,AMBER,212);title(123,30,17,PAPER,episode(s.chapter));
 body(51,60,17,PAPER,g.text);
 }
 if(P27.delivery)body(52,501,16,AMBER,L"U    Свёрток соседей");
 if(G25.evac>0&&range(G25.civilianX,G25.civilianY)<3)body(486,395,17,AMBER,L"T    Поговорить со связным");
 if(G25.evac>0&&!below22()&&m.aim<.75)mark(G25.civilianX,G25.civilianY,2.1,GREEN,L"СВЯЗНОЙ",lensNow());
 if(fury20>0){title(577,178,18,RED,L"ФОРСАЖ");rect(572,201,32*fury20,3,RED,255);}
 if(opt[13]&&m.aim<.7)radar();
 grad(0,579,1280,141,INK,0,191,1);
 halo(80,650,358,98,INK,219);
 ring(76,646,44,44,1,INK,252);ring(76,646,44,1,1,AMBER,151);
 ring(76,646,37,4,1,PALE,76);ring(76,646,37,4,cap(m.life/130,0,1),s.hp<38?RED:PAPER,250);
 figure(s.hp>=100?54:s.hp>=10?61:68,635,23,PAPER,cap(s.hp,0,130));
 rect(131,629,14,4,RED,255);rect(136,624,4,14,RED,255);figure(155,621,18,PAPER,s.kits);
 title(191,624,13,PALE,L"ЛЮДИ");figure(244,621,18,PAPER,people());
 for(int i=0;i<3;i++)rect(286+i*9,635-i*4,5,6+i*4,i<stations()?AMBER:PALE,i<stations()?255:103);
 for(int i=0;i<20;i++)rect(132+i*9,653,7,3,i*5<m.stam?GREEN:INK,233);
 if((G25.live||arena20)&&m.aim<.25&&!s.reload){
  static const int slot[]={5,0,2,1,3,4};
  static const W *names[]={L"КЛЮЧ",L"ТТ",L"РУЖЬЁ",L"АК",L"ПКМ",L"РПГ"};
  for(int j=0;j<6;j++){
   int gun=slot[j],on=BTL.gun==gun,ready=unlocked(gun);
   float x=396+82*j,y=653-5*on;
   rect(x,y,78,33,INK,on?230:165);rect(x,y+31,78,2,on?AMBER:PALE,on?255:65);
   figure(x+6,y+8,14,on?AMBER:PALE,j+1);title(x+21,y+9,12,on?AMBER:PAPER,ready?names[j]:L"—");
  }
 }
 if(G25.live&&key[17]&&!arena20){
  float alert=0;
  for(int i=0;i<16;i++)if(UTS[i].hp>0&&P27.alert[i]>alert)alert=P27.alert[i];
  rect(488,583,304,3,INK,193);rect(488,583,304*alert,3,alert>.56?RED:AMBER,228);
  body(516,555,15,PALE,alert>.56?L"Замечен   /   Уйди за укрытие":L"Тихо   /   Q со спины вплотную");
 }
 if(G25.live&&((s.chapter==7&&s.found&&s.stage<2&&!s.run.lost)||(below22()&&s.stage==1))){
  rect(44,534,305,40,INK,183);
  body(54,542,15,PAPER,s.chapter==7?L"Стекло в сумке   /   Сбавь темп":L"Шаги за спиной   /   L   Фонарь");
  rect(44,571,305*s.run.strain,3,s.run.strain>.72?RED:AMBER,255);
 }
 if(torch)title(133,667,12,AMBER,L"СВЕТ");
 if(s.cool[1]>0)title(221,667,12,RED,L"ШУМ");
 else if(key[17]&&!torch)title(221,667,12,GREEN,L"ТИХО");
 if(BTL.gun==KEY25){combatHUD();title(1022,622,21,PAPER,gunName(KEY25));if(G25.mask)body(1022,652,16,AMBER,L"ЛКМ    Удар      F    Смена");}
 else if(ARMED){
  if(G25.pin||G25.thrown){
   title(510,410,16,AMBER,G25.pin==1?L"СНЯТИЕ ЧЕКИ":G25.pin?L"ОТПУСТИ G ДЛЯ БРОСКА":L"ГРАНАТА");
   rect(510,437,260*(G25.pin==1?1:G25.fuse/3.65),4,RED,255);
  }
  halo(1240,653,497,112,INK,228);rect(1050,627,1,41,PALE,125);combatHUD();title(1080,607,15,PALE,gunName(BTL.gun));title(1217,607,13,AMBER,L"F");
  figure(1077,627,37,s.ammo<4?AMBER:PAPER,s.ammo);rect(1141,635,1,26,PALE,172);figure(1155,636,23,PALE,s.spare);
  float cell=156.f/capacity(BTL.gun);for(int j=0;j<capacity(BTL.gun);j++)rect(1080+cell*j,676,cell-1,3,j<s.ammo?PAPER:INK,225);
  if(s.pickup19>0){title(536,484,16,AMBER,L"ПОДОБРАНО");body(654,483,18,PAPER,gunName(BTL.gun));}
  if(s.bonus19>0)title(530,432,17,GREEN,L"ТОЧНАЯ ПЕРЕЗАРЯДКА");
  if(s.reload>0&&!s.reloadTried19){
   float r=reloadMark19(),w=tolerance19();
   rect(525,413,230,9,INK,220);rect(525+230*(r-w),413,460*w,9,GREEN,255);
   rect(523+230*cap(1-s.reload/reloadTime(),0,1),408,4,19,PAPER,255);
   title(562,432,15,PAPER,L"R   В ЗЕЛЁНОЙ ЗОНЕ");
  }
  if(s.reload>0){rect(1080,676,153*cap(1-s.reload/reloadTime(),0,1),3,AMBER,255);title(1080,573,15,PAPER,L"Перезарядка");}
  else if(s.ammo<(BTL.gun==RPG25?1:4))title(1080,573,15,AMBER,L"R   Перезарядить");
  if(opt[9]){if(BTL.gun==BUCK)ring(640,360,ads?21:40,1,1,PAPER,145);ring(640,360,2,2,1,PAPER,255);if(s.hit>0)ring(640,360,10,2,1,RED,255);}
 }
 glPopMatrix();
 if(s.focus18>0&&s.bonus19<=0&&s.reload<=0){
  title(550,441,17,GREEN,L"КОНТРАТАКА  +45%");
  rect(548,464,184*s.focus18/2.2,3,GREEN,240);
 }
 Road18 *r=&s.road;
 if(r->timer>0){
  grad(36,117,356,51,INK,215,0,0);
  title(48,124,15,AMBER,r->mode==1?L"УДЕРЖИВАЙ ГРУЗ":r->mode==2?L"ВЗОРВИ БОЧКУ":r->mode==3?L"ВЫХОДИ ИЗ ОБСТРЕЛА":L"СНИМИ КОРРЕКТИРОВЩИКА");
  figure(305,121,20,PAPER,(int)(r->timer+.999f));
  rect(48,150,282,3,INK,220);rect(48,150,282*(r->mode==1?r->hold/6:r->timer/(r->mode==3?15:24)),3,AMBER,255);
  if(m.aim<.7&&r->mode!=3){
   if(r->mode==4&&r->leader>=0){Unit u=UTS[r->leader];mark(u.x,u.y,2.25,RED,L"СТРЕЛОК",lensNow());}
   else mark(r->x,r->y,1.3,AMBER,r->mode==1?L"ГРУЗ":L"ГОРЮЧЕЕ",lensNow());
  }
  if(r->fuse>0&&range(r->tx,r->ty)<5)title(498,238,21,RED,L"ОБСТРЕЛ    /    РЫВОК  C");
 }
 if(!arena20&&d>3.1&&m.aim<.75)mark(g.x,g.y,2.18,AMBER,g.tag,lensNow());
