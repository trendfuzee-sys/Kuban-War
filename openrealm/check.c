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
  handle_t list;
  if(!SFileOpenFileEx(a,"(listfile)",0,&list))return 6;
  unsigned int bytes=SFileGetFileSize(list,NULL),got=0;
  char *data=calloc(bytes+1,1);
  if(!SFileReadFile(list,data,bytes,&got,NULL)||got!=bytes)return 7;
  SFileCloseFile(list);
  int voices=0,pics=0;
  for(char *name=strtok(data,"\r\n");name;name=strtok(NULL,"\r\n")){
   handle_t f;
   if(!SFileOpenFileEx(a,name,0,&f))return 8;
   unsigned int len=SFileGetFileSize(f,NULL),nr=0;
   char *buf=calloc(len+1,1);
   if(!SFileReadFile(f,buf,len,&nr,NULL)||len!=nr)return 9;
   if(strstr(name,".wav")){
    if(len<44||memcmp(buf,"RIFF",4)||memcmp(buf+8,"WAVE",4))return 10;
    voices++;
   }
   if(strstr(name,".blp")){
    if(len!=5276||memcmp(buf,"BLP1",4))return 11;
    pics++;
   }
   free(buf);SFileCloseFile(f);
  }
  free(data);
  if(voices<7||pics<1)return 12;
  SFileCloseArchive(a);
 }
 printf("%d maps, all listed members including PCM WAV and BLP, OK\n",argc-1);
}
