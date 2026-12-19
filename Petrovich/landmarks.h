// Distant residential blocks, industrial tanks and coastal signals.
static void block10(float x,float y,float z,float a,float b,float h,U shade){
 color(shade,255);float X=x+a,Y=y+b,Z=z+h;
 glVertex3f(x,y,z);glVertex3f(X,y,z);glVertex3f(X,y,Z);glVertex3f(x,y,Z);
 glVertex3f(x,Y,z);glVertex3f(X,Y,z);glVertex3f(X,Y,Z);glVertex3f(x,Y,Z);
 color((shade>>1)&0x7f7f7f,255);
 glVertex3f(x,y,z);glVertex3f(x,Y,z);glVertex3f(x,Y,Z);glVertex3f(x,y,Z);
 glVertex3f(X,y,z);glVertex3f(X,Y,z);glVertex3f(X,Y,Z);glVertex3f(X,y,Z);
 color(shade,255);tile(x+a/2,y+b/2,Z,a/2,b/2);
}
static void tower10(float x,float y,int floors){
 glBegin(7);
 U clay=(int)ab(x)%3==0?0xaf8a72:(int)ab(y)%2?0xa9a496:0x807d72;
 block10(x-6,y-5,3.83,12,10,floors*3.1,clay);
 block10(x-6.18,y-5.18,3.83+floors*3.1,12.36,10.36,.21,0x504b43);
 for(int j=0;j<floors;j++){
  float z=3.85+j*3.1;
  block10(x-6.2,y-5.2,z,12.4,10.4,.22,0x574e48);
  for(int i=0;i<5;i++){
   U c=((int)x+(int)y+i*13+j*3)%7==0?0xffc073:0x273342;
   block10(x-5.4+2.35*i,y-5.09,z+.72,1.35,10.18,1.54,c);
   if(range(x,y)<72)for(int side=-1;side<=1;side+=2){
    float a=x-5.4+2.35*i,b=y+5.14*side;
    block10(a+.65,b,z+.71,.055,.06,1.56,0xcac8b5);
    block10(a-.05,b,z+.64,1.46,.11,.08,0xede0c3);
    if(i==1||i==3){
     float t=side==1?b:b-.79;
     block10(a-.27,t,z+.29,1.89,.83,.15,0x584d44);
     block10(a-.27,b+side*.74,z+.43,1.89,.065,.75,side>0?0x54625e:0x7f6050);
    }
   }
   if(i<4)block10(x-6.06,y-4.37+i*2.35,z+.72,12.12,1.32,1.54,c);
  }
 }
 glEnd();
}
static void landmarks(){
 if(s.chapter==4){
  glBegin(7);
  for(int x=-222;x<321;x+=2){
   float a=ponura(x),b=ponura(x+2),w=bank(x),r=bank(x+2);
   for(int k=-1;k<=1;k+=2){
    color(0x52736e,255);glVertex3f(x,a+k*w,.03);glVertex3f(x+2,b+k*r,.03);
    color(0x214855,255);glVertex3f(x+2,b,.03);glVertex3f(x,a,.03);
    color(0x887552,255);glVertex3f(x,a+k*w,.03);glVertex3f(x+2,b+k*r,.03);
    glVertex3f(x+2,b+k*(r+1),-.12);glVertex3f(x,a+k*(w+1),-.12);
   }
   float offset=.44*sn(x*.9+s.clock*1.6);
   color(0xffcc89,105);tile(x,a+offset*w,.044,.85,.047);
  }
  for(int j=-2;j<=4;j+=3){
   float x=48*j,y=ponura(x),w=bank(x)+2;
   block10(x-3.52,y-w,.018,7.04,2*w,.102,0x372d25);
   if(range(x,y)<85){
    int n=(int)(w*8);
    for(int q=0;q<n;q++){
     float b=y-w+(2*q+1)*w/n;
     color(0x756453+0x030303*((q*17+q*q*3)%11),255);tile(x,b,.127,3.51,w/n-.006);
     for(int a=-1;a<=1;a+=2){
      color(0x443825,47);tile(x+a*.87,b,.132,.21,w/n-.005);
      color(0x302a20,231);tile(x+a*2.8,b,.134,.025,.025);
      for(int m=0;m<5;m++){
       color(0x372616,54);tile(x+a*(1.71+1.23*sn(q*13+m*27)),b+.036*(m-2),.136,.12+.32*ab(sn(q*5+m)),.005);
      }
     }
    }
   }
   for(int k=-1;k<=1;k+=2){
    block10(x+k*3.32-.09,y-w,.12,.18,2*w,.15,0x574431);
    block10(x+k*3.48,y-w,.88,.084,2*w,.085,0x644d38);
    for(int q=0;q<12;q++)block10(x+3.46*k,y-w+2*w*q/11,.1,.11,.11,.86,0x857663);
   }
  }glEnd();
  glBegin(4);
  for(int i=0;i<3200;i++){
   float x=-192+i*.15,y=ponura(x)+(i%2?1:-1)*(bank(x)+.67*sn(i*13.4));
   if(range(x,y)>62||ab(x+96)<4||ab(x-48)<4||ab(x-192)<4)continue;
   color(0x38412a,255);glVertex3f(x-.09,y,-.15);glVertex3f(x+.08,y,-.15);
   color(0xbaa054,254);glVertex3f(x+.18*sn(i+.9*s.clock),y+.21,.76+.38*cs(i*2.7));
  }glEnd();
 }
 if(channelY()<300){
  float y=channelY();
  glBegin(7);color(s.chapter==7?0x34565a:0x15344a,255);tile(48,y,.04,240,5.6);
  for(int i=0;i<450;i++){
   float x=-192+480*phase06(i*.4351),v=y+5.33*sn(i*13.9+s.clock*.18);
   color(0x9fdae1,80+53*sn(i+s.clock));tile(x,v,.055,.56,.035);
  }
  for(int j=-4;j<=6;j++)if(lane(j)){
   float x=j*48;
   for(int a=-1;a<=1;a+=2)block10(x+3.49*a,y-5.52,.07,.07,11,.62,0x574937);
   for(int i=-10;i<=10;i++)block10(x-3.49,y+i*.55-.27,0,6.98,.535,.11,i%2?0x77583e:0x967451);
  }glEnd();
 }
 if(s.chapter==10||s.chapter==7){
  float x=s.chapter==10?46:144,y=s.chapter==10?9:-71;
  glBegin(7);
  for(int j=0;j<7;j++)block10(x-1,y-1,j*2.2,2,2,2.2,j%2?0xb14530:0xd9cbb0);
  block10(x-1.6,y-1.6,15.4,3.2,3.2,.46,0x172b32);
  block10(x-.72,y-.72,15.86,1.44,1.44,1.53,s.stage||s.chapter==7?0xffdb70:0x3c5961);
  glEnd();
  if(s.chapter==10&&s.stage){
   glDepthMask(0);glBegin(4);color(0xffda73,118);glVertex3f(x,y,16.3);
   color(0xffecad,0);for(int j=-1;j<2;j+=2)glVertex3f(x+72*cs(s.clock+j*.19),y+72*sn(s.clock+j*.19),1);
   glEnd();glDepthMask(1);
  }
 }
 if(s.chapter==5||s.chapter==8||s.chapter==11){
  float x=s.chapter==8?0:s.chapter==11?96:0,y=s.chapter==8?80:s.chapter==11?-80:-40;
  glBegin(7);for(int a=-1;a<=1;a+=2){
   block10(x+a*4,y-.3,0,.4,.6,4.7,0x613b28);
   for(int i=0;i<5;i++)block10(x+(a<0?-14:5),y-.82,i*.41,9,1.64,.38,0x776044);
  }
  block10(x-4,y-.32,4.4,8.4,.64,.6,0xa4462b);
  if(s.stage<2&&s.chapter!=8)block10(x-3.8,y+.5,1.1,7.6,.24,.16,0xef722d);
  glEnd();
 }
}
