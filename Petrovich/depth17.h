static void ambient17(int w,int h,float lens,float yaw,float pitch){
 if(!depth17||opt[10]<2||!page||w<1||h<1)return;
 glMatrixMode(5889);glPushMatrix();glMatrixMode(5888);glPushMatrix();flat();
 int reflect31=opt[10]==3&&!m.inside&&!below22()&&s.chapter!=7&&(wet>.09||s.chapter==10);
 if(reflect31){
  activeTex(33986);glBindTexture(TEX,139);
  glTexParameteri(TEX,10241,9729);glTexParameteri(TEX,10240,9729);
  glTexParameteri(TEX,10242,33071);glTexParameteri(TEX,10243,33071);
  glCopyTexImage2D(TEX,0,6407,ox,oy,w,h,0);activeTex(33984);
 }
 glBindTexture(TEX,137);glTexParameteri(TEX,10241,9728);glTexParameteri(TEX,10240,9728);
 glTexParameteri(TEX,10242,33071);glTexParameteri(TEX,10243,33071);
 glCopyTexImage2D(TEX,0,33190,ox,oy,w,h,0);
 activate(depth17);float a=yaw-.24-(s.chapter-4)*.076,e=elevation16(),p=cs(a)*cs(e);
 set4(uRain31,reflect31,wet,s.clock,s.chapter==10);
 float haze=below22()||m.inside||s.run.drive?0:s.chapter==7?.20:s.chapter==10?.18:s.chapter==4?.114:s.chapter==5||s.chapter==9?.045:.069;
 set4(uAO17,1.f/w,1.f/h,lens*w/1280,haze);
 set4(uAir17,sn(a)*cs(e),sn(e)*cs(pitch)-p*sn(pitch),p*cs(pitch)+sn(e)*sn(pitch),below22()?0:s.chapter==5||s.chapter==9?.08:1-.55*rain);
 set4(uLightSpace17,sunX,sunY,span16?1/span16:0,shadowReady&&opt[10]>=2);
 set4(uOrigin17,s.x-centerX,s.y-centerY,s.z+altitude(s.x,s.y)+m.cz,centerY);
 set4(uAxes17,cs(yaw),sn(yaw),sn(pitch),cs(pitch));
 glBegin(7);
 glTexCoord2f(0,1);glVertex3f(0,0,0);glTexCoord2f(1,1);glVertex3f(1280,0,0);
 glTexCoord2f(1,0);glVertex3f(1280,720,0);glTexCoord2f(0,0);glVertex3f(0,720,0);
 glEnd();activate(0);glPopMatrix();glMatrixMode(5889);glPopMatrix();glMatrixMode(5888);glEnable(DEP);
}
