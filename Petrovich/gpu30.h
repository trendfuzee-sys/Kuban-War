// Core OpenGL 3.3 instancing. Older drivers retain the indexed draw path.
static void (*buffers30)(int,U*),(*bind30)(U,U),(*data30)(U,L,const void*,U);
static void (*attrib30)(U,int,U,B,int,const void*),(*divisor30)(U,U),(*on30)(U),(*off30)(U),(*inst30)(U,int,U,const void*,int);
static U instanceBuffer30;static int loc30;
static int rows30[4];static float plants30[4][512][4];
static int batch30;
static void setupGPU30(){
 if(!shader)return;
 const B *v=glGetString(7938);
 if(!v||v[0]<'3'||(v[0]=='3'&&v[2]<'3'))return;
 int (*location)(U,const char*);
#define LOAD30(f,n) f=(void*)resolve("gl" #n);if((L)f<=3)return
 LOAD30(location,GetAttribLocation);LOAD30(buffers30,GenBuffers);LOAD30(bind30,BindBuffer);
 LOAD30(data30,BufferData);LOAD30(attrib30,VertexAttribPointer);LOAD30(divisor30,VertexAttribDivisor);
 LOAD30(on30,EnableVertexAttribArray);LOAD30(off30,DisableVertexAttribArray);LOAD30(inst30,DrawElementsInstanced);
#undef LOAD30
 loc30=location(shader,"placement");
 if(loc30>=0)buffers30(1,&instanceBuffer30);
}
static void plant30(int type,float x,float y,float a){
 if(rows30[type]>=512)return;
 float *r=plants30[type][rows30[type]++];
 r[0]=x;r[1]=y;r[2]=altitude(x,y)+parking16(x,y)-.018;r[3]=a*.01745329;
}
static void asset18(int);
static void flush30(int type,int id){
 int n=rows30[type];rows30[type]=0;if(!n)return;
 if(instanceBuffer30&&opt[10]&&sunPanel){
  bind30(34962,instanceBuffer30);data30(34962,n*16,plants30[type],35040);
  on30(loc30);attrib30(loc30,4,5126,0,16,0);divisor30(loc30,1);bind30(34962,0);
  batch30=n;asset18(id);batch30=0;divisor30(loc30,0);off30(loc30);
 }else for(int i=0;i<n;i++){
  float *r=plants30[type][i];glPushMatrix();glTranslatef(r[0],r[1],r[2]);
  glRotatef(r[3]*57.29578,0,0,1);asset18(id);glPopMatrix();
 }
}
