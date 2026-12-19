static int lane(int n){
 if(n==0||n==2||n==-2)return 1;
 switch(s.chapter){
 case 4:return n%2==0;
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
 float b=j*80,gate=cap((ab(x)-12)/27,0,1);
 if(URBAN&&!j&&x>0&&x<110)return b;
 float t=x*.025+j*.93;
 float dy=s.chapter==4?11*sn(t)+4*sn(t*1.72):s.chapter==5?12*sn(t*1.19-.53):
 s.chapter==6?7*sn(t*1.26):s.chapter==7?5*sn(t*1.4):s.chapter==8?13*sn(t*.85+1.4):
 s.chapter==9?8*sn(t*.81-2):s.chapter==10?6*sn(t*1.62):10*sn(t*.91-1.6);
 if(!j&&s.chapter==10)gate*=cap((ab(x)-52)/18,0,1);
 if(!j&&s.chapter==11)gate*=cap(ab(x-94)/30,0,1);
 if(URBAN&&!j&&x>0)gate=cap((x-110)/30,0,1);
 return b+gate*dy;
}
static float sideStreet(int j,float y){
 float width=URBAN?3:6.4;
 if(channelY()<300)width*=cap((ab(y-channelY())-6)/18,0,1);
 return j*48+width*sn(y*.039+j*1.31+s.chapter)*sn(y*.03927);
}
static float laneWidth(int j){return j?3.43:URBAN?5.28:s.chapter==8?3.71:4.85;}
static int roadside(int j,float x){
 float y=avenue(j,x);int k=(int)((x+504)/48)-10;
 return !lane(k)||ab(x-sideStreet(k,y))>5.1;
}
