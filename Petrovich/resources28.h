// The PE loader only maps the engine. Keep game data read-only for the process lifetime.
static B *pack28(const W *leaf,int legacy){
 static W file[32768];
 U k=GetModuleFileNameW(0,file,32768);
 if(!k||k>=32768)return 0;
 while(k&&file[k-1]!=92&&file[k-1]!='/')k--;
 if(k>32740)return 0;
 while(*leaf)file[k++]=*leaf++;
 file[k]=0;
 H f=CreateFileW(file,0x80000000u,1,0,3,128,0);
 if(f==(H)-1)return 0;
 U hi=0,size=GetFileSize(f,&hi);
 H map=(!hi&&size==(legacy?2006453248u:PACK_BYTES))?CreateFileMappingW(f,0,2,0,0,0):0;
 CloseHandle(f);
 if(!map)return 0;
 B *base=MapViewOfFile(map,4,0,0,size);CloseHandle(map);
 if(!base)return 0;
 U off=0;
 if(legacy){
  // Search for the start of the packed assets in the aligned .rdata section.
  for(off=512;off<1048576&&off+PACK_BYTES<=size;off+=512)
   if(*(U*)(base+off)==0x33bc1&&*(U*)(base+off+4)==0x42e20000)break;
 }
 if(off<1048576&&off+PACK_BYTES<=size){
  B *p=base+off;U sum=2166136261u;
  for(U i=0;i<PACK_BYTES;i++)sum=(sum^p[i])*16777619u;
  if(sum==PACK_FNV)return p;
 }
 UnmapViewOfFile(base);return 0;
}
static void openPack28(void){
 assets=pack28(L"KubanWar-2.8.pak",0);
 if(!assets)assets=pack28(L"KubanWar-2.7.exe",1);
 if(!assets){
  MessageBoxW(0,L"Рядом с игрой нужен KubanWar-2.8.pak или полный KubanWar-2.7.exe. Проверьте имена файлов и распакуйте архив целиком.",L"Кубань — ресурсы отсутствуют или повреждены",16);
  ExitProcess(2);
 }
}
