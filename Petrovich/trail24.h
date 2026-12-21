#include "radio24.h"
static int chapterNote24(){return 3*(s.chapter-4)+TR.step/4;}
static int job24(){if(G25.live){
 // Three encounters per chapter. A short approach links each to its own conversation.
 static const int route[24][2]={
  {0,1},{1,0},{2,3}, {2,0},{0,1},{1,2},
  {0,2},{1,3},{2,1}, {0,3},{2,0},{1,2},
  {3,3},{0,2},{1,0}, {0,1},{2,3},{1,3},
  {2,1},{2,0},{1,2}, {3,3},{1,2},{2,3}};
 int k=TR.step%4;return k>=2?3:route[chapterNote24()][k];
 }static const int order[][4]={{0,1,2,3},{2,0,1,3},{1,2,0,3},{0,2,1,3}};return order[chapterNote24()%4][TR.step%4];}
static int sites24[12],zone24=-1;
static Lot site24(){
 plan();
 if(zone24!=s.chapter){
  zone24=s.chapter;float x=0,y=0;
  for(int j=0;j<12;j++){
   if(j==4&&s.chapter!=4&&s.chapter!=9&&s.chapter!=10){x=s.chapter==5?52:s.chapter==8?0:s.chapter==7?-96:-48;y=s.chapter==5||s.chapter==11?-80:s.chapter==7?0:80;}
   if(j==8&&s.chapter!=9){x=s.chapter==5?0:s.chapter==6?54:s.chapter==7?-48:s.chapter==10?46:96;y=s.chapter==4||s.chapter==7||s.chapter==11?-80:s.chapter==8?80:s.chapter==10?36:s.chapter==5?-41:0;}

   float best=9999;
   for(int i=1;i<100;i++){
    if(i%7==0||beacon(i)||i==3)continue;
    int seen=0;for(int k=0;k<j;k++)if(sites24[k]==i)seen=1;
    Lot l=lots[i];float u=entryX(l,9),v=entryY(l,9);
    if(seen||ab(v)>194||u< -185||u>280||solid(u,v)||solid(l.x,l.y))continue;
    float step=dist(x-u,y-v);
    float ax=s.chapter==4?(j<8?96:12):s.chapter==5?(j<4?52:0):s.chapter==6?(j<4?-48:j<8?54:144):s.chapter==7?(j<8?-72:144):s.chapter==8?j*9:s.chapter==9?96:s.chapter==10?39:j<4?-48:96;
    float ay=s.chapter==4?(j<8?-80:0):s.chapter==5?(j<4?-80:j<8?-41:0):s.chapter==6?(j<4?80:j<8?0:80):s.chapter==7?(j<4?0:-80):s.chapter==8||s.chapter==9?80:s.chapter==10?12:-80;
    float score=ab(step-26)+.91*dist(u-ax,v-ay)+(mixBits(i+j*117+s.chapter*317)%14);
    if(score<best){best=score;sites24[j]=i;}
   }
   Lot l=lots[sites24[j]];x=l.x;y=l.y;
  }
 }
 return lots[sites24[TR.step]];
}
static int printer27(){return job24()==1&&chapterNote24()==4;}
#include "logic29.h"
static void ask27(int kind){
 if(kind==2&&useGrid29())kind=10;
 if(kind==1&&(chapterNote24()%3==2||chapterNote24()==6||chapterNote24()==19))kind=11;
 change29=gameTime;
 P27.modal=kind;P27.row=P27.col=P27.step=P27.fail=0;blockFire=1;
 P27.seed=3*s.chapter+TR.step+7;
 for(int j=0;j<4;j++)P27.answer[j]=kind==3?(P27.seed+3*j)%7:j;
 if(kind==10)P27.answer[0]=grid29(P27.seed);
 if(kind==11)for(int j=0;j<4;j++)P27.answer[j]=1;
 sound(18);
}
static Goal objective24(){
 Lot l=site24();int t=job24();
 if(G25.live&&(!t||printer27()))return (Goal){l.x+1.6*l.c-2.2*l.t*l.f,l.y+1.6*l.t+2.2*l.c*l.f,radio24[chapterNote24()][t+1],t?L"ПРИНТЕР":L"АРХИВ"};
 if(t==1)return (Goal){entryX(l,6.1)+2.36*l.c,entryY(l,6.1)+2.36*l.t,radio24[chapterNote24()][2],L"ЩИТОК"};
 return (Goal){t?entryX(l,9):l.x,t?entryY(l,9):l.y,radio24[chapterNote24()][t+1],t==0?L"ДОМ":t==1?L"РЕМОНТ":t==2?L"ОБОРОНА":L"ЭФИР"};
}
static int waves24(){return job24()==2?2+(s.chapter>=8):s.chapter==10?2:1;}
#include "posts32.h"
static void deploy24(Goal g,float d){
 if(G25.live&&job24()==2&&!P27.accept)return;
 if(G25.live&&(printer27()||(!job24()&&chapterNote24()%2==0)||job24()==3)){TR.wave=waves24();return;}
 if(G25.live){
  if(TR.wave>=waves24())return;
  int code=10+TR.step*4+TR.wave;
  if(!TR.wave&&!job24()&&s.chapter<10&&key[17]&&s.cool[1]<=0&&!torch){
   int seen=0;
   for(int i=0;i<16;i++)if(UTS[i].hp>0&&BTL.ai[i].group==code&&P27.alert[i]>=.58)seen=1;
   if(!seen){
    if(d<5){TR.wave=waves24();TR.practice[3]++;say(L"Прошёл тихо. Патруль не заметил тебя.");}
    return;
   }
  }
  if(locked()||d>(TR.wave?18:38))return;
  int active=call32(code);TR.wave++;
  if(TR.support)TR.support--;
  if(active&&TR.wave>1)say(L"Данил. Слышишь? Дальний патруль сворачивает к нам.");
  return;
 }
 if(d>38||locked()||TR.wave>=waves24()||(TR.wave&&d>16))return;
 Lot l=site24();float x=entryX(l,9),y=entryY(l,9);
 int n=(s.chapter==10?7:s.chapter==11?5:2)+(s.chapter>=6)+(s.level>=3)+(job24()==2)+(TR.step%3==1)-!!TR.support;
 int role=s.chapter>=10?DIVER:TR.wave?SPRINTER:s.chapter>=7?GUARD:TR.step%2?REBEL:RAIDER;
 BTL.phase=TR.wave>0;
 if(pack(n,x,y,1,role)||d<4){TR.wave++;if(TR.support)TR.support--;if(TR.wave>1)say(L"Подкрепление со стороны дороги!");}
}
static float target24(){return .2f+.1f*((chapterNote24()*5+3)%7);}
static float sweep24(){return .5+.48*sn(s.clock*(2.5+.15*s.level));}
static float band24(){return .09+.016*TR.more[2];}
static void complete24(int answer){
 if(answer){TR.notes[chapterNote24()]=answer;if(answer==1)TR.support=1+level25(5,1);else supplies(9+4*level25(5,2));}
 TR.practice[3]++;if(job24()==1)TR.practice[1]+=2;if(job24()==3)TR.practice[5]+=2;
 if(job24()==2)TR.practice[2]+=2;
 s.road=empty.road;

 if(s.chapter>=6&&job24()==2){G25.disaster++;G25.collapse=4;sound(7);}
 P27.accept=0;TR.step+=G25.live&&answer?4-TR.step%4:1;TR.wave=TR.read=0;TR.dial=s.hold=0;BTL.tag=-1;BTL.parts++;sound(4);save(0);
}
static void advance24(float d,float dt){
 if(G25.live&&job24()==2&&!P27.accept){
  if(d<3&&tap['E'])ask27(5);
  return;
 }
 if(d>2.65||locked()||TR.wave<waves24())return;
 int t=job24();
 if(G25.live&&t!=2){
  if(tap['E'])ask27(!t?1:printer27()?4:t==1?2:3);
  return;
 }
 if(t==3)TR.dial=cap(TR.dial+((tap[39]||key[39])-(tap[37]||key[37]))*dt*.65,0,1);
 if(!tap['E'])return;
 if((t==1&&ab(sweep24()-target24())>band24())||(t==3&&ab(TR.dial-target24())>band24()*.6)){
  sound(17);say(L"Совмести метку с зелёной полосой и нажми E.");return;
 }
 if(t==3){TR.read=1;blockFire=1;return;}
 if(!t){
  TR.practice[4]++;int i=sites24[TR.step];if(!(s.used[i]&2)){s.used[i]|=2;s.essence++;supplies(7);}
  say(L"Документы в сумке. Проверь соседние дома, пока есть время.");
 }else if(t==1){s.essence++;say(L"Готово. Остался запасной материал для сборки.");}
 else say(L"Двор свободен. Двигайся дальше.");
 if(G25.live&&TR.step%4==1){TR.read=1;blockFire=1;return;}
 complete24(0);
}
