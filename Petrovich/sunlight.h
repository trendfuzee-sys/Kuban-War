// Orthographic light space sheared along the sun vector. Snap to whole
// shadow texels so subpixel camera motion does not move stationary shadows.
static U sunPanel;
static int uShadow,uRowX,uRowY,uRowZ,uDepth,casting,shadowReady;
static void (*activeTex)(U),(*sampler16)(int,int);
static float sunX,sunY,centerX,centerY,span16;
static int resolution16;
static float elevation16(){
 return s.chapter==5||s.chapter==9?.39f:s.chapter==6?.47f:.50f+.09f*sn(s.chapter*2);
}
static void setupSun(void (*allocate)(int,U*),int (*uniform)(U,const char*)){
 activeTex=(void*)resolve("glActiveTexture");sampler16=(void*)resolve("glUniform1i");
 if((L)activeTex<=3||(L)sampler16<=3)return;
 uRowX=uniform(shader,"rowX");uRowY=uniform(shader,"rowY");uRowZ=uniform(shader,"rowZ");
 uShadow=uniform(shader,"shadow");uDepth=uniform(shader,"depthMap");
 allocate(1,&sunPanel);
 activate(shader);sampler16(uDepth,1);activate(0);
}
static void lightRows(){
 float m[16];glGetFloatv(2982,m);
 // Invert the rigid camera transform before projecting world vertices.
 activate(shader);
 set4(uRowZ,m[8],m[9],m[10],-m[8]*m[12]-m[9]*m[13]-m[10]*m[14]);
 set4(uShadow,sunX,sunY,1/span16,1.f/resolution16);
 set4(uRowX,m[0],m[1],m[2],-m[0]*m[12]-m[1]*m[13]-m[2]*m[14]-centerX);
 set4(uRowY,m[4],m[5],m[6],-m[4]*m[12]-m[5]*m[13]-m[6]*m[14]-centerY);
 activate(0);
}
