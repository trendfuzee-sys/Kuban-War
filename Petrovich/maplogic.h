#include "stanitsa.h"
#include "level22.h"
static int lane(int n){
 if(n==0||n==2||n==-2)return 1;
 switch(s.chapter){
 case 4:return 1;
 case 5:return n==-1||n==1||n==5;
 case 6:return 1;
 case 7:return n==-1||n==3;
 case 8:return n==3||n==-4;
 case 9:return n!=-3&&n!=5;
 case 10:return n==1||n==4;
 default:return n==-1||n==4||n==6;
 }
}
static float channelY(){return s.chapter==7?-40:s.chapter==10?40:600;}
static int water(float x,float y){
 if(s.chapter==10)return y>31&&(ab(x-46)>2.82||y>50.6);
 if(s.chapter==4){
  if(ab(y-ponura(x))>bank(x))return 0;
  return ab(x+96)>3.45&&ab(x-48)>3.45&&ab(x-192)>3.45;
 }
 if(ab(y-channelY())>=5.4)return 0;
 int n=(int)((x+504)/48)-10;
 return !lane(n)||ab(x-n*48)>3.5;
}
static const W *zone(){
 switch(s.chapter){
 case 4:return L"Сады Новотитаровской";
 case 5:return L"Станичный клуб";
 case 6:return L"Студенческий квартал";
 case 7:return L"Заводской канал";
 case 8:return L"Степная застава";
 case 9:return L"Погасший проспект";
 case 10:return L"Старая пристань";
 default:return L"Последний кордон";
 }
}
// Road centre lines are shared by the map, the simulation and the mesh.
static float avenue(int j,float x){
 if(s.chapter==4)return villageRoad(j,x);
 float b=j*80,gate=j?1:cap((ab(x)-12)/27,0,1);
 if(URBAN&&!j&&x>0&&x<110)return b;
 float t=x*.025+j*.93;
 float dy=s.chapter==4?11*sn(t)+4*sn(t*1.72):s.chapter==5?12*sn(t*1.19-.53):
 s.chapter==6?7*sn(t*1.26):s.chapter==7?5*sn(t*1.4):s.chapter==8?13*sn(t*.85+1.4):
 s.chapter==9?8*sn(t*.81-2):s.chapter==10?6*sn(t*1.62):10*sn(t*.91-1.6);
 if(!j&&s.chapter==10)gate*=cap((ab(x)-52)/18,0,1);
 if(!j&&s.chapter==11)gate*=cap(ab(x-94)/30,0,1);
 if(URBAN&&!j&&x>0)gate=cap((x-110)/30,0,1);
 if(j&&s.chapter!=10)dy+=7*sn(.014*x+j*1.73+s.chapter)+4*cs(.032*x+.71*s.chapter);
 if(!j&&!URBAN&&s.chapter!=10)dy+=6*sn(.042*x+s.chapter);
 return b+gate*dy;
}
static float sideStreet(int j,float y){
 if(s.chapter==4)return villageSide(j,y);
 float width=s.chapter==10?1.5:URBAN?8:16;
 if(channelY()<300)width*=cap((ab(y-channelY())-6)/18,0,1);
 return j*48+width*(.69*sn(y*.027+j*1.31+s.chapter)+.31*cs(y*.043-j))*sn(y*.03927);
}
static float laneWidth(int j){return j?3.43:URBAN?5.28:s.chapter==8?3.71:4.85;}
static int roadside(int j,float x){
 float y=avenue(j,x);int k=(int)((x+504)/48)-10;
 return !lane(k)||ab(x-sideStreet(k,y))>5.1;
}
// Spurs and short roads end inside districts. Shared with the paper map.
static int link13(int vertical,int n,float t){
 if(s.chapter==10&&(vertical?t>=29:n>0))return 0;
 if(s.chapter==4)return villageLink(vertical,n,t);
 if(!n)return 1;
 if(!vertical){
  if(s.chapter==8&&n==-2)return t<56;
  if(s.chapter==4&&n==2)return t>-116;
  if(s.chapter==7&&n==1)return t<160;
  if(s.chapter==10&&n==-1)return t>-94;
  if(s.chapter==11&&n==2)return t<-12||t>84;
  if(s.chapter==5&&n==-1)return t>-72;
  return 1;
 }
 if(channelY()<300&&ab(t-channelY())<28)return 1;
 if(n==-2||n==2)return 1;
 U h=mixBits((n+8)*151+s.chapter*713);
 return h%4==0?t<84:h%4==1?t>-78:h%4==2?ab(t)<157:1;
}
static float relief[237][281];
static float altitude(float x,float y){
 if(below22())return floor22(x);
 if(s.chapter==10&&y>=28)return 0;
 float u=cap(x*.5+116,0,279.99),v=cap(y*.5+118,0,235.99);
 int i=u,j=v;u-=i;v-=j;
 float *p=&relief[j][i],*q=&relief[j+1][i];
 return (p[0]+u*(p[1]-p[0]))*(1-v)+(q[0]+u*(q[1]-q[0]))*v;
}
static float smooth13(float a){a=cap(a,0,1);return a*a*(3-2*a);}
static float hillside(float x,float y){
 float c=s.chapter;
 float a=CAMP?7.3:URBAN?2.45:s.chapter==11?5.3:4.7;
 float z=a*(.78*sn(x*.028+c)+.54*cs(y*.036+c*.8)+.39*sn(x*.047-y*.023+c*2))+.42*sn(.083*y+.071*x);
 if(s.chapter==4)z*=smooth13((ab(y-ponura(x))-bank(x)-4)/24);
 if(channelY()<300)z*=smooth13((ab(y-channelY())-8)/42);
 float k=URBAN?dist(x-cap(x,0,101),y):dist(x,y);
 return z*smooth13((k-14)/(URBAN?43:32));
}
