static void radar(){
 float x=1141,y=124;
 rect(1046,29,190,190,0x080f20,224);
 for(int j=0;j<2;j++)for(int i=-5;i<=6;i++){
  float t=i*(j?80:48)-(j?s.y:s.x);
  if(ab(t)>52||(!j&&!lane(i)))continue;
  if(j)rect(x-93,y-t*1.7-5,186,10,0x395064,182);
  else rect(x+t*1.7-4,y-93,8,186,0x395064,182);
 }
 if(ab(channelY()-s.y)<48){
 float cy=y+(s.y-channelY())*1.7;rect(x-93,cy-7,186,14,0x2d6c8c,232);
 for(int i=-4;i<=6;i++)if(lane(i)&&ab(i*48-s.x)<50)rect(x+(i*48-s.x)*1.7-5,cy-8,10,16,0xc29969,245);}
 for(int i=0;i<100;i++){
  float dx=(lots[i].x-s.x)*1.7,dy=(s.y-lots[i].y)*1.7;
  if(ab(dx)>81||ab(dy)>81)continue;
  rect(x+dx-9,y+dy-7,18,14,beacon(i)&&!(s.used[i]&4)?0xbe76ec:0x587180,206);
 }
 for(int j=0;j<16;j++)if(UTS[j].hp>0&&range(UTS[j].x,UTS[j].y)<48)
 rect(x+(UTS[j].x-s.x)*1.7-3,y-(UTS[j].y-s.y)*1.7-3,6,6,RED,255);
 Goal g=goal();float dx=g.x-s.x,dy=s.y-g.y,k=cap(82/(.01+dist(dx,dy)),0,1.7);
 glBegin(1);color(AMBER,202);
 for(int i=0;i<18;i+=2){glVertex3f(x+dx*k*i/18,y+dy*k*i/18,0);glVertex3f(x+dx*k*(i+1)/18,y+dy*k*(i+1)/18,0);}glEnd();
 rect(x+dx*k-4,y+dy*k-4,9,9,AMBER,255);
 glPushMatrix();glTranslatef(x,y,0);glRotatef(-s.yaw*57.29578,0,0,1);
 color(GREEN,255);glBegin(4);glVertex3f(11,0,0);glVertex3f(-7,6,0);glVertex3f(-7,-6,0);glEnd();glPopMatrix();
 rect(1046,29,190,2,GREEN,177);rect(1235,29,2,190,GREEN,170);
 rect(1046,219,190,27,INK,215);title(1055,224,14,GREEN,L"TAB   КАРТА");figure(1172,224,14,AMBER,stations());title(1191,224,14,AMBER,L"/ 3");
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
 grad(0,0,499,117,INK,212,0,0);rect(37,34,40,43,INK,184);
 rect(37,34,40,2,GREEN,227);rect(37,34,2,43,GREEN,227);figure(50,44,21,GREEN,s.chapter-3);
 rect(86,39,204,5,0x173641,242);rect(86,39,204*m.stam/100,5,GREEN,246);
 rect(86,49,204,12,0x441923,239);rect(86,49,204*m.life/130,12,RED,255);
 for(int j=0;j<18;j++)rect(86+j*8,67,5,7,j*100<18*s.energy?GREEN:0x22343a,219);
 figure(304,37,25,RED,cap(s.hp,0,130));title(359,43,15,PAPER,L"/ 130");
 if(opt[13]&&m.aim<.7)radar();
 int top=opt[13]&&m.aim<.7?262:44;
 grad(775,top-6,476,62,INK,0,235,0);
 title(869,top,17,RED,episode(s.chapter));figure(1164,top,16,AMBER,d);title(1209,top,16,AMBER,L"м");
 body(854,top+27,15,AMBER,g.text);rect(1237,top,3,44,RED,221);
 grad(0,570,1280,150,INK,0,177,1);
 for(int i=0;i<3;i++){float x=38+83*i;rect(x,618,69,55,INK,187);rect(x,618,69,2,GREEN,203);rect(x,618,2,55,GREEN,203);}
 title(49,629,14,RED,L"+");figure(77,627,20,GREEN,s.kits);title(48,651,13,PALE,L"H");
 title(130,629,12,RED,L"ЛЮДИ");figure(131,647,19,GREEN,people());title(167,650,13,PALE,L"I");
 title(214,627,14,RED,L"СВЯЗЬ");figure(214,647,18,GREEN,stations());body(234,648,16,GREEN,L"/ 3");
 if(ARMED){
  title(1013,608,15,RED,s.pistol?L"ПИСТОЛЕТ    /    F":L"АВТОМАТ    /    F");
  figure(1012,634,34,GREEN,s.ammo);title(1080,644,19,RED,L"/");figure(1103,640,24,RED,s.spare);
  rect(1181,639,54,10,RED,248);rect(1217,649,12,18,RED,248);if(!s.pistol)rect(1160,643,45,5,RED,248);
  if(s.reload>0){rect(1008,682,220*cap(1-s.reload/1.33f,0,1),3,AMBER,255);title(1010,570,16,PAPER,L"Перезарядка");}
  else if(s.ammo<4)title(1010,570,16,AMBER,L"R   Перезарядить");
  if(opt[9])for(int j=-1;j<=1;j+=2){
   U col=s.hit>0?RED:WHITE;rect(639,358+j*8,2,5,col,232);rect(638+j*8,359,5,2,col,232);
  }
 }
 glPopMatrix();
 if(d>3.1&&m.aim<.75)mark(g.x,g.y,2.18,AMBER,g.tag,lensNow());
