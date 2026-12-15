#include "CascLib.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static HANDLE storage;
static CRITICAL_SECTION guard;
static char detected[MAX_PATH];
struct ReadGuard {
 ReadGuard(){EnterCriticalSection(&guard);}
 ~ReadGuard(){LeaveCriticalSection(&guard);}
};
static void releaseStorage(){if(storage)CascCloseStorage(storage);storage=nullptr;}
extern "C" int KW_Mount(const char* root){
 if(storage)return 1;
 if(!CascOpenStorage(root,CASC_LOCALE_ALL,&storage))return 0;
 InitializeCriticalSection(&guard);
 atexit(releaseStorage);
 // Some builds store assets under a virtual MPQ namespace.
 CASC_FIND_DATA hit={};
 HANDLE scan=CascFindFirstFile(storage,"*UnitData.slk",&hit,nullptr);
 if(scan && scan!=INVALID_HANDLE_VALUE){
  do {
   char *file=hit.szFileName;
   for(char *p=file;*p;++p)if(*p=='/')*p=92;
   size_t n=strlen(file);
   const char *suffix="Units\\UnitData.slk";
   size_t len=strlen(suffix);
   if(n>=len&&!_stricmp(file+n-len,suffix)&&n-len<sizeof detected){
    memcpy(detected,file,n-len);detected[n-len]=0;break;
   }
  }while(CascFindNextFile(scan,&hit));
  CascFindClose(scan);
 }
 return 1;
}
extern "C" unsigned char* KW_Read(const char* name, unsigned int* amount){
 if(!storage||!name||!*name||!amount)return nullptr;
 ReadGuard lock;
 static const char* prefixes[]={detected,"ruRU-War3xLocal.mpq:","ruRU-War3Local.mpq:","War3Patch.mpq:","War3x.mpq:","War3.mpq:","War3xLocal.mpq:","War3Local.mpq:","enUS-War3xLocal.mpq:","enUS-War3Local.mpq:","war3.w3mod:_locales\\ruru.w3mod:","war3.w3mod:","war3.w3mod/",""};
 for(const char* prefix:prefixes){
  char key[1024];int k=snprintf(key,sizeof key,"%s%s",prefix,name);
  if(k<=0||k>=(int)sizeof key)return nullptr;
  for(char* c=key;*c;c++)if(*c=='/')*c='\\';
  HANDLE f=nullptr;
  if(!CascOpenFile(storage,key,CASC_LOCALE_ALL,CASC_OPEN_BY_NAME,&f))continue;
  ULONGLONG n=0;DWORD got=0;unsigned char* buf=nullptr;
  if(CascGetFileSize64(f,&n)&&n>0&&n<=256ull*1024*1024){
   buf=(unsigned char*)malloc((size_t)n+1);
   if(buf&&(!CascReadFile(f,buf,(DWORD)n,&got)||got!=n)){free(buf);buf=nullptr;}
  }
  CascCloseFile(f);
  if(buf){buf[got]=0;*amount=got;return buf;}
 }
 return nullptr;
}
