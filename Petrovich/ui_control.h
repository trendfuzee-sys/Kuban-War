static int ceiling(int n){return n>=21?100:n==0?4:n==1?10:n==2?6:n==3?8:n==10?3:n==11?2:n==12||(n>=14&&n<=19)?4:1;}
static int advanced,drag20=-1;
static float lensNow(){float f=normalLens();return f+(980-f)*m.aim;}
static int prefs(int write){
#ifdef _WIN32
 U n=0;int data[OPTIONS20+1];H f=CreateFileW(write?L"KubanUI09.tmp":L"KubanUI09.cfg",write?0x40000000:0x80000000u,1,0,write?2:3,128,0);
 if(f==(H)-1)return 0;
 if(write){
  data[0]=9001+flatUI;for(int i=0;i<OPTIONS20;i++)data[i+1]=opt[i];
  int ok=WriteFile(f,data,sizeof data,&n,0);CloseHandle(f);
  return ok&&n==sizeof data&&MoveFileExW(L"KubanUI09.tmp",L"KubanUI09.cfg",9);
 }
 int ok=ReadFile(f,data,sizeof data,&n,0);CloseHandle(f);
 if(!ok||(n!=sizeof data&&n!=22*sizeof(int))||(data[0]!=9001&&data[0]!=9002))return 0;flatUI=data[0]-9001;
 if(n==22*sizeof(int))for(int i=21;i<OPTIONS20;i++)data[i+1]=defaults[i];
 for(int i=0;i<OPTIONS20;i++)if(data[i+1]<0||data[i+1]>ceiling(i))return 0;
 for(int i=0;i<OPTIONS20;i++)opt[i]=data[i+1];
#else
 static int mem[OPTIONS20];for(int i=0;i<OPTIONS20;i++)if(write)mem[i]=opt[i];else opt[i]=mem[i];
#endif
 return 1;
}
static int hasSave(int slot){
#ifdef _WIN32
 H f=CreateFileW(path(slot),0x80000000u,1,0,3,128,0);if(f==(H)-1)return 0;CloseHandle(f);return 1;
#else
 return slots[slot].version==7||slots[slot].version==8||slots[slot].version==9||slots[slot].version==10||slots[slot].version==11||slots[slot].version==12||slots[slot].version==13;
#endif
}
static int mx,my,moved,sel,sub,backSel,prevPage=-1,prevScene,confirm,available,quick;
static float age,slide,elapsed;
static float ease(float a){a=cap(a,0,1);return a*a*(3-2*a);}
static int choices(){return page==5&&(s.scene==3||s.scene==13);}
static int countRows(){return sub==1?(advanced==2?7:13):sub==2?1:sub==3?2:page==5?(choices()?2:1):page==6?1:page==3?4:6;}
static float topRow(){return sub==1?(advanced==2?151:112):sub==2?587:sub==3?375:page==5?(choices()?574:601):page==6?621:page==3?339:264;}
static int rowStep(){return sub==1?(advanced==2?67:41):page==5?51:56;}
static int leftRow(){return sub==1?220:sub==2?166:sub==3?355:page==5?79:page==6?90:72;}
static int rowWidth(){return sub==1?840:sub==2?395:sub==3?570:page==5?1118:page==6?488:428;}
static void syncUI(){
 if(prevPage==page&&prevScene==s.scene)return;
 prevPage=page;prevScene=s.scene;sub=0;age=0;sel=0;
 if(page==0||page==2||page==3){
  available=hasSave(0);quick=hasSave(1);
  if(!page&&!available)sel=1;
 }
 slide=sel;
}
static void panel(int n,int cmd){
 if(n)backSel=sel;
 drag20=-1;advanced=0;sub=n;age=0;confirm=cmd;sel=n?0:backSel;slide=sel;
}
static void execute(int action){
 if(action==1){diff=opt[0];departure(4,0);TR.full=G25.live=1;arm();save(0);notice=0;}
 if(action==2){arena20=0;page=0;notice=0;ads=0;s=empty;}
 if(action==3)running=0;
}
static void changeOpt(int i,int delta){
 if(ceiling(i)==1)opt[i]^=1;
 else opt[i]=(int)cap(opt[i]+delta,0,ceiling(i));
 if(!prefs(1))hint(3);
}
static int uiInput(float dt){
 syncUI();age+=dt;
 if(page==5&&s.scene==1&&!sub&&age<18){
  if(tap[32]){age=18;for(int j=0;j<24;j++)if(voices20[j].clip.pcm==field20[24].pcm)voices20[j].clip.count=0;return 1;}
  if(age>=.55&&age-dt<.55)queue20(field20[24],ENV20,1,.95,0);
  for(int j=0;j<6;j++){float at=(j<3?2.75:6.16)+.13*(j%3);if(age>=at&&age-dt<at)queue20(field20[31],ENV20,.68+j*.116,.76,j%2?.34:-.34);}
  if(age>=4.58&&age-dt<4.58)sound(2);
  if(age>=6.5&&age-dt<6.5)queue20(field20[7],ENV20,.87,.61,0);
  if(age>=8.17&&age-dt<8.17)queue20(field20[24],ENV20,1.08,.84,.13);
  if(age>=10.37&&age-dt<10.37)queue20(field20[5],ENV20,.88,.81,-.14);
 }
 if(tap[113]){flatUI=!flatUI;if(!prefs(1))hint(3);return 1;}
 if(cacheJob){if(tap[27])cacheStop=1;return 1;}
 if(!page&&!sub&&(tap[117]||(tap[1]&&mx>=592&&mx<=1209&&my>=456&&my<531))){start20();blockFire=1;return 1;}
 if(!page&&!sub&&tap['P']){cacheDone=0;cacheJob=1;cacheError=0;return 1;}
 elapsed+=dt;
 if(!key[1])blockFire=0;
 if(page==1){
  if(tap[112])hideHUD=!hideHUD;
  if(tap[27]){page=2;return 1;}
  if(tap[120]||tap[119]){load(tap[120]);return 1;}
  return 0;
 }
 if(key[1])blockFire=1;
 if(tap[27]){
  if(sub){if(drag20>=0)prefs(1);panel(0,0);}
  else if(page==2)page=1;
  else if(!page)panel(3,3);
  else if(page==5)panel(3,2);
  else execute(2);
  return 1;
 }
 int rows=countRows(),step=rowStep(),hover=-1;
 if(mx>=leftRow()&&mx<leftRow()+rowWidth()&&my>=topRow()&&my<topRow()+rows*step)hover=(my-topRow())/step;
 if((moved||tap[1])&&hover>=0)sel=hover;
 int dir=(tap[40]||tap['S'])-(tap[38]||tap['W']);
 sel=(sel+rows+dir)%rows;slide+= (sel-slide)*cap(dt*19,0,1);
 int click=tap[1]&&hover>=0,enter=tap[13]||click;
 if(sub==1){
  if(tap[9]||(tap[1]&&mx>=220&&mx<1060&&my>=35&&my<=98)){
   if(drag20>=0)prefs(1);
   advanced=tap[9]?(advanced+1)%3:(mx-220)/280;drag20=-1;age=0;sel=0;slide=0;return 1;
  }
  if(advanced==2){
   if(click&&sel<6&&mx>=530&&mx<=958)drag20=sel;
   if(drag20>=0){
    sel=drag20;
    opt[21+sel]=(int)cap(.5f+(mx-542)*.25f,0,100);
    if(!key[1]){drag20=-1;if(!prefs(1))hint(3);}
   }else if(sel<6){
    int d=(tap[39]||tap['D'])-(tap[37]||tap['A']);
    if(click)d=mx<530?-1:1;
    if(d)changeOpt(21+sel,5*d);
    if(tap[13]){if(sel==2)sound(0);else if(sel==4)sound(19);else if(sel==3)queue20(field20[7],ENV20,1,.6,0);else sound(18);}
   }else if(enter)panel(0,0);
   if(tap[48]){for(int j=21;j<OPTIONS20;j++)opt[j]=defaults[j];if(!prefs(1))hint(3);}
   return 1;
  }
  if(sel<11){
   int d=(tap[39]||tap['D'])-(tap[37]||tap['A']);
   if(enter)d=click&&mx<850?-1:1;
   if(advanced&&sel==10){if(enter){for(int i=0;i<OPTIONS20;i++)opt[i]=defaults[i];if(!prefs(1))hint(3);}}else if(d)changeOpt(sel+11*advanced,d);
  }else if(enter&&sel==11){advanced=!advanced;age=0;sel=0;slide=0;}else if(enter)panel(0,0);
  if(tap[48]){
   for(int i=0;i<OPTIONS20;i++)opt[i]=defaults[i];
   if(!prefs(1))hint(3);
  }
  return 1;
 }
 if(sub==2){if(enter)panel(0,0);return 1;}
 if(sub==3){if(enter){int cmd=confirm,yes=sel;panel(0,0);if(yes)execute(cmd);}return 1;}
 if(page==5){
  if(tap[32]&&s.scene<=14&&!(s.scene%2)&&age<10.5){age=10.5;return 1;}
  feedback=0;
  if(choices()&&enter){tap['1'+sel]=1;converse();tap['1'+sel]=0;}
  else if(click){tap[13]=1;converse();tap[13]=0;}else converse();
  return 1;
 }
 if(page==6){if(enter)execute(2);return 1;}
 if(tap[119]||tap[120]){load(tap[120]);return 1;}
 if(tap['X']){panel(3,3);return 1;}
 if(page&&tap['M']){panel(3,2);return 1;}
 if(!enter)return 1;
 if(arena20&&((page==2&&sel==1)||(page==3&&!sel))){start20();return 1;}
 if(page==3){if(sel<2)load(sel);else if(sel==2)execute(2);else panel(3,3);return 1;}
 if(!sel){if(!page)load(0);else page=1;}
 if(sel==1){if(page){save(1);quick=hasSave(1);}else if(available)panel(3,1);else execute(1);}
 if(sel==2)load(1);
 if(sel==3)panel(1,0);
 if(sel==4)panel(2,0);
 if(sel==5)panel(3,page?2:3);
 return 1;
}
