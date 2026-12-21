#include "gpu30.h"
static U tint20=0xffffff;
static void bind18(int unit,int map){
 activeTex(33984+unit);glBindTexture(TEX,map);activeTex(33984);
}
static void asset18(int id){
 Model18 *a=lib18+id;
 int leaves=id==10||id==11||id==M_BIRCH||id==M_PINE;
 int mask35=casting&&leaves&&sunPanel&&opt[10]>=2;
 if(mask35){
  glEnableClientState(32888);activate(shader);
  set4(uPose,0,0,0,0);set4(uProps,0,0,s.clock,0);
  set4(uAsset18,-1,0,batch30?2:1,0);
 }
 glEnableClientState(32884);
 if(!casting){
  glEnable(TEX);glEnableClientState(32885);glEnableClientState(32888);
  color(tint20,255);surface(id<3?4:3);
 }
 for(int j=0;j<a->count;j++){
  Mesh18 mesh=a->mesh[j];Mat18 mat=a->mat[mesh.mat];
  if(casting&&mat.glass)continue;
  if(mask35){glBindTexture(TEX,mat.map);glTexCoordPointer(2,5126,32,mesh.v+24);}
  if(!casting){
   visible30(mat.map);if(opt[10])visible30(mat.map+1);
   if(sunPanel&&opt[10]){bind18(2,mat.map+1);set4(uAsset18,id==19?3:id==18?2:1,mat.glass,batch30?2:leaves,id==22?-1:id<3);}
   glBindTexture(TEX,mat.map);glNormalPointer(5126,32,mesh.v+12);glTexCoordPointer(2,5126,32,mesh.v+24);
   if(mat.glass)glDepthMask(0);
  }
  glVertexPointer(3,5126,32,mesh.v);if(batch30)inst30(4,mesh.n,5125,mesh.idx,batch30);else glDrawElements(4,mesh.n,5125,mesh.idx);
  if(!casting&&mat.glass)glDepthMask(1);
 }
 glDisableClientState(32884);
 if(mask35){set4(uAsset18,0,0,0,0);activate(0);glDisableClientState(32888);}
 if(!casting){
  if(sunPanel&&opt[10])set4(uAsset18,0,0,0,0);
  surface(-1);glDisable(TEX);glDisableClientState(32885);glDisableClientState(32888);
 }
}
static void prop18(int i,float x,float y,float a){
 glPushMatrix();glTranslatef(x,y,altitude(x,y)+parking16(x,y)-.008);
 glRotatef(a,0,0,1);asset18(i);glPopMatrix();
}
static void verge18(){
 for(int n=-2;n<=2;n++)for(int x=-186;x<286;x+=6){
  if(ab(s.x-x)>46||!roadside(n,x)||!link13(0,n,x))continue;
  float y=avenue(n,x);
  if(range(x,y)>43||ab(y-channelY())<11)continue;
  U h=mixBits((x+231)*1171+(n+7)*317+s.chapter);
  for(int sign=-1;sign<=1;sign+=2){
   float b=y+sign*(laneWidth(n)+(URBAN?2.75:1.75));
   if(water(x,b)||(!casting&&(x-s.x)*cs(s.yaw)+(b-s.y)*sn(s.yaw)<-4))continue;
   if(range(x,b)<(casting?14:12+opt[10]*4)&&opt[10]){
    for(int k=-2;k<=2;k++){
     float u=x+k*.83f,v=avenue(n,u)+sign*(laneWidth(n)+.48+.85*ab(sn(h%114+k)));
     plant30(k==1&&h%3?1:0,u,v,h%360+k*71);
    }
   }
   if(casting)continue;
   if((int)(h%2)!=(sign==1))continue;
   if(h%7==0&&range(x,b)<26)prop18(8,x,b,h%360);
   else if(h%9==1&&range(x,b)<26)prop18(7,x,b,54);
   else if(h%11==3&&range(x,b)<26)prop18(9,x,b,90);
  }
 }
 flush30(0,10);flush30(1,11);
}
