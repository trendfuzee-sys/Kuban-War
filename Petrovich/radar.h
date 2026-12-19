static void chart(float cx,float cy,float z,int dial){
 glBegin(7);
 for(int v=0;v<=1;v++)for(int j=v?-4:-2;j<=(v?6:2);j++){
  if(v&&!lane(j))continue;
  color(j?0x778580:0xafa995,177);
  for(int t=v?-200:-192;t<(v?200:288);t+=4){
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
 ring(x,y,84,84,1,0x101b19,189);
 chart(x-s.x*z,y+s.y*z,z,1);
 float cy=(s.y-channelY())*z;
 if(ab(cy)<78)for(int j=-77;j<=77;j+=2)if(dist(j,cy)<75){
 float wx=s.x+j/z;rect(x+j,y+cy-7,2,14,water(wx,channelY())?0x416577:AMBER,228);}
 for(int i=0;i<100;i++){
  float dx=(lots[i].x-s.x)*z,dy=(s.y-lots[i].y)*z;
  if(dist(dx,dy)>71)continue;
  rect(x+dx-7,y+dy-5,14,11,beacon(i)&&!(s.used[i]&4)?0xca97cf:0x9ca49a,146);
 }
 for(int j=0;j<16;j++)if(UTS[j].hp>0&&range(UTS[j].x,UTS[j].y)<46)
 ring(x+(UTS[j].x-s.x)*z,y-(UTS[j].y-s.y)*z,3,3,1,RED,255);
 ring(x,y,85,1,1,PAPER,145);
 glBegin(1);for(int i=0;i<60;i++){
  float a=i*.10472,r=i%5?88:92;color(PAPER,i%5?130:240);
  glVertex3f(x+86*sn(a),y+86*cs(a),0);glVertex3f(x+r*sn(a),y+r*cs(a),0);
 }glEnd();
 title(x-5,6,14,PAPER,L"С");
 Goal g=goal();float dx=g.x-s.x,dy=s.y-g.y,k=cap(75/(.01+dist(dx,dy)),0,z);
 ring(x+dx*k,y+dy*k,6+sn(gameTime*4),1.6,1,AMBER,255);
 glPushMatrix();glTranslatef(x,y,0);glRotatef(-s.yaw*57.29578,0,0,1);
 color(PAPER,255);glBegin(4);glVertex3f(10,0,0);glVertex3f(-6,6,0);glVertex3f(-6,-6,0);glEnd();glPopMatrix();
}
static void inventory(){
 rect(0,0,1280,720,INK,221);rect(131,99,1018,520,INK,237);
 title(177,145,35,AMBER,L"СНАРЯЖЕНИЕ");title(899,158,17,GREEN,L"ПЕТРОВИЧ   /   0");figure(1060,158,17,GREEN,s.chapter-3);
 rect(178,208,918,2,RED,200);
 title(178,246,21,PAPER,L"Аптечки");figure(451,246,23,GREEN,s.kits);
 title(178,306,21,PAPER,L"Оружие");body(451,306,21,PAPER,ARMED?s.pistol?L"Пистолет":L"Автомат":L"Нет");
 title(178,366,21,PAPER,L"Патроны в запасе");figure(451,366,23,GREEN,s.spare);
 title(178,426,21,PAPER,L"Передатчики");figure(451,426,23,GREEN,stations());title(485,426,23,PALE,L"/ 3");
 title(710,247,20,RED,L"В АВТОБУСЕ");figure(710,284,52,PAPER,people());
 title(710,380,19,GREEN,L"Текущая цель");body(710,421,21,PAPER,goal().tag);
 body(178,545,18,PALE,L"Отпустите I для возврата     /     H    Аптечка     /     V    Осмотр оружия");
}
static void hud(){
 Goal g=goal();float d=range(g.x,g.y);
 float scale=.8+.1*opt[11];
 float tr[]={scale,0,0,0,0,scale,0,0,0,0,1,0,640*(1-scale),360*(1-scale),0,1};
 glPushMatrix();glMultMatrixf(tr);
 halo(0,43,675,134,INK,224);halo(95,54,480,88,INK,128);
 rect(35,34,2,47,AMBER,235);
 title(51,32,14,AMBER,L"0");figure(61,32,14,AMBER,s.chapter-3);
 rect(83,40,28,1,AMBER,212);title(123,30,17,PAPER,episode(s.chapter));
 body(51,60,17,PAPER,g.text);
 if(opt[13]&&m.aim<.7)radar();
 grad(0,579,1280,141,INK,0,191,1);
 ring(76,646,37,4,1,PALE,76);ring(76,646,37,4,cap(m.life/130,0,1),s.hp<38?RED:PAPER,250);
 figure(s.hp>=100?54:s.hp>=10?61:68,635,23,PAPER,cap(s.hp,0,130));
 rect(131,629,14,4,RED,255);rect(136,624,4,14,RED,255);figure(155,621,18,PAPER,s.kits);
 title(191,624,13,PALE,L"ЛЮДИ");figure(244,621,18,PAPER,people());
 for(int i=0;i<3;i++)rect(286+i*9,635-i*4,5,6+i*4,i<stations()?AMBER:PALE,i<stations()?255:103);
 for(int i=0;i<20;i++)rect(132+i*9,653,7,3,i*5<m.stam?GREEN:INK,233);
 if(torch)title(133,667,12,AMBER,L"СВЕТ");
 if(s.cool[1]>0)title(221,667,12,RED,L"ШУМ");
 else if(key[17]&&!torch)title(221,667,12,GREEN,L"ТИХО");
 if(ARMED){
  title(1080,607,13,PALE,s.pistol?L"ПИСТОЛЕТ    /    F":L"АВТОМАТ    /    F");
  figure(1077,627,37,s.ammo<4?AMBER:PAPER,s.ammo);rect(1141,635,1,26,PALE,172);figure(1155,636,23,PALE,s.spare);
  for(int j=0;j<12;j++)rect(1080+13*j,676,10,3,j<s.ammo?PAPER:INK,225);
  if(s.reload>0){rect(1080,676,153*cap(1-s.reload/1.33f,0,1),3,AMBER,255);title(1080,573,15,PAPER,L"Перезарядка");}
  else if(s.ammo<4)title(1080,573,15,AMBER,L"R   Перезарядить");
  if(opt[9]){ring(640,360,2,2,1,PAPER,255);if(s.hit>0)ring(640,360,10,2,1,RED,255);}
 }
 glPopMatrix();
 if(d>3.1&&m.aim<.75)mark(g.x,g.y,2.18,AMBER,g.tag,lensNow());
