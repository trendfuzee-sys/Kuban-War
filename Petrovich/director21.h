#ifdef _WIN32
extern U GetModuleFileNameW(H,W*,U);
extern H CreateFileMappingW(H,H,U,U,U,const W*),MapViewOfFile(H,U,U,U,L);
extern int UnmapViewOfFile(H);
static void openMusic21(){
 static W path[32768];const W *file=L"KubanMusic.kwm";
 U n=GetModuleFileNameW(0,path,32768);
 if(!n||n>=32768)return;
 while(n&&path[n-1]!=92&&path[n-1]!='/')n--;
 if(n>32750)return;
 while(*file)path[n++]=*file++;
 path[n]=0;
 H f=CreateFileW(path,0x80000000u,1,0,3,128,0);
 if(f==(H)-1)return;
 U hi=0,bytes=GetFileSize(f,&hi);
 H map=(!hi&&bytes>=52&&bytes<=921600124)?CreateFileMappingW(f,0,2,0,0,0):0;
 CloseHandle(f);
 if(!map)return;
 B *data=MapViewOfFile(map,4,0,0,bytes);CloseHandle(map);
 if(data&&!attach21(data,bytes))UnmapViewOfFile(data);
}
#endif
static int dawn23();
static void direct21(){
 static const int chapter[]={1,2,6,3,5,7,4,9};
 static const int arena[]={10,8,9,6,7};
 static int boss=-1;
 static float untilBoss,untilFight,untilSearch;
 static int district=-1,combatTrack=-1;
 if(!page||page==5||arena20||s.run.drive||s.chapter!=district){
  district=s.chapter;untilBoss=untilSearch=untilFight=0;boss=combatTrack=-1;
 }
 play(!opt[5]?-1:page==0?8:s.chapter+5);
 if(!ready21)return;
 target21=1;
 if(page==2||page==3){target21=page==2?.4:.24;return;}
 if(expanded29){
  static const int route[]={15,25,14,9},arenaMix[]={8,22,10,26,23,24,16,19,6,18},region[]={1,2,5,4,27,7,29,12};
  if(!page||page==6||arena20||s.run.drive||G25.cut==6||dawn23()){
   boss=-1;
   request21=!page?0:page==6?11:arena20?arenaMix[(wave20>0?(wave20-1)/2:0)%10]:s.run.drive==2?21:s.run.drive?route[region27(s.run.road)/2]:G25.cut==6?24:17;
   if(dawn23())target21=.32;
   return;
  }
  if(s.chapter<4||s.chapter>11)return;
  request21=s.chapter==4&&s.stage==1?3:s.chapter==7&&s.stage==2?13:region[s.chapter-4];
 }else if(extended26){
  static const int place[]={16,12,4,2,6,3,15,9},waves[]={5,17,19,18,14};
  if(!page||page==6||arena20||s.run.drive||G25.cut==6||dawn23()){
   boss=-1;request21=!page?21:page==6?22:arena20?waves[(wave20>0?(wave20-1)/2:0)%5]:s.run.drive?7:G25.cut==6?20:0;
   if(dawn23())target21=.32;
   return;
  }
  if(s.chapter<4||s.chapter>11)return;
  request21=place[s.chapter-4];
 }else if(!page){request21=0;boss=-1;return;}
 if(page==6){request21=11;boss=-1;return;}
 if(arena20){
  request21=arena[(wave20>0?(wave20-1)/3:0)%5];
  target21=1;boss=-1;return;
 }
 if(s.chapter<4||s.chapter>11)return;
 if(!extended26)request21=chapter[s.chapter-4];
 if(page==5){target21=.56;boss=-1;return;}
 if(G25.cut){
  if(expanded29)request21=G25.cut<=2?17:G25.cut==3?3:G25.cut==4?5:7;
  target21=.64;return;
 }
 int leader=-1,engaged=0,nearby=0;
 for(int i=0;i<16;i++)if(UTS[i].hp>0){
  int r=BTL.ai[i].role;float d=range(UTS[i].x,UTS[i].y);

  if(chief19(r)&&(BTL.ai[i].lock>0||(d<27&&(!G25.live||clearLine(UTS[i].x,UTS[i].y)))))leader=r;
  if(d<34&&(BTL.ai[i].lock>0||P27.shot[i]>0||P27.alert[i]>.8))engaged++;
  if(d<20&&P27.alert[i]>.21)nearby++;
 }
 if(leader>=0){
  boss=expanded29?(leader==HOUND?20:leader==SCOPE?16:leader==MORTAR?6:leader==BELL?23:10):extended26?(leader==HOUND?13:leader==SCOPE?11:leader==MORTAR?10:leader==BELL?1:8):leader==HOUND?8:leader==SCOPE?5:leader==MORTAR?6:leader==BELL?7:10;
  untilBoss=gameTime+3;
 }
 if(boss>=0&&gameTime<untilBoss){request21=boss;return;}
 boss=-1;
 if(!G25.live)return;
 int c=s.chapter-4;
 if(engaged||s.hurt>0){
  if(combatTrack<0||gameTime>=untilFight){
   static const int action[]={8,22,26,18,19,6,24,10};
   static const int old[]={5,17,19,18,14,10,20,8};
   combatTrack=expanded29?choose32(action[c],action[c^1],c<4?8:23,1):extended26?old[c]:arena[c%5];
  }
  untilFight=gameTime+8;
 }
 if(nearby)untilSearch=gameTime+4;
 if(gameTime<untilFight&&combatTrack>=0)request21=combatTrack;
 else if(expanded29){
  if(gameTime<untilSearch)request21=c<3?25:c<6?13:29;
  else if(P27.modal||TR.read||book24||m.inside)request21=choose32(request21,c<3?1:7,c<4?3:12,0);
 }

}
