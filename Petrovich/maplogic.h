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
