static void traffic26();
static void shadowPass(int width,int height){
 shadowReady=0;
 if(!opt[10]||!sunPanel||!page||!PET||below22()||s.run.drive)return;
 int n=opt[10]==1?512:opt[10]==2?1024:2048;
 // Cache in light space. Turning the camera only needs new eye-to-shadow rows.
 static float stamp,px,py;static int chapter,stage,mode;
 int dynamic=0;
 for(int i=0;i<16;i++)if(UTS[i].hp>0){dynamic=1;break;}
 if(resolution16==n&&chapter==s.chapter&&stage==s.stage&&mode==page&&
    gameTime-stamp<(dynamic?.041f:.113f)&&ab(px-s.x)+ab(py-s.y)<.8){
  activeTex(33985);glBindTexture(TEX,123);activeTex(33984);
  lightRows();shadowReady=1;return;
 }
 stamp=gameTime;px=s.x;py=s.y;chapter=s.chapter;stage=s.stage;mode=page;
 bindPanel(36160,sunPanel);
 if(resolution16!=n){
  for(int j=0;j<2;j++){
   glBindTexture(TEX,122+j);
   glTexParameteri(TEX,10241,9728);glTexParameteri(TEX,10240,9728);
   glTexParameteri(TEX,10242,33071);glTexParameteri(TEX,10243,33071);
   glTexImage2D(TEX,0,j?33190:6408,n,n,0,j?6402:6408,j?5125:5121,0);
   attachPanel(36160,j?36096:36064,TEX,122+j,0);
  }
  if(checkPanel(36160)!=36053){bindPanel(36160,0);sunPanel=0;return;}
  resolution16=n;
 }
 span16=opt[10]==1?46:opt[10]==2?66:92;
 float az=.24+(s.chapter-4)*.076,e=elevation16(),k=cs(e)/sn(e);
 sunX=cs(az)*k;sunY=sn(az)*k;
 float h=altitude(s.x,s.y),step=span16/n;
 centerX=(int)((s.x-h*sunX)/step)*step;
 centerY=(int)((s.y-h*sunY)/step)*step;
 float shear[]={1,0,0,0,0,1,0,0,-sunX,-sunY,1,0,-centerX,-centerY,0,1};
 glViewport(0,0,n,n);glClear(256);glEnable(DEP);glDisable(TEX);glDisable(3042);
 glMatrixMode(5889);glPushMatrix();glLoadIdentity();glOrtho(-span16/2,span16/2,-span16/2,span16/2,-80,80);
 glMatrixMode(5888);glPushMatrix();glLoadIdentity();glMultMatrixf(shear);
 casting=1;
 for(int i=0;i<100;i++){
  Lot l=lots[i];float x=l.x,y=l.y,f=l.f,d=range(x,y);
  if(d>span16*.78+22)continue;
  wingMesh26(i,l);
  if(opt[10]>=2&&d<(opt[10]==3?37:25)){
   glPushMatrix();glTranslatef(x,y,0);glRotatef(l.deg,0,0,1);glTranslatef(-x,-y,0);
   garden30(i,l,d);glPopMatrix();
  }
  if(fence26(i)&&d<64){glPushMatrix();glTranslatef(x,y,altitude(x,y));glRotatef(l.deg,0,0,1);glTranslatef(8.55,0,0);asset18(47);glPopMatrix();}
  int style=mixBits(i*1543+s.chapter)%5;
  model((style?75+4*(style-1):43)+kind(i),x,y,0,l.deg+(f>0?0:180));
  int floors=floors16(l,i);
  if(floors){
   glPushMatrix();glTranslatef(x,y,0);glRotatef(l.deg,0,0,1);glTranslatef(-x,-y,0);
   glBegin(7);block10(x-6,y-5,3.83,12,10,3.1*floors+.21,WHITE);glEnd();glPopMatrix();
  }
  if(d>span16*.78+10)continue;
  model(d<62?(i%3?59:67):47,x-9*f,y-3*f,0,i*71);
  model(d<65?67:48,x+3,y+9,0,i*37);
  if(amenity(i)==2)model(42,yardX(i),yardY(i),0,f>0?0:180);
  model(52,x-6*f,avenue(l.row,x-6*f)+6*f,0,-90*f);
 }
 if(opt[10]>=2){
  activeTex(33985);glBindTexture(TEX,0);activeTex(33984);
  districtBackdrop30();if(opt[10]==3)verge18();
 }
 skyline();if(s.run.drive)traffic26();else road();if(s.chapter==10)port22();scenery18();
 for(int i=0;i<16;i++){
  Unit f=UTS[i];if(f.hp<=0||range(f.x,f.y)>span16*.8)continue;
  float k=sizeOfFoe(BTL.ai[i].role),scale[]={k,0,0,0,0,k,0,0,0,0,k,0,0,0,0,1};
  glPushMatrix();glTranslatef(f.x,f.y,altitude(f.x,f.y)+.02);glRotatef(face33(i),0,0,1);
  glMultMatrixf(scale);pose22(f,BTL.ai[i],i);if(skin20(i))actor20(i);else model(foeModel16(i),0,0,0,0);glPopMatrix();
 }
 casting=0;glPopMatrix();glMatrixMode(5889);glPopMatrix();glMatrixMode(5888);
 bindPanel(36160,0);glViewport(ox,oy,width,height);glEnable(3042);
 activeTex(33985);glBindTexture(TEX,123);activeTex(33984);
 lightRows();shadowReady=1;
}
