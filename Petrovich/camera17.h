// Fixed glTF offline layout, checked by import17.py. Units are metres.
typedef struct {float pos[3],normal[3],uv[2],weight[4],bone[4];} V17;
typedef struct {U n,indices;V17 *v;U *idx;} Part17;
static Part17 parts17[4];
static float *tracks17[5];static int frames17[5],joints17;
static float skin17[81][12],stream17[8193][8];
static U hands17,sky17,depth17;
static int uScene17,uView17,uSky17,uLightSpace17,uOrigin17,uAxes17,uWorld17,uAO17,uAir17;
static float flashX17,flashY17;
static B *init17(B *p){
 joints17=*(U*)p;p+=4;
 for(int i=0;i<5;i++){
  frames17[i]=*(U*)p;p+=4;tracks17[i]=(float*)p;p+=frames17[i]*joints17*48;
 }
 for(int i=0;i<4;i++){
  Part17 *r=&parts17[i];r->n=*(U*)p;r->indices=*(U*)(p+4);p+=8;
  r->v=(V17*)p;p+=r->n*sizeof(V17);r->idx=(U*)p;p+=4*r->indices;
 }
 for(int i=0;i<7;i++){
  glBindTexture(TEX,130+i);glTexParameteri(TEX,10241,9987);glTexParameteri(TEX,10240,9729);
  if(i==6)glTexParameteri(TEX,10243,33071);
  for(int n=1024,h=i==6?512:1024,k=0;n;n/=2,h=h>1?h/2:1,k++){
   if(i==6&&hands17)glTexImage2D(TEX,k,34843,n,h,0,6407,5126,p);
   else if(i!=6)glTexImage2D(TEX,k,6408,n,h,0,6408,5121,p);
   p+=n*h*(i==6?12:4);
  }
 }
 return p;
}
