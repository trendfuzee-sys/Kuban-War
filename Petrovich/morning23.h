// The opening borrows the camera only. All prop positions are local to the same house.
static void morningCamera23(){
 plan();Lot l=lots[3];float t=age;
 float wake=ease33((t-.35)/2.25),reach=ease33((t-2.55)/1.8),lift=ease33((t-4.45)/1.16);
 float walk=ease((t-5.8)/3.35);
 float x=-.51*reach*(1-lift),y=.65-2.35*reach-5.32*walk;
 s.x=l.x+x*l.c-y*l.t;s.y=l.y+x*l.t+y*l.c;
 s.z=.65+.95*wake-.2*reach+.2*lift+.029*sn(31.41593*walk)*sn(3.14159*walk);
 s.yaw=angle(l.c,l.t)-1.570796-.46*reach*(1-lift);
 s.pitch=-.68+.48*wake-.45*reach+.56*lift-.25*walk;
 s.yaw+=.34*(1-wake)+.021*sn(t*4.4)*(1-reach);
 float wind=ease33((t-8.74)/.42),release=ease33((t-9.16)/.27);
 s.pitch+=.089*wind-.146*release;s.yaw+=.064*(wind-release);
 if(t>=12){
  float u=ease((t-12)/6);s.x=.4+2.35*u;s.y=1.1-.94*u;s.z=1.78-.19*u;
  s.yaw=angle(7-s.x,1-s.y);s.pitch=-.085;
 }

 s.pitch-=.66*sn(3.141593*ease33((t-5.84)/1.7));
 if(t>=9.65&&t<12){
  float w=ease((t-9.65)/1.8),jump=ease((t-9.6)/1.7);
  float x=-2.73+1.18*w,y=-13.73-.41*w;
  s.x=l.x+x*l.c-y*l.t;s.y=l.y+x*l.t+y*l.c;s.z=.95-.29*w;
  float pan=ease33((t-10.44)/1.34);
  float dx=-.63+2.35*pan-x,dy=-10.98-.44*pan-y;
  s.yaw=angle(dx*l.c-dy*l.t,dx*l.t+dy*l.c);s.pitch=.079-.29*ease33((t-9.86)/.73)+.104*pan;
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
  float roll=u*(.68+.091*(i%3)),hop=.034*sn(3.14159*cap(3.2*u,0,1));
  glPushMatrix();glTranslatef(side*(.15+.18*(i%3)+roll),-.65-(i>=3?2.45:0)-.26*(i%3)-.47*u,.064+hop);
  glRotatef(i*41+u*110,0,0,1);glRotatef(90,0,1,0);glRotatef(u*570,0,0,1);asset18(44);glPopMatrix();
 }
 glPushMatrix();glTranslatef(-.99,-2.46,0);asset18(30);glPopMatrix();
 // The release point is sampled at the throw time, independent of subsequent cuts.
 float wind=throw24(t),pitch=t>=9.43?-.397:s.pitch;
 float forward=.462+wind,up=-.158+.3*wind;
 float reach=forward*cs(pitch)-up*sn(pitch);
 float wx=-.159+.42*wind,wy=-1.7-5.32*ease((t-5.8)/3.35)-reach;
 float wz=s.z+forward*sn(pitch)+up*cs(pitch)+altitude(s.x,s.y)-altitude(l.x,l.y);
 if(t>=9.43){
  float rx=l.x+7.02*l.t,ry=l.y-7.02*l.c;
  wz=1.6+forward*sn(pitch)+up*cs(pitch)+altitude(rx,ry)-altitude(l.x,l.y);
 }
 float xend=l.x-.7*l.c+11.1*l.t,yend=l.y-.7*l.t-11.1*l.c;
 float ground=altitude(xend,yend)-altitude(l.x,l.y);
 float bounce=cap((t-10.37)/.34,0,1),settle=ease33(bounce);
 glPushMatrix();
 glTranslatef((-.99+(wx+.99)*grab)*(1-fly)-.59*fly-.11*settle,
 (-2.46+(wy+2.46)*grab)*(1-fly)-10.84*fly-.26*settle,
 (.81+(wz-.81)*grab)*(1-fly)+(.287+ground)*fly+3.03*fly*(1-fly)+.29*bounce*(1-bounce));
 glRotatef(28-17*grab+fly*701+31*settle-l.deg*settle,0,0,1);
 glRotatef(-48*grab+408*fly+11*sn(bounce*3.14159),0,1,0);
 glRotatef(-25*grab*(1-fly)+12*settle,1,0,0);
 asset18(29);glPopMatrix();
 float hop=cap((t-9.72)/.58,0,1),run=cap((t-10.3)/1.17,0,1);
 float foot=sn(run*31.4159)*sn(run*3.14159);
 glPushMatrix();glTranslatef(.21+jump*3.9,-10.65-jump*1.1,.03+1.55*hop*(1-hop)+.065*ab(foot));
 glRotatef(26-106*jump,0,0,1);glRotatef(5*sn(t*5)+jump*4+10*foot,1,0,0);asset18(28);glPopMatrix();glPopMatrix();
}
