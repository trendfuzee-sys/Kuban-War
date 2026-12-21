static void ridges22(int night,int mist){
 glDisable(DEP);glDisable(FOG);glDisable(TEX);glDepthMask(0);
 for(int j=0;j<3;j++){
  glBegin(8);
  for(int i=0;i<=512;i++){
   float t=i*.0122718463f,x=cs(t),y=sn(t);
   float h=33-j*10+10*sn(7*t+j*4)+6*sn(13*t+j)+3*sn(37*t)+1.4*sn(87*t+j)+.78*sn(187*t);
   if(s.chapter==4||s.chapter==5)h*=.61;
   if(s.chapter==10)h*=cap((.94-y)*2,0,1);
   U fog=night?0x28354a:mist?0x698c9f:s.chapter==7?0xcbd6de:0xd9c8b3;
   float crest=cap(.38+.26*sn(t*32+j)+.21*sn(t*67)+.16*cs(t*103),0,1);
   skyColor(fog,night?0x0b121e:mist?0x264452:0x39495a,.18+j*.195+.082*crest,s.chapter==7?.28*crest:0,0xc3d3de);
   glVertex3f(300*x,300*y,h);
   color(fog,255);glVertex3f(300*x,300*y,-8);
  }
  glEnd();
 }
 glDepthMask(1);
}
static void vault22(){
 for(int i=0;i<24;i++){
  float x=80+8*i,y=joint22(i),v=joint22(i+1),z=floor22(x),w=floor22(x+8);
  if(ab(s.x-x-4)>64)continue;
  float matrix[]={1,(v-y)/8,(w-z)/8,0,0,1,0,0,0,0,1,0,x+4,(y+v)*.5,(z+w)*.5,1};
  glPushMatrix();glMultMatrixf(matrix);
  if(opt[10]&&ab(s.x-x-4)<33&&i%3==2){
   place30(M_BAGS,-1.04,-3.06,0,0);
   place30(M_TOOLS,.39,-3.13,.01,26);
   if(i%2)place30(M_PACK,1.28,-3.11,.02,34);
  }
  if(i%3==1)place30(M_PIPE,0,3.38,1.61,90);
  if(i%5==1)place30(M_FAN,1,-3.41,1.28,0);
  if(i%4==2)place30(M_DRUM,-2,3.03,.02,15);
  if(i%5==0)place30(M_ROCK,.5,-3.12,-.31,38);
  tint20=i%3==0?0xffc48b:0x9abcca;asset18(22);tint20=WHITE;
  surface(0);glEnable(TEX);glBindTexture(TEX,154);
  color(i%3==0?0xe9a873:0x849ca8,255);
  terrainView=0;glBegin(7);
  for(int j=-2;j<2;j++)fieldMesh(-4,j*4,8,4,0,1,1);
  glEnd();terrainView=1;surface(-1);glDisable(TEX);
  glPopMatrix();
 }
 // End walls share the tunnel floor and slope coordinates.
 surface(0);glEnable(TEX);glBindTexture(TEX,150);color(0x758594,255);glBegin(7);
 for(int j=0;j<=1;j++){
  float x=j?265.5:88.5;
  for(int i=-2;i<2;i++){
   glTexCoord2f(0,0);glVertex3f(x,4*i,-.2);glTexCoord2f(1,0);glVertex3f(x,4*i+4,-.2);
   glTexCoord2f(1,1);glVertex3f(x,4*i+4,6);glTexCoord2f(0,1);glVertex3f(x,4*i,6);
  }
 }
 glEnd();glDisable(TEX);surface(-1);
 tint20=0xffffff;
 for(int i=0;i<6;i++){
  float u=116+i*24;if(ab(u-188)<10||ab(s.x-u)>45)continue;
  float v=axis22(u)+(i%2?3:-3);
  prop18(i%2?5:4,u,v,13*i);
 }
 // The blocked ramp and the lower rescue shaft persist after looting.
 if(ab(s.x-115)<52){
  float y=axis22(115)+1.78;
  glPushMatrix();glTranslatef(115,y,floor22(115)-.08);glRotatef(14,0,1,0);asset18(34);glPopMatrix();
 }
 for(int j=0;j<20;j++){
  float x=j<6?100+j*3:j<14?141+(j-6)*9:222+(j-14)*7;
  if(ab(s.x-x)>46)continue;
  float y=axis22(x)+(j%2?1:-1)*(j<6?3.86:4.43);
  glPushMatrix();glTranslatef(x,y,floor22(x)-.28);glRotatef(j*71,0,0,1);asset18(j%3==0?62:61);glPopMatrix();
 }
 if(s.x>211){
  for(int j=0;j<5;j++){glPushMatrix();glTranslatef(264,2*j-4,floor22(264)+.38*(j%3));glRotatef(j*53,0,0,1);asset18(62);glPopMatrix();}
  prop18(16,246,axis22(246)+2,50);
 }
 scenery18();
 glEnable(TEX);glBindTexture(TEX,5);glDepthMask(0);glBlendFunc(770,1);glBegin(7);
 for(int i=0;i<8;i++){
  float x=84+24*i;
  color(i%2?0x50aac7:0xff883a,96+11*sn(s.clock*6+i));tile(x,axis22(x),.019,5,4);
 }
 glEnd();glBlendFunc(770,771);glDepthMask(1);glDisable(TEX);
}
static void port22(){
 glPushMatrix();glTranslatef(46,40.5,.04);asset18(20);glPopMatrix();
 float t=s.clock*1.35;
 if(!casting){
  for(int i=0;i<9;i++)place30(M_BUOY,11+i*9,55+2*sn(i)+.33*cs(t+i),-.72+.08*sn(t*1.6+i),i*38);
  place30(M_DINGHY,39+.14*cs(t),44+.23*sn(t),-.85+.085*sn(t),73+3*sn(t));
 }
 glPushMatrix();glTranslatef(51.95+.13*sn(t),44+.23*cs(t),-.65+.065*sn(t*1.6));
 glRotatef(3*sn(t*.6),0,0,1);glRotatef(3.1*cs(t),0,1,0);glRotatef(1.6*sn(t),1,0,0);asset18(21);glPopMatrix();
}
static void sea22(){
 terrainView=0;
 glEnable(TEX);glBindTexture(TEX,155);surface(6);
 int n=opt[10]?72:48;
 for(int j=0;j<n;j++){
  glBegin(8);
  for(int i=-n;i<=n;i++)for(int k=0;k<2;k++){
   float a=(j+k)/(float)n,b=i/(float)n;
   float x=46+60*b+435*b*b*b,y=31+36*a+395*a*a*a;
   float q=sn(y*1.9+x*.24+s.clock*1.9)+.55*sn(x*.9-y*3+s.clock*1.3)+.32*cs(x*2.7+y*5-s.clock*3);
   skyColor(0x0d3345,0x598196,.45+.25*q,cap((q-1.22)*1.3,0,.68),0xc7ebf1);
   glVertex3f(x,y,-.66+.071*q+.061*sn(.42*y+.147*x+s.clock*.83));
  }glEnd();
 }
 surface(-1);glDisable(TEX);
 glBegin(7);color(0x293f40,255);
 glVertex3f(-480,31,-.18);glVertex3f(530,31,-.18);glVertex3f(530,32,-.87);glVertex3f(-480,32,-.87);glEnd();
 terrainView=1;port22();
}
