static void warningRing(float x,float y,float r,U tint){
 color(tint,216);glBegin(8);
 for(int j=0;j<=60;j++){
  float t=j*.10472;
  glVertex3f(x+cs(t)*r,y+sn(t)*r,.12);
  glVertex3f(x+cs(t)*(r-.116),y+sn(t)*(r-.116),.12);
 }glEnd();
}
static void pose22(Unit f,Tactics a,int i){
 Gait33 g=gait33[i];float breath=sn(s.clock*2.7+i*2.7);
 float stride=sn(g.phase*.2617994)*g.stride;
 float windup=(a.role==GUNNER||a.role==SCOPE?3:-7)*g.brace;
 glRotatef(.68*breath+windup-10*g.flinch-4*g.fire+2.6*g.stride,0,1,0);
 glRotatef(1.48*stride-3.1*g.lean-1.45*g.turn+3.3*g.flinch*sn(i*4),1,0,0);
}
static void fighter(int i,int id){
 Unit f=UTS[i];Tactics a=BTL.ai[i];
 float k=sizeOfFoe(a.role);
 float scale[]={k,0,0,0,0,k,0,0,0,0,k,0,0,0,0,1};
 glPushMatrix();glTranslatef(f.x,f.y,.02+altitude(f.x,f.y));glRotatef(face33(i),0,0,1);glMultMatrixf(scale);
 pose22(f,a,i);
 if(skin20(i))actor20(i);else model(id,0,0,0,0);
 int kit=a.role==HOUND?69:a.role==SCOPE?70:a.role==MORTAR?72:a.role==BELL?71:a.role==CAPTAIN?73:a.role==GUNNER?70:a.role==CALLER?71:a.role==DIVER?72:a.role==GUARD?69:0;
 if(kit&&!skin20(i))model(kit,0,0,0,0);
 glPopMatrix();
 glDepthMask(0);
 if(P27.shot[i]>0){
  glBegin(1);color(0xffcf84,182);glVertex3f(f.x,f.y,1.4);
  glVertex3f(a.tx,a.ty,1.38);glEnd();
 }
 if(a.lock>0&&a.role!=GUNNER){
  if(chief19(a.role)||a.role==GUNNER||a.role==DIVER){
   U tint=a.role==CAPTAIN?0xc478ff:0xff4821;
   warningRing(a.tx,a.ty,radius19(a.role),tint);
   float w=flank19(a.role);
   if(w){warningRing(a.tx-w,a.ty,2.45,tint);warningRing(a.tx+w,a.ty,2.45,tint);}
   if(chief19(a.role))warningRing(a.tx,a.ty,.13+radius19(a.role)*a.lock/windup19(a.role),0xffbd66);
   glBegin(1);color(tint,242);glVertex3f(f.x,f.y,k*1.39);glVertex3f(a.tx,a.ty,.16);glEnd();
  }
  glEnable(TEX);glBindTexture(TEX,5);glBlendFunc(770,1);glBegin(7);
  float r=.64+.18*sn(20*a.lock);color(a.role==CALLER?0x33ffb1:a.role==CAPTAIN?0xca64ff:0xff5e21,245);
  quad(f.x+.32*cs(f.face*.017453),f.y+.32*sn(f.face*.017453),1.48*k,r*sn(s.yaw),-r*cs(s.yaw),r);
  glEnd();glBlendFunc(770,771);glDisable(TEX);
 }
 if(chief19(a.role)&&a.max>0&&range(f.x,f.y)>48){
  float x=.46*sn(s.yaw),y=-.46*cs(s.yaw);
  glBegin(7);color(DARK,215);quad(f.x,f.y,k*2.08,x,y,.048);
  float v=cap(f.hp/a.max,0,1);
  color(a.lock>0?0xff4924:a.role==CAPTAIN?0xd280fa:a.group?0xffb64f:0xcacccd,255);
  quad(f.x+x*(v-1),f.y+y*(v-1),k*2.08,x*v,y*v,.029);glEnd();
 }
 glDepthMask(1);
}
static void impactFX(){
 for(int i=0;i<20;i++){
  Brass14 b=cases14[i];if(b.t<=0||range(b.x,b.y)>11)continue;
  float spin=b.t*29,dx=.031*cs(spin),dy=.031*sn(spin),z=b.z-altitude(b.x,b.y);
  glBegin(7);color(b.shell?0xa73118:0xe9ad45,255);quad(b.x,b.y,z,dx,dy,.009);
  color(0xffdb88,255);quad(b.x+.86*dx,b.y+.86*dy,z,dx*.14,dy*.14,.0095);glEnd();
 }
 if(seals())for(int i=0;i<3;i++)if(!(BTL.final&(1<<i))){
  float x=runeX(i),y=runeY(i),r=.56+.07*sn(gameTime*4+i);
  warningRing(x,y,1,0xaa58ee);
  glEnable(TEX);glBindTexture(TEX,5);glDepthMask(0);glBlendFunc(770,1);glBegin(7);
  color(0xa037ff,255);quad(x,y,1.62,2*sn(s.yaw),-2*cs(s.yaw),2);glEnd();
  glDisable(TEX);glBlendFunc(770,771);glBegin(3);color(0xfde5ff,255);
  for(int j=0;j<11;j++){
   float t=gameTime+j*1.88496;
   glVertex3f(x+sn(s.yaw)*r*cs(t),y-cs(s.yaw)*r*cs(t),1.62+r*sn(t));
  }glEnd();glDepthMask(1);
 }
 if(BTL.blastTime>0){
  glDepthMask(0);glEnable(TEX);smoke(s.yaw,BTL.bx,BTL.by,.35,gameTime,1.8*BTL.blastTime);glDisable(TEX);glDepthMask(1);
 }
 if(BTL.spark>0){
  glBegin(1);color(0xffcd6e,245);
  for(int j=0;j<14;j++){
   float t=.13-BTL.spark,r=1.4+j%4;
   float x=BTL.sx+r*t*cs(j*2.4),y=BTL.sy+r*t*sn(j*2.4),z=BTL.sz+t*(j%7-2)-5*t*t;
   glVertex3f(x,y,z);glVertex3f(x+.092*cs(j*2.4),y+.092*sn(j*2.4),z+.035);
  }glEnd();
 }
}
