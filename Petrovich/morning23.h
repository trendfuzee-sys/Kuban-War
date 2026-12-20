// The opening borrows the camera only. All prop positions are local to the same house.
static void morningCamera23(){
 plan();Lot l=lots[3];float t=age;
 float wake=ease((t-.35)/2.25),reach=ease((t-2.55)/1.8),lift=ease((t-4.45)/1.16);
 float walk=ease((t-5.8)/3.35);
 float x=-.51*reach*(1-lift),y=.65-2.35*reach-5.32*walk;
 s.x=l.x+x*l.c-y*l.t;s.y=l.y+x*l.t+y*l.c;
 s.z=.65+.95*wake-.2*reach+.2*lift+.034*sn(31*walk);
 s.yaw=angle(l.c,l.t)-1.570796-.46*reach*(1-lift);
 s.pitch=.68-.88*wake-.45*reach+.56*lift-.25*walk+.16*ease((t-10.4)/.8);
 if(t>=12){
  float u=ease((t-12)/6);s.x=.4+2.35*u;s.y=1.1-.94*u;s.z=1.78-.19*u;
  s.yaw=angle(7-s.x,1-s.y);s.pitch=-.085;
 }
 if(t<2.3){s.pitch=-.68+.54*wake;s.yaw+=.34*(1-wake);}
 if(t>5.84&&t<7.54)s.pitch-=.71*sn((t-5.84)*1.848);
 if(t>9.65&&t<12){
  float w=ease((t-9.65)/1.8),jump=ease((t-9.6)/1.7);
  float q=.21+3.9*jump,x=q-2.28+.5*w,y=-13.22;
  s.x=l.x+x*l.c-y*l.t;s.y=l.y+x*l.t+y*l.c;s.z=.95-.29*w;
  float dx=q-x,dy=-10.65-jump*1.1-y;
  s.yaw=angle(dx*l.c-dy*l.t,dx*l.t+dy*l.c);s.pitch=-.13-.08*w;
 }
 s.clock=t;
}
static float throw24(float t){return -.10*ease((t-8.8)/.36)+.20*ease((t-9.16)/.27);}
static void morningProps23(){
 if(!dawn23()||age>=12)return;
 Lot l=lots[3];float t=age,grab=ease((t-4.45)/1.16);
 float fly=cap((t-9.43)/.94,0,1),jump=ease((t-9.6)/1.7);
 glPushMatrix();glTranslatef(l.x,l.y,altitude(l.x,l.y));glRotatef(l.deg,0,0,1);
 for(int i=0;i<6;i++){
  float u=ease((t-(i<3?2.75:6.16)-.13*(i%3))/.91),side=i%2?1:-1;
  glPushMatrix();glTranslatef(side*(.15+.18*(i%3)+u*.79),-.65-(i>=3?2.45:0)-.26*(i%3)-.47*u,.064);
  glRotatef(i*41+u*110,0,0,1);glRotatef(90,0,1,0);glRotatef(u*570,0,0,1);asset18(44);glPopMatrix();
 }
 glPushMatrix();glTranslatef(-.99,-2.46,0);asset18(30);glPopMatrix();
 // Freeze the release pose before integrating the flight in house coordinates.
 float push=throw24(t),pitch=s.pitch,forward=.57+push,up=-.135+.3*push;
 float reach=forward*cs(pitch)-up*sn(pitch);
 float wx=-.16+.42*push,wy=-1.7-5.32*ease((t-5.8)/3.35)-reach;
 float wz=s.z+forward*sn(pitch)+up*cs(pitch)+altitude(s.x,s.y)-altitude(l.x,l.y);
 if(t>=9.65){wx=-.12;wy=-7.65;wz=1.31;}
 float bounce=cap((t-10.37)/.34,0,1);
 glPushMatrix();
 glTranslatef((-.99+(wx+.99)*grab)*(1-fly)-.59*fly-.11*bounce,
 (-2.46+(wy+2.46)*grab)*(1-fly)-10.84*fly-.26*bounce,
 (.81+(wz-.81)*grab)*(1-fly)+.29*fly+2.5*fly*(1-fly)+.49*bounce*(1-bounce));
 glRotatef(28-17*grab+fly*525+37*bounce,0,0,1);
 glRotatef(-48*grab+408*fly+18*sn(bounce*3.14159),0,1,0);
 glRotatef(-25*grab*(1-fly),1,0,0);
 asset18(29);glPopMatrix();
 glPushMatrix();glTranslatef(.21+jump*3.9,-10.65-jump*1.1,.03+.36*sn(jump*3.14159));
 glRotatef(26-106*jump,0,0,1);glRotatef(7*sn(t*5)+jump*4,1,0,0);asset18(28);glPopMatrix();glPopMatrix();
}
