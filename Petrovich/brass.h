// Worn enamel, brass edges and woven cloth. The pattern is generated once.
static void fabric13(float x,float y,float w,float h,float radius,U tint,int a,int weave){
 static int ready;
 if(!ready){
  static B cloth[512*512],metal[512*512];
  for(int j=0;j<512;j++)for(int i=0;i<512;i++){
   int u=j*512+i;U n=mixBits(u);int grain=(int)(n%47)-21;
   cloth[u]=tintByte(172+grain+((i+j)%4==0?23:-12)+(i%3?0:15)+(j%4?0:-17)+((n&511)==1?70:0));
   int stain=(int)(mixBits((i/12)+(j/10)*512)%12);
   metal[u]=tintByte(186+grain+stain+mixBits(j)%27-((j*5+i)%217<1?48:0));
  }
  texture(94,512,512,6409,cloth,0);texture(95,512,512,6409,metal,0);ready=1;
 }
 glEnable(TEX);glBindTexture(TEX,weave?94:95);
 float vx[]={radius,w-radius,w,w,w-radius,radius,0,0},vy[]={0,0,radius,h-radius,h,h,h-radius,radius};
 glBegin(6);color(tint,a);
 for(int j=0;j<8;j++){
  float u=x+vx[j],v=y+vy[j];glTexCoord2f(u/512,v/512);glVertex3f(u,v,0);
 }glEnd();glDisable(TEX);
}
static void plate(float x,float y,float w,float h,U paint,int a){
 float r=h<65?6:11;
 fabric13(x+2,y+5,w,h,r,0x030605,a*.67,0);
 fabric13(x,y,w,h,r,0x987653,a*.92,0);
 fabric13(x+1,y+1,w-2,h-2,r,0x141819,a,0);
 fabric13(x+3,y+3,w-6,h-6,r-1,paint,a,1);
 grad(x+r,y+3,w-r*2,h*.46,0xffe6c1,a*.09,0,1);
 grad(x+r,y+h*.54,w-r*2,h*.46-3,0x030506,0,a*.33,1);
 rect(x+r,y,w-2*r,1,0xffdfaa,a*.74);rect(x+r,y+h-2,w-2*r,1,0x090d10,a);
}
static void brassDial(float x,float y,float r){
 glBegin(8);
 for(int i=0;i<=96;i++){
  float t=i*.06544985,d=cs(t-.42),k=.51+.26*d+.22*cs(3*t-.58);
  U c=((int)(129+118*k)<<16)|((int)(86+123*k)<<8)|(int)(46+104*k);
  color(c,246);glVertex3f(x+sn(t)*r,y-cs(t)*r,0);
  color(0x513922,255);glVertex3f(x+sn(t)*(r-4),y-cs(t)*(r-4),0);
 }glEnd();
}
static void flower(float x,float y,float r){
 glBegin(4);
 for(int j=0;j<18;j++){
  float t=j*.34906585,u=sn(t),v=-cs(t);
  for(int k=-1;k<=1;k+=2){
   color(k<0?0xffdd85:0xc98638,248);
   glVertex3f(x+u*r*.36,y+v*r*.36,0);
   glVertex3f(x+r*(u*.64+k*v*.113),y+r*(v*.64-k*u*.113),0);
   glVertex3f(x+r*u,y+r*v,0);
  }
 }glEnd();
 for(int i=0;i<46;i++){
  float q=r*.055*dist(i%7,i/7);
  rect(x+q*sn(i*2.4)-.7,y+q*cs(i*2.4)-.7,1.4,1.4,AMBER,209);
 }
}
static void embroidery(float x,float y,float h){
 fabric13(x,y,27,h,0,0x7d2827,220,1);
 for(int i=0;i<2;i++)rect(x+2+22*i,y,1,h,0xe4b980,175);
 for(int j=0;j+24<h;j+=24)for(int k=-4;k<=4;k++){
  int v=4-(k<0?-k:k);
  for(int side=-1;side<=1;side+=2)rect(x+12+side*v*2.35,y+11+k*2.35+j,2.4,2.4,0xffd69a,213);
  if(k%2==0)rect(x+12,y+11+k*2.35+j,2,2,AMBER,188);
 }
}
static void chapterBadge(float x,float y){
 brassDial(x,y,19);flower(x,y,13);
}
