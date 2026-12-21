static int uLocal30,uLook30,uGrade30,uHistory30;
#include "lamps35.h"
static void light30(){
 if(!shader||!opt[10])return;
 float best=19,x=0,y=0,z=0,power=0;
 if(page&&!s.run.drive){
  for(int j=0;j<12;j++){
   if(j<5&&!URBAN)continue;
   if(j==5&&s.chapter!=5)continue;
   if(j>5&&blast[j-6]<=0)continue;
   float a=j<5?fires[j][0]:j==5?28:px(j-6),b=j<5?fires[j][1]:j==5?-6:py(j-6);
   float d=range(a,b);if(d>=best)continue;
   best=d;x=a;y=b;z=altitude(a,b)+1.4;power=j>5?4*blast[j-6]:1.32+.14*sn(s.clock*19+j);
  }
  int room=cabin();
  if(room>=0){
   x=lots[room].x;y=lots[room].y;z=altitude(x,y)+2.78;
   power=s.used[room]&32?0:.91;
  }
 }
 if(page==1&&G25.cut==6&&G25.time>=2.1){
  float t=G25.time-2.1;
  x=18.6+7.4*cap(t/.59,0,1);y=0;z=altitude(x,y)+1.42;
  power=t<.59?2.45:1.75+.29*sn(24*t)+9*(1-ease((t-.59)/.98));
 }else if(page==1&&s.chapter==10&&(G25.mask&16)&&range(26,0)<best){
  x=26;y=0;z=altitude(x,y)+1.4;power=1+.22*sn(s.clock*15);
 }
 float a[16],p[3];glGetFloatv(2982,a);
 for(int j=0;j<3;j++)p[j]=a[j]*x+a[j+4]*y+a[j+8]*z+a[j+12];
 activate(shader);fixtures35(a);set4(uLocal30,p[0],p[1],p[2],power);
 set4(uLook30,cap(BTL.burst*15,0,1),m.exposure,wet,s.chapter==7);activate(0);
}
