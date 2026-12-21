// The PE loader only maps the engine. Keep game data read-only for the process lifetime.
static B *pack28(const W *leaf){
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
 H map=(!hi&&size==PACK_BYTES)?CreateFileMappingW(f,0,2,0,0,0):0;
 CloseHandle(f);
 if(!map)return 0;
 B *base=MapViewOfFile(map,4,0,0,size);CloseHandle(map);
 if(!base)return 0;
 U sum=2166136261u;
 for(U i=0;i<PACK_BYTES;i++)sum=(sum^base[i])*16777619u;
 if(sum==PACK_FNV)return base;
 UnmapViewOfFile(base);return 0;
}
static void openPack28(void){
 assets=pack28(L"KubanWar-2.9.pak");

 if(!assets){
  MessageBoxW(0,L"Рядом с игрой нужен KubanWar-2.9.pak. Проверьте имена файлов и распакуйте архив целиком.",L"Кубань — ресурсы отсутствуют или повреждены",16);
  ExitProcess(2);
 }
}
