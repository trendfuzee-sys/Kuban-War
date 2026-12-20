static void roadTest18(){
 for(int k=1;k<=4;k++){
  departure(4,0);press(13);hitguards();plan();s.stage=1;s.x=12;s.y=-.6;s.pitch=-.11;s.yaw=.06;notice=0;elapsed=8;until=0;
  Goal g=goal();Road18 *r=&s.road;r->tag=9;r->start=range(g.x,g.y)+14;
  start18(21,0,k);assert(r->timer>0&&r->leader>=0);int parts=BTL.parts;
  save(1);s.road=empty.road;load(1);assert(r->mode==k&&r->timer>0);notice=0;until=0;
  if(k==1){
   frame("cargo18.ppm");int n=s.kits;s.x=19;s.y=0;
   for(int i=0;i<122;i++)route18(g,range(g.x,g.y),.05);
   assert(s.kits==n+1&&BTL.parts==parts+2);
  }
  if(k==2){
   frame("ambush18.ppm");s.yaw=angle(21-s.x,-s.y);s.pitch=angle(range(21,0),altitude(21,0)-altitude(s.x,s.y)+.4-s.z);
   shoot();assert(r->done&&BTL.blastTime>0&&BTL.parts>=parts+2);frame("blast18.ppm");
  }
  if(k==3){
   for(int i=0;i<26;i++)route18(g,range(g.x,g.y),.05);
   assert(r->fuse>0);s.x+=7;float hp=s.hp;
   for(int i=0;i<36;i++)route18(g,range(g.x,g.y),.05);
   assert(r->wave==1&&hp==s.hp);route18(g,r->start-44,.01);
  }
  if(k==4){strike(r->leader,2000,0);route18(g,range(g.x,g.y),.01);assert(BTL.parts==parts+3);}
  assert(r->done&&r->timer<=0&&!locked());int earned=BTL.parts;
  route18(g,range(g.x,g.y),.05);assert(BTL.parts==earned);
 }
 departure(6,0);press(13);hitguards();plan();start18(17,0,2);grenade18(17,0);
 assert(s.road.done&&s.road.timer<=0);
 departure(6,0);press(13);hitguards();update(.016);hitguards();
 UTS[0]=(Unit){s.x+2,s.y,100,0,0,0,180};BTL.ai[0]=(Tactics){RAIDER,0,100,.18,s.x,s.y};
 press('C');assert(s.focus18>2&&BTL.invul>.25);
 departure(4,0);press(13);save(1);slots[1].version=8;slots[1].sum=hash(&slots[1].state,__builtin_offsetof(State,road));
 s=empty;load(1);assert(s.chapter==4&&s.road.tag==0);
 int events=0;
 for(int ch=4;ch<=11;ch++){
  departure(ch,0);press(ch==5||ch==10?'1':13);plan();s.stage=ch==4||ch==10?1:0;
  Goal g=goal();if(ch==10){s.stage=2;s.x=80;g=goal();}
  float x=s.x,y=s.y;
  route18(g,range(g.x,g.y),.016);
  for(int j=1;j<=55&&!s.road.mode;j++){
   float t=j*.01f;s.x=x+(g.x-x)*t;s.y=y+(g.y-y)*t;
   if(!solid(s.x,s.y))route18(g,range(g.x,g.y),.016);
  }
  if(s.road.mode){events++;route18(g,range(g.x,g.y),30);assert(s.road.done);}
 }
 printf("Encounters on %d/8 sample routes, rewards and 1.7 migration PASS\n",events);assert(events>=6);
}
