#include "common/mpq.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char **argv){
 const char* names[]={"war3map.w3e","war3map.w3i","war3map.w3u","war3map.w3a","war3map.j","war3map.doo","war3mapUnits.doo","war3map.wpm"};
 for(int i=1;i<argc;i++){
  handle_t a;if(!SFileOpenArchive(argv[i],0,0,&a)){fprintf(stderr,"%s: archive error\n",argv[i]);return 2;}
  for(int j=0;j<8;j++){
   handle_t f;if(!SFileOpenFileEx(a,names[j],0,&f)){fprintf(stderr,"%s: missing %s\n",argv[i],names[j]);return 3;}
   unsigned int n=SFileGetFileSize(f,NULL),nr=0;char *p=calloc(n+1,1);
   if(!n||!p||!SFileReadFile(f,p,n,&nr,NULL)||n!=nr)return 4;
   if(j==4&&(!strstr(p,"function main takes")||!strstr(p,"function config takes")))return 5;
   free(p);SFileCloseFile(f);
  }
  SFileCloseArchive(a);
 }
 printf("%d maps, 8 members each, OK\n",argc-1);
}
