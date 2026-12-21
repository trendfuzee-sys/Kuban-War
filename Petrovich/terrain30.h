// One producer, one render-thread consumer. No OpenGL calls or shared file cursor on worker.
static B staging30[TILE_BYTES];
static int reliefSlot30[9];
static int state30,zone30,index30,slot30,normal30,ready30;
static void fetch30(){
 ready30=fetchInto30(zone30+8*normal30,index30,staging30);
 if(!ready30&&!normal30){paintInto30(zone30,index30,staging30);ready30=1;}
}
#ifdef _WIN32
extern H CreateThread(H,L,U(*)(H),H,U,U*);
extern void Sleep(U);
static U worker30(H unused){
 for(;;){
  if(__atomic_load_n(&state30,__ATOMIC_ACQUIRE)!=1){Sleep(6);continue;}
  fetch30();__atomic_store_n(&state30,2,__ATOMIC_RELEASE);
 }
 return 0;
}
static int threaded30(){
 static int mode;
 if(!mode){
  H h=CreateThread(0,0,worker30,0,0,0);
  mode=h?1:-1;if(h)CloseHandle(h);
 }
 return mode>0;
}
#endif
static void submit30(int k,int id,int normal){
 if(__atomic_load_n(&state30,__ATOMIC_ACQUIRE))return;
 slot30=k;index30=id;zone30=s.chapter;normal30=normal;
#ifdef _WIN32
 if(threaded30()){__atomic_store_n(&state30,1,__ATOMIC_RELEASE);return;}
#endif
 fetch30();__atomic_store_n(&state30,2,__ATOMIC_RELEASE);
}
static void consume30(){
 if(__atomic_load_n(&state30,__ATOMIC_ACQUIRE)!=2)return;
 if(zone30==s.chapter){
  int code=zone30*256+index30;
  if(ready30)texture((normal30?3000:110)+slot30,1024,1024,6407,staging30,1);
  if(normal30)reliefSlot30[slot30]=ready30?code:-code;else terrainSlot[slot30]=code;
 }
 __atomic_store_n(&state30,0,__ATOMIC_RELEASE);
}
