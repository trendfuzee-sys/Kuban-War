typedef struct {U map,glass;} Mat18;
typedef struct {U mat,n;B *v,*idx;} Mesh18;
typedef struct {Mat18 mat[8];Mesh18 mesh[16];int count;} Model18;
#include "catalog30.h"
static B *districtPack30;
static Model18 lib18[MODELS30];
static U actorCount20[MODELS30][16];
static int nextMap18=150;
#include "stream30.h"
static B *maps18(B *p){
 int n=*(U*)p;p+=4;
 for(int k=0;k<2;k++){
  int id=nextMap18++,tail=0;
  glBindTexture(TEX,id);glTexParameteri(TEX,10241,9987);glTexParameteri(TEX,10240,9729);
  if(id>=158)while((n>>tail)>128)tail++;
  pages30[id]=(Page30){p,24,tail,n,0};upload30(id,tail);
  for(int w=n;w;w/=2)p+=4*w*w;
 }
 return p;
}
static B *init18(B *p){
 for(int i=0;i<4;i++)p=maps18(p);
 B *audio=0;
 for(int i=0;i<MODELS30;i++){
  if(i==80){audio=p;p=districtPack30;}
  Model18 *a=lib18+i;int count=*(U*)p;p+=4;
  for(int j=0;j<count;j++){
   a->mat[j]=(Mat18){nextMap18,*(U*)p};p=maps18(p+4);
  }
  a->count=*(U*)p;p+=4;
  for(int j=0;j<a->count;j++){
   U *h=(U*)p;p+=12;
   int frames=i==18||i==19||i==27||i==40?24:i==23||i==25||i==26?12:1;
   actorCount20[i][j]=h[1];
   a->mesh[j]=(Mesh18){h[0],h[2],p,p+h[1]*32*frames};p+=h[1]*32*frames+h[2]*4;
  }
 }
  return audio;
}
