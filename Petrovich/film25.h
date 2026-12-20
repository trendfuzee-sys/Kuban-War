static float take25(){return ease((G25.time-length25(G25.cut)+1.55)/1.16);}
static void at25(int id,float x,float y,float z,float yaw,float pitch,float roll){
 glPushMatrix();glTranslatef(x,y,z);glRotatef(yaw,0,0,1);glRotatef(pitch,0,1,0);glRotatef(roll,1,0,0);asset18(id);glPopMatrix();
}
static void props25(){
 Gear25 *a=&G25;float t=a->time;
 if(a->thrown)at25(31,a->gx,a->gy,a->gz,0,a->fuse*425,37);
 if(a->rocket){glEnable(TEX);glDepthMask(0);glBindTexture(TEX,5);glBegin(7);color(0xff9a32,255);quad(a->rx,a->ry,a->rz-altitude(a->rx,a->ry),.17*sn(s.yaw),-.17*cs(s.yaw),.15);glEnd();glDepthMask(1);glDisable(TEX);}
 if(!a->live)return;
 if(a->evac>0&&!below22()){
  float cx=a->civilianX,cy=a->civilianY;
  villager23(27,cx,cy,angle(s.x-cx,s.y-cy)*57.2958,s.clock*1.6);
 }
 if(s.chapter==10&&(a->cut==6||a->mask&16)&&range(46,36)<72){
  for(int j=0;j<(opt[10]>=2?22:12);j++){
   float x=46+(j%2?1:-1)*(3.1+(j/2)*1.95),u=phase06(s.clock*.067+j*.384);
   glPushMatrix();glTranslatef(x,51-19.7*u,-1.62+u*.88);
   glRotatef(-90,0,0,1);tint20=0x399aff;poseAsset23(40,((int)(s.clock*12)+j*7)%24);tint20=0xffffff;if(j%4==0){glTranslatef(.07,0,1.61);asset18(45);}glPopMatrix();
  }
 }
 int id=pickup25();float lift=id&&a->cut?take25():0;
 if(s.chapter==4){
  Lot l=lots[3];float x=l.x-.7*l.c+11.1*l.t,y=l.y-.7*l.t-11.1*l.c;
  if(range(x,y)<40){
   float z=altitude(x,y);at25(37,x,y,z-.065,0,0,0);
   if(id==1&&page==1)at25(29,x-.19*lift,y-.17*lift,z+.287+.71*lift,23+55*lift,-50*lift,12);
  }
 }
 if(!id||page!=1)return;
 Goal g=storyGoal25();float x=g.x,y=g.y,z=altitude(x,y);
 if(id==2){
  float dig=ease((t-.8)/4),swing=sn((t-.85)*6.684),active=ease(t*2)*(1-ease((t-4.25)*2));
  at25(38,x+.54*dig,y+.31*dig,z-.035-.15*dig,16,0,0);
  at25(17,x,y,z-.38+.4*dig,4,0,0);
  if(active>0)at25(36,x-.29+.19*swing,y-.09,z+.61-.16*swing+.46*(1-active),19,59+16*swing,28);
  if(dig>.75)at25(42,x-.32*lift,y-.12*lift,z+.39+.69*lift,70-35*lift,0,87*(1-lift));
  villager23(53,x+.97,y+.65,205,t);
 }
 if(id==3){
  villager23(26,x+.39,y,180,t);
  glPushMatrix();glTranslatef(x-.14-.33*lift,y,z+1.12-.06*lift);glRotatef(80-80*lift,0,0,1);model(68,0,0,0,0);glPopMatrix();
 }
 if(id==4){
  at25(41,x+.39,y+.4,z+.18,92,-90,0);
  at25(43,x-.25*lift,y-.19,z+.1+.82*lift,31,0,87*(1-lift));
 }
 if(id==5){
  at25(34,x+4.32,y+1.29,z-1.91,6,13,7);
  at25(32,x+.72-.91*lift,y-.51+.25*lift,z+1.53-.42*lift,74-62*lift,6,0);
 }
 if(id==6){
  float hit=ease((t-2.67)*3),fall=ease((t-6.2)*1.8);
  at25(35,x+11-2*ease(t*.45),y,z-.11-.38*hit,179,0,-12*hit);
  glPushMatrix();glTranslatef(x,y,z+.23*fall);glRotatef(-88*fall,0,1,0);glRotatef(-14*sn(t*5)*fall*(1-fall),1,0,0);poseAsset23(18,0);glPopMatrix();
  at25(33,x+.3-.48*lift,y-.26,z+1.39-1.23*fall+.82*lift,17*fall,5*sn(t*3)*hit,81*fall*(1-lift));
  if(t>2.1&&t<2.69){float u=(t-2.1)/.59;glEnable(TEX);glBindTexture(TEX,5);glBegin(7);color(0xffd69a,255);quad(x+.6+u*7,y,1.42,.19,0,.2);glEnd();glDisable(TEX);}
  if(hit>0){glDepthMask(0);glEnable(TEX);smoke(s.yaw,x+8,y,1,t,1.7*hit);glDisable(TEX);glDepthMask(1);}
  if(t>3.1)for(int j=0;j<14;j++){
   float u=ease((t-3.1-j*.135)/3.3);
   float leave=ease((t-8.6)/1.9);float xx=x+((j%5)-2)*(2.1-1.42*u)+leave*(3+j%3)+.29*sn(3*j+t*4),yy=y+8-7.5*u+j/5+.34*sn(t*2+j)+leave*3;
   glPushMatrix();glTranslatef(xx,yy,altitude(xx,yy)+.69*sn(3.14159*cap((u-.68)*3.125,0,1))*(j%3==0));glRotatef(-90,0,0,1);
   glRotatef(31*u,0,1,0);tint20=0x399aff;poseAsset23(40,(int)(t*15+j*3)%24);tint20=0xffffff;if(j%4==0){glTranslatef(.07,0,1.61);asset18(45);}glPopMatrix();
  }
 }
}
static void film25(int w,int h){
 float x=s.x,y=s.y,z=s.z,yaw=s.yaw,pitch=s.pitch,clock=s.clock,aim=m.aim;
 Goal g=storyGoal25();int id=G25.cut;float t=G25.time,l=take25(),u=ease(t/1.3);
 float tx=g.x,ty=g.y,tz=.24+.57*l;
 s.x=g.x-1.65+.78*u;s.y=g.y-.54+.35*u;s.z=1.6-.61*u+.18*l;
 if(id==2){ty-=.15*l;s.y-=.53*(1-l);s.x-=.4*(1-l);tz+=.18;}
 if(id==3||id==5){s.x-=(id==5?2.45-2.12*l:.76-.49*l);s.z=1.53;tz=1.24-.21*l;if(id==5){s.y-=1.52-1.1*l;tx+=1.36*(1-l);tz+=.17*(1-l);}}
 if(id==2&&t<2.8){s.x=g.x+.38;s.y=g.y-1.6+.32*u;s.z=.57;tz=.18+.035*sn(t*6.68);}
 if(id==4&&t<1.52){s.x=g.x+.93;s.y=g.y-.82;s.z=.46+.22*u;tx+=.37;ty+=.27;}
 if(id==3&&t<1.6){s.x=g.x-4+u;s.y=g.y-2.36;s.z=1.88;ty+=1.2;}
 if(id==6){
  float pan=ease(t/2.5),shake=cap(1-ab(t-2.78)*3,0,1);
  s.x=g.x-2.5+pan*.9;s.y=g.y-3.1-.42*pan;s.z=1.7+.54*pan+.16*shake*sn(t*67);tx+=2+3*pan;tz=1.27;
  if(t>4.1){float follow=ease((t-4.1)/4.3);s.x=g.x-2.7+1.84*follow;s.y=g.y-4+.7*follow+2.53*ease((t-8.3)/2);s.z=1.9-.83*follow;tx=g.x;ty=g.y+1.95*(1-follow);tz=1.17-.97*follow+.7*l;}
 }
 ty+=.17*l;tz+=.17*l;s.clock=t;m.aim=0;s.yaw=angle(tx-s.x,ty-s.y);s.pitch=angle(range(tx,ty),tz+altitude(tx,ty)-s.z-altitude(s.x,s.y));
 world(w,h);s.x=x;s.y=y;s.z=z;s.yaw=yaw;s.pitch=pitch;s.clock=clock;m.aim=aim;
}
