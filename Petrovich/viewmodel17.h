static void pose17(int id,float phase,float weight){
 if(weight<=0)return;
 float t=cap(phase,0,1)*(frames17[id]-1);int i=t;float f=t-i;
 float *a=tracks17[id]+i*joints17*12,*b=i+1<frames17[id]?a+12*joints17:a;
 float *before=i>0?a-12*joints17:a,*after=i+2<frames17[id]?b+12*joints17:b;
 for(int j=0;j<joints17;j++)for(int k=0;k<12;k++){
  int x=j*12+k;float delta=b[x]-a[x];
  float left=.5*(b[x]-before[x]),right=.5*(after[x]-a[x]);
  float v=a[x]+f*(left+f*(3*delta-2*left-right+f*(left+right-2*delta)));
  v=cap(v,delta<0?b[x]:a[x],delta<0?a[x]:b[x]);
  skin17[j][k]+=(v-skin17[j][k])*weight;
 }
}
#include "grip30.h"
static int grip29;
static void drawRig33(float phase,float lens,int gun){
 float aim=grip29?0:m.aim*(1-.98*sn(3.141593f*phase)),hip=1-aim;
 glMatrixMode(5889);glPushMatrix();glLoadIdentity();double q17=.154*640/lens;glFrustum(-q17,q17,-q17*.5625,q17*.5625,.154,6);glMatrixMode(5888);
 float t=s.clock/1.98333f,w=m.walkCycle;
 pose17(0,t-(int)t,1);pose17(1,w-(int)w,cap(m.pace*hip*(grip29?.21:.87),0,1));
 if(!grip29&&gun==SIDEARM&&s.cd>0&&s.cd<=.23){
  float fire=1-s.cd/.23f;pose17(2,fire,1-ease33((fire-.62)/.38));
 }
 if(!grip29&&gun==SIDEARM&&s.reload>0)pose17(s.ammo?3:4,phase,ease33(phase*10)*ease33((1-phase)*10));
 if(grip29==2)support30(gun);
 // Keep the rear sight below the reticle. glTF +Z is forward, +Y is up.
 float reloadLift=sn(3.141593f*phase);
 float right=.127f*hip-.100f*aim-.042f*reloadLift,up=-.239f+.115f*aim+.065f*reloadLift;
 glTranslatef(.085f-.068f*aim,right*-1,up);
 glRotatef(aim*13.9,1,0,0);glRotatef(-5.16f*aim,0,0,1);
 float basis[]={0,1,0,0,0,0,1,0,1,0,0,0,0,0,0,1};glMultMatrixf(basis);
 float mv[16];glGetFloatv(2982,mv);
 glEnable(TEX);glEnableClientState(32884);glEnableClientState(32885);glEnableClientState(32888);
 glVertexPointer(3,5126,32,stream17);glNormalPointer(5126,32,&stream17[0][3]);glTexCoordPointer(2,5126,32,&stream17[0][6]);
 glColor4ub(255,255,255,255);
 int night=s.chapter==5||s.chapter==9;
 if(hands17)activate(hands17);
 else glDisable(3042);
 for(int m0=0;m0<(grip29||dawn23()||G25.cut||G25.pin||BTL.gun==KEY25||BTL.punch>0?1:4);m0++){
  Part17 r=parts17[m0];
  if(m0<2){
   if(hands17){
    for(int k=2;k>0;k--){activeTex(33984+k);glBindTexture(TEX,130+m0*3+k);}
    activeTex(33987);glBindTexture(TEX,136);activeTex(33984);
    set4(uScene17,m0,night?.19:s.chapter>=10?.55:1,wet,cap(BTL.burst*14,0,1));
    set4(uView17,s.yaw-.24f-(s.chapter-4)*.076f,s.pitch,elevation16(),cap(1-.8*m.exposure-.38*rain+bolt*.7,.13,1.5));
   }
   glBindTexture(TEX,130+m0*3);
  }
  float maxZ=-99;
  for(U i=0;i<r.n;i++){
   V17 *v=r.v+i;float *p=stream17[i];
   for(int a=0;a<6;a++)p[a]=0;
   for(int j=0;j<4;j++)if(v->weight[j]>0){
    float *mat=skin17[(int)v->bone[j]];
    for(int a=0;a<3;a++,mat+=4){
     p[a]+=v->weight[j]*(mat[0]*v->pos[0]+mat[1]*v->pos[1]+mat[2]*v->pos[2]+mat[3]);
     p[a+3]+=v->weight[j]*(mat[0]*v->normal[0]+mat[1]*v->normal[1]+mat[2]*v->normal[2]);
    }
   }
   p[6]=v->uv[0];p[7]=v->uv[1];
   if(m0==1&&v->pos[2]>maxZ){
    maxZ=v->pos[2];float q[3];
    for(int a=0;a<3;a++)q[a]=mv[a]*p[0]+mv[a+4]*p[1]+mv[a+8]*p[2]+mv[a+12];
    flashX17=640-lens*q[0]/q[2];flashY17=360+lens*q[1]/q[2];
   }
  }
  glDrawElements(4,r.indices,5125,r.idx);
 }
 if(hands17)activate(0);else glEnable(3042);
 glDisableClientState(32884);glDisableClientState(32885);glDisableClientState(32888);glDisable(TEX);
 glMatrixMode(5889);glPopMatrix();glMatrixMode(5888);
}

static void drawHands17(float phase,float lens){drawRig33(phase,lens,BTL.gun);}
