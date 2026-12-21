#include "anim27.h"
static void poseAsset23(int id,int frame){
 Model18 *a=lib18+id;
 for(int j=0;j<a->count;j++)a->mesh[j].v+=frame*32*actorCount20[id][j];
 asset18(id);
 for(int j=0;j<a->count;j++)a->mesh[j].v-=frame*32*actorCount20[id][j];
}
static void villager23(int id,float x,float y,float a,float t){
 if(range(x,y)>55)return;
 glPushMatrix();glTranslatef(x,y,altitude(x,y)+.012);glRotatef(a,0,0,1);
 if(id==53){
  glRotatef(1.3*sn(t*2.7),0,1,0);asset18(53);
  glTranslatef(-.118,-.008,1.55);tint20=0xff4242;asset18(52);tint20=0xffffff;
  glPopMatrix();return;
 }
 int frame=id==27?(int)(t*25)%24:id==24?0:(int)(t*(id==23?2:1.2))%12;
 if(id==24)glRotatef(3*sn(t*2.7),0,1,0);
 if(t>=0&&id!=24&&!casting&&range(x,y)<20)
  poseSmooth30(id,t*(id==27?25:id==23?2:1.2),0,id==27?24:12);
 else poseAsset23(id,frame);
 glPopMatrix();
}
static int dawn23(){return page==5&&s.scene==1&&age<18&&!sub;}
static void crowd23(){
 if(s.warm>0&&s.oldtown&&page==1){
  float turn=angle(s.x-s.nx,s.y-s.ny)*57.29578;
  villager23(27,s.nx,s.ny,turn,s.fort==s.stage?.08:s.clock*2.35);
 }
 float t=dawn23()?age:18+s.clock;
 float panic=ease(s.cool[1]);
 if(s.chapter!=4){
  float x=s.chapter==11?93:7,y=s.chapter==11?1:-2;
  villager23(25,x,y,angle(s.x-x,s.y-y)*57.2958,t);
  float q=t*.8;int j=(int)(q/4);q-=4*j;
  float u=x-4+(j%2?4-q:q);
  if(!solid(u,y+.8))villager23(27,u,y+.8,j%2?180:0,t);
  return;
 }
 if(s.stage>0&&!dawn23()){
  villager23(53,9.3,1,angle(s.x-9.3,s.y-1)*57.2958,t);
  float q=t*.8;int n=(int)(q/5);q-=5*n;
  villager23(27,4+(n%2?5-q:q),-2,n%2?180:0,t);
  return;
 }
 villager23(53,7,1,178+17*sn(t*1.35),t);
 for(int i=0;i<5;i++){
  float side=i%2?1:-1,q=ease((t-11-.52*i)/3.2);
  float x=5.1+i*.92,y=1+side*(1.85+(1-q)*(4+i*.33)+panic);
  if(i==1||i==2||i==4){
   if(i==2)villager23(23,x,y,angle(7-x,1-y)*57.2958,t+i);
   else villager23(27,x,y,q<1?-side*90:angle(7-x,1-y)*57.2958,q<1?t+i:.06+.022*sn(t*1.6+i));
  }else villager23(25,x,y,angle(7-x,1-y)*57.2958,t+i);
 }
 villager23(24,5.25,-1.35,47+22*sn(t),t);
}
