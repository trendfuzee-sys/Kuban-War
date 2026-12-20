static void roadVertex(int v,float t,float k,float off,float z,float uv,float s0){
 glTexCoord2f(uv,s0);glVertex3f(v?k+off:t,v?t:k+off,z);
}
static void ribbon(int v,int n,float t,float a,float b,float z){
 float d=v?sideStreet(n,t):avenue(n,t),e=v?sideStreet(n,t+3):avenue(n,t+3);
 int count=1+(int)(ab(b-a)/1.85);
 for(int j=0;j<count;j++){
  float s0=(float)j/count,s1=(float)(j+1)/count,p=a+(b-a)*s0,q=a+(b-a)*s1;
  roadVertex(v,t,d,p,z,t/8,s0);roadVertex(v,t+3,e,p,z,(t+3)/8,s0);
  roadVertex(v,t+3,e,q,z,(t+3)/8,s1);roadVertex(v,t,d,q,z,t/8,s1);
 }
}
static void boulevard(){
 int night=s.chapter==5||s.chapter==9;
 glEnable(TEX);glBindTexture(TEX,150);if(sunPanel){bind18(2,151);bind18(4,152);bind18(5,153);}surface(1);glBegin(7);
 for(int v=0;v<=1;v++)for(int n=v?-4:-2;n<=(v?6:2);n++){
  if(v&&!lane(n))continue;
  float r=v?3.41:laneWidth(n);
  for(int t=-216;t<(v?216:306);t+=3){
   if(!link13(v,n,t+1))continue;
   float d=v?sideStreet(n,t):avenue(n,t);
   if(range(v?d:t,v?t:d)>176)continue;
   color(night?0x49505d:s.chapter==8?0x98805f:URBAN?0x88847e:0x968b79,255);
   ribbon(v,n,t,-r,r,v?-.024:0);
   int cross=0;
   if(v)for(int j=-2;j<=2;j++)if(ab(t+1.5-avenue(j,d))<7)cross=1;
   for(int k=-1;k<=1;k+=2){
    if(cross||(!v&&!roadside(n,t+1.5)))continue;
    color(night?0x363438:0x685342,255);ribbon(v,n,t,k*r,k*(r+1.48),v?-.053:-.039);
    if(!v&&roadside(n,t+1.5)){
     color(night?0x586073:0xbdb7a4,255);ribbon(v,n,t,k*r,k*(r+.24),.108);
     color(0x58493c,255);
     float p=t+3,e=avenue(n,p);
     roadVertex(0,t,d,k*r,0,t,0);roadVertex(0,p,e,k*r,0,p,0);roadVertex(0,p,e,k*r,.11,p,1);roadVertex(0,t,d,k*r,.11,t,1);
     if(URBAN){color(0x908679,255);ribbon(0,n,t,k*(r+.24),k*(r+2.42),.038);}
    }
   }

  }
 }
 glEnd();surface(-1);glDisable(TEX);
 // Draw paint on the exact asphalt tessellation with a constant depth bias.
 if(s.chapter!=8){
  glEnable(32823);glPolygonOffset(-1,-2);glDepthMask(0);glBegin(7);
  for(int n=-2;n<=2;n++)for(int t=-216;t<306;t+=6){
   float d=range(t,avenue(n,t));
   if(d>85||!roadside(n,t)||!link13(0,n,t+1))continue;
   color(0xdac796,145*cap((85-d)/35,0,1));ribbon(0,n,t,-.053,.053,.004);
  }
  glEnd();glDisable(32823);glDepthMask(1);
 }
 // Broken shoulders, ochre leaf litter, loose gravel, oil and tyre tracks.
 glEnable(32823);glPolygonOffset(-1,-1);glDepthMask(0);glEnable(TEX);glBindTexture(TEX,8);glBegin(7);
 for(int j=-2;j<=2;j++)for(int x=-192;x<289;x+=4){
  float y=avenue(j,x);if(!link13(0,j,x)||range(x,y)>68)continue;
  U h=mixBits((x+467)*(j+5)*s.chapter);
  color(0x211c18,117);tile(x,y+(int)(h%7)-3,.015,.25+(h%22)*.064,.16+(h%19)*.04);
  for(int k=-1;k<=1;k+=2){color(0x29211b,175);tile(x,y+k*(laneWidth(j)+.8),.042,2.85,1.04);}
 }
 glEnd();glDisable(TEX);glDepthMask(1);glDisable(32823);
 glBegin(4);
 for(int j=-2;j<=2;j++)for(int x=-192;x<=288;x+=3){
  float y=avenue(j,x);if(!link13(0,j,x)||range(x,y)>54)continue;
  U h=mixBits((x+467)*(j+5)*s.chapter);
  for(int k=0;k<22*(1+opt[10]);k++){
   h=h*1664525u+1013904223u;
   float a=x+.003*(h%1000),b=y+((h&1024)?1:-1)*(laneWidth(j)-((h&8192)?(h%230)*.011:-(h%301)*.01)),r=.026+(h%11)*.008;
   color(h%4==0?0x9b622c:h%4==1?0x553f2b:h%4==2?0xa88d54:0x362b24,225*cap((54-range(x,y))/20,0,1));
   glVertex3f(a,b,.052);glVertex3f(a+r,b-r*.3,.058);glVertex3f(a+r*.34,b+.73*r,.058+(h%6)*.008);
  }
 }
 glEnd();
 for(int j=-2;j<=2;j++)for(int x=-190;x<=286;x+=5){
  if(!link13(0,j,x)||!roadside(j,x))continue;
  float y=avenue(j,x);
  if(range(x,y)>24+opt[10]*9)continue;
  for(int k=-1;k<=1;k+=2)model(65,x,y+k*(laneWidth(j)+.93),.04,21*cs(x));
 }
}
static void skyline(){
 if(!URBAN){
  for(int j=0;j<20;j++){
   float x=17+j*4+sn(j)*1.6,y=avenue(0,x)-(j%3==0?9:28+sn(j*1.28)*5);
   if(range(x,y)<86&&roadside(0,x)&&ab(y-channelY())>6)model(j%4?67:59,x,y,0,j*64);
  }
 }
 if(s.chapter==4){model(66,77,39,0,0);model(60,126,4,0,40);}
 if(s.chapter==5)model(60,67,-27,0,0);
 if(URBAN){model(60,s.chapter==6?98:62,3,0,60);}
 if(s.chapter==7){model(61,74,-32,0,0);model(61,89,-32,0,0);}
 if(s.chapter==8)model(66,78,38,0,0);
 if(s.chapter==10){model(60,146,31,0,0);model(31,83,39,.2,0);}
 if(s.chapter==11){model(60,121,11,0,0);model(66,-45,27,0,0);}
 for(int i=0;i<48;i++){
  float t=i*.1309,x=48+318*cs(t),y=254*sn(t);
  if(URBAN&&i%3==0)tower10(x,y,12+i%7);
  else if(i%2==0)model(67,x,y,0,i*41);
 }
}
