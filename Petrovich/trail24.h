#include "radio24.h"
static int chapterNote24(){return 3*(s.chapter-4)+TR.step/4;}
static int job24(){static const int order[][4]={{0,1,2,3},{2,0,1,3},{1,2,0,3},{0,2,1,3}};return order[chapterNote24()%4][TR.step%4];}
static int sites24[12],zone24=-1;
static Lot site24(){
 plan();
 if(zone24!=s.chapter){
  zone24=s.chapter;float x=0,y=0;
  for(int j=0;j<12;j++){
   float best=9999;
   for(int i=1;i<100;i++){
    if(i%7==0||beacon(i)||i==3)continue;
    int seen=0;for(int k=0;k<j;k++)if(sites24[k]==i)seen=1;
    Lot l=lots[i];float u=entryX(l,9),v=entryY(l,9);
    if(seen||ab(v)>194||u< -185||u>280||solid(u,v)||solid(l.x,l.y))continue;
    float score=ab(dist(x-u,y-v)-(235+(j*31+s.chapter*23)%100))+(mixBits(i+j*117+s.chapter*317)%47);
    if(score<best){best=score;sites24[j]=i;}
   }
   Lot l=lots[sites24[j]];x=l.x;y=l.y;
  }
 }
 return lots[sites24[TR.step]];
}
static Goal objective24(){
 Lot l=site24();int t=job24();
 return (Goal){t?entryX(l,9):l.x,t?entryY(l,9):l.y,radio24[chapterNote24()][t+1],t==0?L"ДОМ":t==1?L"РЕМОНТ":t==2?L"ОБОРОНА":L"ЭФИР"};
}
static int waves24(){return job24()==2?2+(s.chapter>=8):1;}
static void deploy24(Goal g,float d){
 if(d>38||locked()||TR.wave>=waves24()||(TR.wave&&d>16))return;
 Lot l=site24();float x=entryX(l,9),y=entryY(l,9);
 int n=2+(s.chapter>=6)+(s.level>=3)+(job24()==2)+(TR.step%3==1)-!!TR.support;
 int role=s.chapter>=10?DIVER:TR.wave?SPRINTER:s.chapter>=7?GUARD:TR.step%2?REBEL:RAIDER;
 BTL.phase=TR.wave>0;
 if(pack(n,x,y,1,role)||d<4){TR.wave++;TR.support=0;if(TR.wave>1)say(L"Подкрепление со стороны дороги!");}
}
static float target24(){return .2f+.1f*((chapterNote24()*5+3)%7);}
static float sweep24(){return .5+.48*sn(s.clock*(2.5+.15*s.level));}
static float band24(){return .09+.016*TR.more[2];}
static void complete24(int answer){
 if(answer){TR.notes[chapterNote24()]=answer;if(answer==1)TR.support=1;else supplies(9);}
 TR.practice[3]++;if(job24()==1)TR.practice[1]+=2;if(job24()==3)TR.practice[5]+=2;
 if(job24()==2)TR.practice[2]+=2;
 s.road=empty.road;
 TR.step++;TR.wave=TR.read=0;TR.dial=s.hold=0;BTL.tag=-1;BTL.parts++;sound(4);save(0);
}
static void advance24(float d,float dt){
 if(d>2.65||locked()||TR.wave<waves24())return;
 int t=job24();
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
 complete24(0);
}
