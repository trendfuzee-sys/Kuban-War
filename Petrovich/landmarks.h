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
 block10(x-6,y-5,3,12,10,floors*3.1,0x897e70);
 for(int j=0;j<floors;j++){
  float z=3.4+j*3.1;
  block10(x-6.2,y-5.2,z,12.4,10.4,.22,0x574e48);
  for(int i=0;i<5;i++){
   U c=((int)x+(int)y+i*13+j*3)%7==0?0xffc073:0x273342;
   block10(x-5.4+2.35*i,y-5.09,z+.72,1.35,10.18,1.54,c);
   if(i<4)block10(x-6.06,y-4.37+i*2.35,z+.72,12.12,1.32,1.54,c);
  }
 }
 glEnd();
}
static void landmarks(){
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
