// Saved group numbers bind patrols to sites, including future objectives.
// 0 patrol, 1 active, 10..57 field sites, 80..82 main perimeter.
static int enlist32(int group,float x,float y,int role,int outer){
 for(int i=0;i<16;i++)if(UTS[i].hp<=0&&post(i,x,y,role,group,outer))return 1;
 return 0;
}
static void roster32(void){
 if(!G25.live||arena20||s.stage>=3||page!=1||s.run.drive)return;
 int stamp=100+s.stage*8+(s.chapter==7&&!s.stage?s.found:0);
 if(G25.ambush==stamp)return;
 int legacy=G25.ambush<100;
 G25.ambush=stamp;
 for(int i=0;i<16;i++)if(UTS[i].hp>0){
  if(legacy&&BTL.ai[i].group==1)continue;
  if((range(UTS[i].x,UTS[i].y)>55&&!clearLine(UTS[i].x,UTS[i].y))||below22()){
   UTS[i]=(Unit){0};s.fall[i]=0;
  }
  else BTL.ai[i].group=0;
 }
 Assault w=assault();if(!w.count)return;
 Goal base=mainGoal32();
 float bx=base.x,by=base.y;
 if(s.chapter==10&&s.stage<2)by=28.7;
 int old=TR.step,limit=TR.full&&TR.stop<=12?TR.stop:old;
 int existing=legacy&&old>=limit&&BTL.tag==stamp-100-s.stage*4&&BTL.phase;
 int n=w.count+(s.level>=3)+(s.level==4)-(s.level==0)+(s.chapter>=7)+(s.chapter==10?3:0);
 int waves=s.chapter==10&&s.stage==1?3:(s.chapter==6&&s.stage==1)||(s.chapter==9&&s.stage==1)||(s.chapter==7&&s.stage==2)?2:1;
 // Round robin reserves one sentry for each position before adding squadmates.
 for(int pass=0;pass<9;pass++){
  if(!existing&&pass<n){
   int role=!pass?w.lead:s.chapter==10?DIVER:pass%3==1?GUNNER:pass%3==2?SPRINTER:GUARD;
   enlist32(80,bx,by,role,0);
  }
  for(int j=old;j<limit;j++){
   TR.step=j;
   int job=job24();
   if(printer27()||(!job&&chapterNote24()%2==0)||job==3)continue;
   Lot l=site24();float x=entryX(l,9),y=entryY(l,9);
   int count=2+(s.level>=3)+(s.chapter>=6)+(job==2)+(s.chapter==10)-!!TR.support;
   if(pass>=count)continue;
   for(int k=j==old?TR.wave:0;k<waves24();k++){
    int role=s.chapter>=10?(pass%2?RAIDER:DIVER):k?SPRINTER:pass==1?GUNNER:s.chapter>=7?GUARD:RAIDER;
    enlist32(10+4*j+k,x,y,role,k>0);
   }
  }
  TR.step=old;
  if(!existing&&pass<3)for(int k=1;k<waves;k++)
   enlist32(80+k,bx,by,s.chapter==10?DIVER:SPRINTER,1);
 }
 TR.step=old;
}
static void dispatch32(Goal g,float d){
 Assault w=assault();if(!w.count)return;
 if(!BTL.phase){call32(80);BTL.phase=1;}
 if(d<30&&!BTL.patrol){BTL.patrol=1;if(locked())say(w.warning);}
 if(BTL.phase==1&&!locked()){
  if(!BTL.second&&!(s.chapter==10&&s.stage==1)){
   BTL.second=1;if(call32(81)){say(L"Данил. На дальней дороге ещё группа. Заходят сбоку!");return;}
  }
  BTL.phase=2;
  say(seals()?L"Стреляй по трём печатям вокруг генератора.":L"Данил. У поста чисто. Можно идти.");
 }
}
