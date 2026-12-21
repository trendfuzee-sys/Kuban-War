// The PE loader only maps the engine. Keep game data read-only for the process lifetime.
static B *pack28(const W *leaf,U length,U expected){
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
 H map=(!hi&&size==length)?CreateFileMappingW(f,0,2,0,0,0):0;
 CloseHandle(f);
 if(!map)return 0;
 B *base=MapViewOfFile(map,4,0,0,size);CloseHandle(map);
 if(!base)return 0;
 U sum=2166136261u;
 for(U i=0;i<length;i++)sum=(sum^base[i])*16777619u;
 if(sum==expected)return base;
 UnmapViewOfFile(base);return 0;
}
static void openPack28(void){
 assets=pack28(L"KubanWar-3.0.pak",PACK_BYTES,PACK_FNV);
 districtPack30=pack28(L"District-3.0.pak",WORLD_BYTES,WORLD_FNV);

 if(!assets||!districtPack30){
  MessageBoxW(0,L"Рядом с игрой нужны KubanWar-3.0.pak и District-3.0.pak. Проверьте имена файлов и распакуйте архив целиком.",L"Кубань — ресурсы отсутствуют или повреждены",16);
  ExitProcess(2);
 }
}
