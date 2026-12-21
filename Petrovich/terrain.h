// 16x16 physical tiles per chapter. RGB and all 11 mip levels, 2.4–2.9 cm per texel.
#define TILE_BYTES 4194303
#define MAP_BYTES (256*TILE_BYTES)
static B tilePixels[TILE_BYTES];
static int cacheJob,cacheDone,cacheError,cacheStop;
static int terrainSlot[9];
static U mixBits(U x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);}
static int tintByte(int v){return v<0?0:v>255?255:v;}
static void paintInto30(int ch,int index,B *tilePixels){
 static const U tones[]={0x958247,0x645445,0x99938c,0x727d6e,0xb3904b,0x716966,0x686f70,0x836651};
 U tone=tones[ch-4],seed=ch*770313u;
 int x0=(index%16)*1024,y0=(index/16)*1024;
 for(int row=0;row<1024;row++){
  int y=y0+row;
  U line=seed+y*469193u;
  int broad=0,patch=0;
  for(int j=0;j<1024;j++){
   int x=x0+j;
   if(!(j&63))broad=(int)(mixBits(seed+((x>>6)*809)+((y>>6)*9173))%15)-7;
   if(!(j&7))patch=(int)(mixBits(seed+((x>>3)*137)+((y>>3)*7351))%19)-9;
   U n=mixBits(line+x);
   int f=(int)(n%47)-23+broad+patch;
   if((n&127)<3)f+=31;
   int r=tone>>16,g=tone>>8&255,b=tone&255;
   if(ch==6||ch==9){
    if(x%27<2||y%32<2)f-=33;
    if((x%270)<4||y%320<4)f-=21;
   }else if(ch==8||ch==4){
    int u=(x+y/7)%96;if(u<28){g+=11;r-=19;f-=12;}
    if(u<7)f-=15;
   }else if(ch==10){
    int q=(y+x/14)%19;if(q<2)f-=34;if(x%116==0)f-=40;
   }else if(ch==7){if(((x+y/3)%123)<16)f-=17;g+=((n>>7)&15);}
   else if(ch==11){if(((x+y*3)%491)<42)f-=21;}
   B *p=tilePixels+3*(row*1024+j);p[0]=tintByte(r+f);p[1]=tintByte(g+f);p[2]=tintByte(b+f);
  }
 }
 B *src=tilePixels;
 for(int n=1024;n>1;n/=2){
  B *dst=src+3*n*n;
  for(int y=0;y<n/2;y++)for(int x=0;x<n/2;x++)for(int k=0;k<3;k++){
   B *p=src+(2*y*n+2*x)*3+k;dst[(y*(n/2)+x)*3+k]=(p[0]+p[3]+p[3*n]+p[3*n+3]+2)/4;
  }src=dst;
 }
}
static void paintTile(int ch,int index){paintInto30(ch,index,tilePixels);}
// Bake slope XY and microsurface roughness for each ground tile, including the mip chain.
static void material29(void){
 B *p=tilePixels;
 for(int n=1024;n;n>>=1){
  int prior[1024];
  for(int y=0;y<n;y++){
   int left=0;
   for(int x=0;x<n;x++,p+=3){
    int h=p[1],right=x+1<n?p[4]:h,down=y+1<n?p[3*n+1]:h;
    int a=(x?left:h)-right,b=(y?prior[x]:h)-down;
    prior[x]=left=h;
    p[0]=tintByte(128+a);p[1]=tintByte(128+b);
    p[2]=tintByte(117+(a*a+b*b)/34+h/4);
   }
  }
 }
}
#ifdef _WIN32
extern U GetFileSize(H,U*),SetFilePointer(H,int,int*,U);
extern int DeleteFileW(const W*),GetDiskFreeSpaceExW(const W*,L*,L*,L*);
static H cacheOut;
static W cacheName[]=L"Kuban10-04.map";
static void nameMap(int ch){cacheName[5]=ch>11?50:49;cacheName[6]=ch>11?57:48;if(ch>11)ch-=8;cacheName[8]='0'+ch/10;cacheName[9]='0'+ch%10;}
static H readMap(int ch){
 nameMap(ch);H f=CreateFileW(cacheName,0x80000000u,1,0,3,128,0);if(f==(H)-1)return 0;
 U hi=0;if(GetFileSize(f,&hi)!=MAP_BYTES||hi){CloseHandle(f);return 0;}return f;
}
static void finishCache(int state){
 if(cacheOut){CloseHandle(cacheOut);cacheOut=0;DeleteFileW(L"Kuban10.map.partial");}
 cacheJob=0;cacheError=state;
}
static void buildCache(){
 if(cacheStop){cacheStop=0;finishCache(0);return;}
 int chapter=4+cacheDone/256;
 if(!cacheOut){
  H old=readMap(chapter);
  if(old){CloseHandle(old);cacheDone+=256;if(cacheDone==4096)finishCache(2);return;}
  L bytes=0;
  if(!GetDiskFreeSpaceExW(L".",&bytes,0,0)||bytes<MAP_BYTES+134217728){finishCache(1);return;}
  H out=CreateFileW(L"Kuban10.map.partial",0x40000000,0,0,2,128,0);
  if(out==(H)-1){finishCache(1);return;}cacheOut=out;
 }
 paintTile(chapter>11?chapter-8:chapter,cacheDone%256);if(chapter>11)material29();U n=0;
 if(!WriteFile(cacheOut,tilePixels,TILE_BYTES,&n,0)||n!=TILE_BYTES){finishCache(1);return;}
 if(!(++cacheDone%256)){
  CloseHandle(cacheOut);cacheOut=0;nameMap(chapter);
  if(!MoveFileExW(L"Kuban10.map.partial",cacheName,9)){DeleteFileW(L"Kuban10.map.partial");finishCache(1);return;}
  if(cacheDone==4096)finishCache(2);
 }
}
#endif
static int fetchInto30(int ch,int id,B *tilePixels){
#ifdef _WIN32
 W path[]=L"Kuban10-04.map";if(ch>11){path[5]=50;path[6]=57;ch-=8;}path[8]=48+ch/10;path[9]=48+ch%10;
 H f=CreateFileW(path,0x80000000u,1,0,3,128,0);if(f==(H)-1)return 0;U n=0,hi=0;
 if(GetFileSize(f,&hi)!=MAP_BYTES||hi){CloseHandle(f);return 0;}
 int ok=SetFilePointer(f,id*TILE_BYTES,0,0)==(U)(id*TILE_BYTES)&&ReadFile(f,tilePixels,TILE_BYTES,&n,0)&&n==TILE_BYTES;CloseHandle(f);return ok;
#else
 char path[]="Kuban10-04.map";if(ch>11){path[5]=50;path[6]=57;ch-=8;}path[8]='0'+ch/10;path[9]='0'+ch%10;
 FILE *f=fopen(path,"rb");if(!f)return 0;int ok=!fseek(f,(long)id*TILE_BYTES,0)&&fread(tilePixels,1,TILE_BYTES,f)==TILE_BYTES;fclose(f);return ok;
#endif
}
