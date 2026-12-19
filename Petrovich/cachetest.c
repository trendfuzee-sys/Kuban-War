#include <stdio.h>
#include <assert.h>
typedef unsigned int U;typedef unsigned char B;
#include "terrain.h"
int main(){
 for(int c=4;c<=11;c++){
  char p[30];sprintf(p,"Kuban10-%02d.map",c);FILE *f=fopen(p,"wb");assert(f);
  for(int i=0;i<256;i++){paintTile(c,i);assert(fwrite(tilePixels,1,TILE_BYTES,f)==TILE_BYTES);}
  assert(ftell(f)==MAP_BYTES);assert(!fclose(f));assert(fetchTile(c,255));printf("%d OK\n",c);fflush(stdout);
 }
}
