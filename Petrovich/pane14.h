static void panelPass(int w,int h){
 static int oldw,oldh;
 if(flatUI||!glassProgram||w<1||h<1){interface();return;}
 bindPanel(36160,panelFBO);
 if(oldw!=w||oldh!=h){
  glBindTexture(TEX,97);
  glTexParameteri(TEX,10241,9729);glTexParameteri(TEX,10240,9729);
  glTexParameteri(TEX,10242,33071);glTexParameteri(TEX,10243,33071);
  glTexImage2D(TEX,0,6408,w,h,0,6408,5121,0);
  attachPanel(36160,36064,TEX,97,0);
  if(checkPanel(36160)!=36053){bindPanel(36160,0);glassProgram=0;interface();return;}
  oldw=w;oldh=h;
 }
 glViewport(0,0,w,h);glClearColor(0,0,0,0);glClear(16384);
 blendPanel(770,771,1,771);interface();
 bindPanel(36160,0);glViewport(ox,oy,w,h);
 glBlendFunc(1,771);glEnable(TEX);glBindTexture(TEX,97);activate(glassProgram);
 set4(uGlass,glass.curvature,glass.scanline_intensity,glass.aberration,glass.vignette);
 set4(uTexel,1.f/w,1.f/h,glass.glow,0);
 glBegin(7);
 glTexCoord2f(0,1);glVertex3f(0,0,0);glTexCoord2f(1,1);glVertex3f(1280,0,0);
 glTexCoord2f(1,0);glVertex3f(1280,720,0);glTexCoord2f(0,0);glVertex3f(0,720,0);glEnd();
 activate(0);glDisable(TEX);glBlendFunc(770,771);
}
