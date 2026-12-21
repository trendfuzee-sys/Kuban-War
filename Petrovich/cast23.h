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
  float talking=page==5&&s.scene==1?ease33((t-14.2)/.4)*(1-ease33((t-17.5)/.5)):0;
  glRotatef(1.15*sn(t*2.7)+talking*1.5*sn(t*7),0,1,0);
  glRotatef(.7*sn(1.9*t),1,0,0);asset18(53);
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
static float shortest34(float a,float b,float u){
 float r=(b-a)*.017453293;
 return a+angle(cs(r),sn(r))*57.29578*u;
}
static void walk34(float x,float y,float face,float phase,float speed){
 if(range(x,y)>55)return;
 glPushMatrix();glTranslatef(x,y,altitude(x,y)+.012);
 glRotatef(face,0,0,1);glRotatef(2.4*speed,0,1,0);
 if(range(x,y)<28)gaitPose33(27,wrap33(phase),0,24,speed);
 else poseAsset23(27,speed<.25?0:(int)wrap33(phase));
 glPopMatrix();
}
static void stroll34(float x,float y,float length,float t){
 float leg=length/.95+1.23;
 int i=(int)(t/leg);float a=t-i*leg;
 float turn=ease33((a-leg+1.04)/.96);
 float u=cap(a/(leg-1.1),0,1);
 float d=length*(u*u*(3-2*u)),pace=ease33(u*5)*ease33(5*(1-u));
 walk34(x+(i%2?length-d:d),y,(i%2?180:0)+180*turn,d*15.3,pace);
}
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
  if(!solid(x-2,y+.8))stroll34(x-4,y+.8,4,t);
  return;
 }
 if(s.stage>0&&!dawn23()){
  villager23(53,9.3,1,angle(s.x-9.3,s.y-1)*57.2958,t);
  stroll34(4,-2,5,t);
  return;
 }
 villager23(53,7,1,178+17*sn(t*1.35),t);
 for(int i=0;i<5;i++){
  float side=i%2?1:-1,q=ease((t-11-.52*i)/3.2);
  float x=5.1+i*.92,y=1+side*(1.85+(1-q)*(4+i*.33)+panic);
  if(i==1||i==2||i==4){
   if(i==2)villager23(23,x,y,angle(7-x,1-y)*57.2958,t+i);
   else{
    float face=shortest34(-side*90,angle(7-x,1-y)*57.2958,ease33((q-.64)/.36));
    walk34(x,y,face,q*(4+i*.33)*15.3,ease33(q*6)*ease33((1-q)*5));
   }
  }else villager23(25,x,y,angle(7-x,1-y)*57.2958,t+i);
 }
 villager23(24,5.25,-1.35,47+22*sn(t),t);
}
