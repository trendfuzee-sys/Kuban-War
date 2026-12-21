static int path24,row24,note24,node24;
static float scroll24;
static int *rank24(int i){return i<3?BTL.up+i:TR.more+i-3;}
#include "talents25.h"
static int price24(int i){int n=*rank24(i);return i<3?price23(i):4+4*n+n*n;}
static int cost24(int i){return i<3?stock23(i):*rank24(i)+1;}
static int need24(int i){
 int n=*rank24(i);int factor=i==0?4:i==3?2:1;
 return !TR.full||n<1?0:(n==1?2:n==2?7:15)*factor;
}
static int ready24(int i){if(TR.practice[i]<need24(i))return 0;return i<3?ready23(i):TR.full&&*rank24(i)<4&&BTL.parts>=price24(i)&&s.essence>=cost24(i);}
static int next24(int dir){
 int i=note24;for(int k=0;k<24;k++){i=(i+dir+24)%24;if(TR.notes[i])return i;}return 0;
}
static int ammo27=-1,craftStatus27;
static int *stock27(int g){return BTL.gun==g?&s.spare:reserve25(g);}
static int limit27(int g){return g==2?32:g==3?150:g==4?5:100;}
static void pickAmmo27(int delta){
 int g=ammo27;
 if(g<0)g=BTL.gun<5?BTL.gun:0;
 for(int k=0;k<5;k++){if(delta||k)g=(g+(delta<0?4:1))%5;if(unlocked(g)){ammo27=g;return;}}
 ammo27=-1;
}
static void use24(){
 if(row24==5){
  pickAmmo27(0);int g=ammo27;
  if(g<0){craftStatus27=1;sound(17);return;}
  int *n=stock27(g),a=g==4?3:1,b=g==4?8:3;
  if(*n>=limit27(g)){craftStatus27=2;sound(17);return;}
  if(s.essence<a||BTL.parts<b){craftStatus27=3;sound(17);return;}
  s.essence-=a;BTL.parts-=b;*n=cap(*n+(g==4?1:g==2?4:g==3?18:10),0,limit27(g));
  craftStatus27=4;TR.practice[1]++;sound(4);save(0);return;
 }
 if(row24<3||row24>=7){int gun=row24<3?row24:row24-4;if(!unlocked(gun))return;if(gun!=BTL.gun)selectGun(gun);book24=0;}
 else if(row24==3&&s.kits&&s.hp<130){TR.practice[2]++;s.kits--;s.hp=cap(s.hp+medical25(),0,130);}
 else if(row24==4&&s.essence>=2&&BTL.parts>=4&&s.kits<4){s.essence-=2;BTL.parts-=4;s.kits++;}
 else if(row24==6&&s.essence>=2&&BTL.parts>=5&&BTL.grenades<4){s.essence-=2;BTL.parts-=5;BTL.grenades++;}
 else{sound(17);return;}
 sound(4);
}
static int bookInput24(float dt){
 if(TR.read){
  int a=tap['1']?1:tap['2']?2:0;
  if(tap[1]&&my>522&&my<592)a=mx<640?1:2;
  if(a)complete24(a);
  return 1;
 }
 int dest=tap['K']?1:tap['I']?2:tap['N']?3:0;
 if(book24&&tap[9])dest=book24%3+1;
 if(book24&&tap[1]&&my>22&&my<85&&mx>360&&mx<900)dest=1+(mx-360)/180;
 if(dest||(tap[27]&&book24)){
  ammo27=-1;craftStatus27=0;pickAmmo27(0);book24=dest==book24?0:dest;wheel24=0;blockFire=1;scroll24=0;branch25=0;opening25=learn25=0;
  node24=cap(*rank24(path24),0,3);note24=0;note24=next24(-1);sound(18);return 1;
 }
 if(!book24)return 0;
 opening25=cap(opening25+dt*4,0,1);learn25=cap(learn25-dt*1.6,0,1);
 blockFire=1;
 int h=(tap[39]||tap['D'])-(tap[37]||tap['A']),v=(tap[40]||tap['S'])-(tap[38]||tap['W']),ok=tap[13],w=wheel24;wheel24=0;
 if(book24==1){
  scroll24=blend(scroll24,0,10,dt);h+=w;
  if(tap['B']||(tap[1]&&mx>=935&&mx<=1217&&my>=578&&my<637)){
   branch25=branch25?0:G25.fork[path24]?G25.fork[path24]:1;sound(17);return 1;
  }
  if(branch25){
   if(h||v)branch25=3-branch25;
   if(tap[1]&&my>164&&my<490)branch25=mx<640?1:2;
   if(ok||(tap[1]&&mx>360&&mx<920&&my>573&&my<642))training25(path24);
   return 1;
  }
  if(tap[1]&&my>115&&my<439)h=mx<443?-1:mx>837?1:0;
  if(h){path24=(path24+6+h)%6;scroll24=cap(scroll24+h,-1,1);node24=cap(*rank24(path24),0,3);sound(17);}
  node24=(node24+v+4)%4;
  if(tap[1]&&my>450&&my<506&&mx>=220&&mx<1060)node24=(mx-220)/210;
  if(ok||(tap[1]&&my>573&&my<642&&mx>360&&mx<920)){
   int i=path24;if(!ready24(i)||node24!=*rank24(i)){sound(17);return 1;}
   BTL.parts-=price24(i);s.essence-=cost24(i);
   if(++*rank24(i)==3&&i<3)s.aspect=i+1;
   node24=cap(*rank24(i),0,3);learn25=1;sound(4);
  }
 }else if(book24==2){
  if(h&&row24==5){pickAmmo27(h);craftStatus27=0;}
  row24=(row24+v+w+10)%10;
  if(tap[1]&&mx>=115&&mx<620&&my>=158&&my<598)row24=(my-158)/44;
  if(ok||(tap[1]&&mx>680&&mx<1110&&my>=500&&my<565))use24();
 }else if(h||v||w||tap[1])note24=next24(h+v+w<0||(tap[1]&&mx<640)?-1:1);
 return 1;
}
