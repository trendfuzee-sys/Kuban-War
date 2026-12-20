static void paths23(){
 departure(4,0);syncUI();plan();assert(dawn23());
 for(int i=0;i<31;i++)assert(field20[i].count>0);
 for(int j=0;j<4;j++){
  age=2.1+j*4.4;draw(640,360);
  assert(!glGetError()&&s.x==0&&s.y==0&&s.clock==0);
 }
 press(32);assert(!dawn23());press(13);
 BTL.parts=100;s.essence=0;key['I']=1;
 press('2');press('2');press('2');assert(BTL.up[1]==2&&!s.aspect);
 s.essence=6;press('2');press('2');assert(BTL.up[1]==4&&s.aspect==2&&!s.essence);
 s.essence=10;press('1');press('1');int p=BTL.parts;press('1');
 assert(BTL.up[0]==2&&BTL.parts==p&&s.essence==10);
 int kits=s.kits;press(52);assert(s.kits==kits+1&&s.essence==8&&BTL.parts==p-4);
 key['I']=0;save(1);s=empty;load(1);assert(s.aspect==2&&BTL.up[1]==4);
 for(int j=0;j<2;j++){
  int i=j*7;s.x=lots[i].x;s.y=lots[i].y;s.spare=18;press('J');press('J');
  assert(!occupied(i)&&s.spare==8&&s.oldtown==j+1);
 }
 nextFight();press('1');assert(s.oldtown==2&&s.aspect==2&&s.kits>=2);
 s.x=0;s.y=0;s.hp=40;UTS[0]=(Unit){10,0,100};BTL.ai[0]=(Tactics){RAIDER,1,100};
 plan();for(int i=0;i<200;i++)help23(.025);
 assert(s.hp==61&&s.fort==s.stage);
 puts("2.3 opening, specializations, family assistance, single delivery and persistence PASS");
}
