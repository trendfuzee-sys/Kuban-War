typedef struct {U map,glass;} Mat18;
typedef struct {U mat,n;B *v,*idx;} Mesh18;
typedef struct {Mat18 mat[8];Mesh18 mesh[12];int count;} Model18;
static Model18 lib18[12];
static int nextMap18=150;
static B *maps18(B *p){
 int n=*(U*)p;p+=4;
 for(int k=0;k<2;k++){
  glBindTexture(TEX,nextMap18++);glTexParameteri(TEX,10241,9987);glTexParameteri(TEX,10240,9729);
  for(int j=0,w=n;w;j++,w/=2){glTexImage2D(TEX,j,6408,w,w,0,6408,5121,p);p+=4*w*w;}
 }
 return p;
}
static void init18(B *p){
 for(int i=0;i<4;i++)p=maps18(p);
 for(int i=0;i<12;i++){
  Model18 *a=lib18+i;int count=*(U*)p;p+=4;
  for(int j=0;j<count;j++){
   a->mat[j]=(Mat18){nextMap18,*(U*)p};p=maps18(p+4);
  }
  a->count=*(U*)p;p+=4;
  for(int j=0;j<a->count;j++){
   U *h=(U*)p;p+=12;
   a->mesh[j]=(Mesh18){h[0],h[2],p,p+h[1]*32};p+=h[1]*32+h[2]*4;
  }
 }
}
