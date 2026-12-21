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
 if(s.chapter==10&&range(46,36)<72){
  for(int j=0;j<(opt[10]>=2?22:12);j++){
   float x=46+(j%2?1:-1)*(3.1+(j/2)*1.95),u=phase06(s.clock*.067+j*.384);
   glPushMatrix();glTranslatef(x,48-19.82*u,-1.79+1.79*ease(u*1.22));
   glRotatef(-90,0,0,1);tint20=0x399aff;if(opt[10]>=2&&range(x,48-19.82*u)<22)actorPose27(40,s.clock*12+j*7,0);else poseAsset23(40,((int)(s.clock*12)+j*7)%24);tint20=0xffffff;if(j%4==0){glTranslatef(.07,0,1.61);asset18(45);}glPopMatrix();
  }
 }
 int id=pickup25();float lift=id&&a->cut?take25():0;
 if(s.chapter==4){
  Lot l=lots[3];float x=l.x-.7*l.c+11.1*l.t,y=l.y-.7*l.t-11.1*l.c;
  if(range(x,y)<40){
   float z=altitude(x,y);at25(37,x,y,z-.065,0,0,0);
   if(id==1&&page==1)at25(29,x-.19*lift,y-.17*lift,z+.287+.71*lift,23+34*lift,-66*lift,12*(1-lift));
  }
 }
 if(s.chapter==10&&(a->mask&16)&&range(27,0)<68){
  at25(35,27,0,altitude(27,0)-.26,179,0,-7);
  if(!casting){
   glDepthMask(0);glEnable(TEX);smoke(s.yaw,26,0,1,s.clock,1.3);glDisable(TEX);glDepthMask(1);
  }
 }
 if(!id||page!=1)return;
 Goal g=storyGoal25();float x=g.x,y=g.y,z=altitude(x,y);
 if(id==2){
  float dig=ease((t-.8)/4),swing=sn((t-.85)*6.684),active=ease(t*2)*(1-ease((t-4.25)*2));
  at25(38,x+.54*dig,y+.31*dig,z-.035-.15*dig,16,0,0);
  at25(67,x,y,z-.23+.224*dig,94,0,0);
  if(t>1.1&&t<4.65){
   glDepthMask(0);glEnable(TEX);glBindTexture(TEX,5);glBegin(7);
   for(int j=0;j<21;j++){
    float q=t-1.1-.94*(int)((t-1.1)/.94)-.005*j;
    if(q<0||q>.57)continue;
    float r=.023+.009*(j%4),h=.04+q*(1.9+.19*(j%6))-5.1*q*q;
    if(h<0)continue;
    color(0x754421,227);quad(x-.15+q*(1.34+.42*sn(j*21)),y+q*.64*cs(j*9),h,r*sn(s.yaw),-r*cs(s.yaw),r);
   }
   glEnd();glDisable(TEX);glDepthMask(1);
  }
  if(active>0)at25(36,x-.29+.19*swing,y-.09,z+.53-.16*swing+.46*(1-active),19,-59-16*swing,28);
  if(dig>.75)at25(42,x-.32*lift,y-.12*lift,z+.22+.69*lift,70-35*lift,0,90*(1-lift));
  villager23(53,x+.97,y+.65,205,t);
 }
 if(id==3){
  float step=ease((t-.24)/1.44);
  villager23(26,x+.39+.46*(1-step),y+.09*(1-step),163+17*step-9*lift,1.3*cap(t,0,1.68)+.08*sn(t*3)*step);
  float hand=ease((t-3.18)/1.23)*.46+.54*lift;
  at25(66,x+.14-.63*hand+.46*(1-step),y-.04-.14*hand+.09*(1-step),z+1.123+.018*hand+.018*sn(t*4)+.097*sn(3.14159*hand),87-69*hand,4-13*hand,3*hand);
 }
 if(id==4){
  at25(41,x+.39,y+.4,z+.18,92,-90,0);
  at25(43,x-.25*lift,y-.19,z+.1+.82*lift,31,0,87*(1-lift));
 }
 if(id==5){
  float loose=ease((t-4.29)*2.65);
  at25(32,112.12-1.55*lift,axis22(115)+1.62-2.7*lift,floor22(115)+2.02+.12*loose+.36*lift,88-76*lift,4-12*sn(lift*3.14159),8*loose*(1-lift));
 }
 if(id==6){
  float hit=ease((t-2.67)*3),fall=ease((t-6.2)*1.8);
  float tx=x+11-2*ease(t*.45);
  at25(35,tx,y,altitude(tx,y)-.12-.14*hit,179,0,-7*hit);
  glPushMatrix();glTranslatef(x,y,z+.23*fall);glRotatef(-88*fall,0,1,0);glRotatef(-14*sn(t*5)*fall*(1-fall),1,0,0);glRotatef(-6*ease(t/1.26)+8*hit,0,1,0);actorPose27(18,cap(t*7,0,9),.16*hit*(1-fall));glPopMatrix();
  float raise=ease(t/1.26),kick=ease((t-2.1)*12)*(1-ease((t-2.2)*3));
  float drop=cap((t-6.28)/.51,0,1),rebound=cap((t-6.79)/.32,0,1);
  at25(33,x+.21-.48*lift-.13*kick-.57*drop,y-.136-.62*drop+.24*lift,z+(1-drop*drop)*(1.02+.34*raise)+.09*drop+.82*lift+.37*rebound*(1-rebound),17*drop,24*(1-raise)-9*kick+18*sn(drop*3.14159),81*drop*(1-lift));
  if(t>2.1&&t<2.69){float u=(t-2.1)/.59;glEnable(TEX);glBindTexture(TEX,5);glBegin(7);color(0xffd69a,255);quad(x+.6+u*7,y,1.42+.17*sn(3.14159*u),.19*sn(s.yaw),-.19*cs(s.yaw),.2);glEnd();glDisable(TEX);}
  if(hit>0){
   float b=t-2.67;
   glDepthMask(0);glEnable(TEX);glBindTexture(TEX,5);glBlendFunc(770,1);glBegin(7);
   for(int j=0;j<55;j++){
    float q=cap(b-.008*(j%9),0,1.42),v=2.7+(j%8)*.85,r=(j%6?.18:1.55)*cap(1.34-q,0,1);
    color(j%3?0xff8627:0xffe6a8,245*cap(1.4-q,0,1));
    quad(x+8+q*v*cs(j*9),y+q*v*sn(j*9),1.2+q*(5+j%6)-6*q*q,r*sn(s.yaw),-r*cs(s.yaw),r);
   }
   glEnd();glBlendFunc(770,771);glDisable(TEX);glDepthMask(1);
   glDepthMask(0);glEnable(TEX);smoke(s.yaw,x+8,y,1,t,1.7*hit);glDisable(TEX);glDepthMask(1);}
  if(t>3.1)for(int j=0;j<14;j++){
   float u=ease((t-3.1-j*.135)/3.3);
   float leave=ease((t-8.6)/1.9);float xx=x+((j%5)-2)*(2.1-1.42*u)+leave*(3+j%3)+.29*sn(3*j+t*4),yy=y+8-7.5*u+j/5+.34*sn(t*2+j)+leave*3;
   glPushMatrix();glTranslatef(xx,yy,altitude(xx,yy)+.69*sn(3.14159*cap((u-.68)*3.125,0,1))*(j%3==0));glRotatef(-90,0,0,1);
   glRotatef(31*u,0,1,0);tint20=0x399aff;actorPose27(40,t*15+j*3,0);tint20=0xffffff;if(j%4==0){glTranslatef(.07,0,1.61);asset18(45);}glPopMatrix();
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
 if(id==5){
  s.x=108.8+.79*u;s.y=axis22(115)-1.44;s.z=1.69;tx=112.48-l*1.3;ty=axis22(115)+1.58-2.5*l;
  tz=floor22(115)+2.1+.44*l-altitude(tx,ty);
 }
 if(id==2&&t<2.8){s.x=g.x+.38;s.y=g.y-1.6+.32*u;s.z=.57;tz=.18+.035*sn(t*6.68);}
 if(id==4&&t<1.52){s.x=g.x+.93;s.y=g.y-.82;s.z=.46+.22*u;tx+=.37;ty+=.27;}
 if(id==3&&t<1.6){s.x=g.x-4+u;s.y=g.y-2.36;s.z=1.88;ty+=1.2;}
 if(id==6){
  float pan=ease(t/2.5),shake=cap(1-ab(t-2.78)*3,0,1);
  s.x=g.x-2.5+pan*.9;s.y=g.y-3.1-.42*pan;s.z=1.7+.54*pan+.16*shake*sn(t*67);tx+=2+3*pan;tz=1.27;
  if(t>2.66&&t<4.1){s.y+=.21*sn(t*72)*shake;s.x+=.12*cs(t*64)*shake;tz+=.33*shake;}
  if(t>4.1){float follow=ease((t-4.1)/4.3);s.x=g.x-2.7+1.84*follow;s.y=g.y-4+.7*follow+2.53*ease((t-8.3)/2);s.z=1.9-.83*follow;tx=g.x;ty=g.y+1.95*(1-follow);tz=1.17-.97*follow+.7*l;}
 }
 if(id==6&&t>3.64&&t<5.64){
  s.x=34+.7*t;s.y=27;s.z=1.38;tx=44;ty=35;tz=.41;
 }
 if(id==2){float pull=sn(t*6.684)*ease(t-.7)*(1-ease(t-4));s.z+=.042*pull;tx+=.044*pull;}
 if(id==3){
  if(t>=1.6&&t<3.24){float p=ease((t-1.6)/1.64);s.x=g.x-.73;s.y=g.y-.53+.21*p;s.z=1.61;tx=g.x+.38;tz=1.58-.32*p;}
  if(t>=3.24){float p=ease((t-3.24)/2.6);s.x=g.x-.63-.44*p;s.y=g.y-.99+.8*p;s.z=1.23+.25*p;tx=g.x+.13-.52*p;tz=1.15;}
 }
 if(id==4&&t>=1.52&&t<3.63){
  float p=ease((t-1.52)/2.11);s.x=g.x-.41;s.y=g.y+.97-.55*p;s.z=.72+.12*p;
  tx=g.x+.44*(1-p);ty=g.y+.43-.61*p;tz=.18;
 }
 if(id==5&&t>2.16&&t<4.68){
  float p=ease((t-2.16)/2.52);s.x=111.18+.34*p;s.y=axis22(115)+.39;
  s.z=floor22(115)+2.32-altitude(s.x,s.y);tx=112.12;ty=axis22(115)+1.62;tz=floor22(115)+2.04-altitude(tx,ty);
 }
 if(id==6&&t>8.6){float close=ease((t-8.6)/1.71);tx-=.36*close;ty-=.75*close;tz-=.11*close;}
 s.z+=.009*sn(3.9*t);ty+=.17*l;tz+=.17*l;s.clock=t;m.aim=0;s.yaw=angle(tx-s.x,ty-s.y);s.pitch=angle(range(tx,ty),tz+altitude(tx,ty)-s.z-altitude(s.x,s.y));
 world(w,h);s.x=x;s.y=y;s.z=z;s.yaw=yaw;s.pitch=pitch;s.clock=clock;m.aim=aim;
}
