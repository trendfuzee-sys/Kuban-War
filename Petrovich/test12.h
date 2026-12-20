static void combatTest(){
 // The legacy checksum ends just before the new combat data.
 departure(6,0);press(13);save(1);slots[1].version=7;
 slots[1].sum=hash(&slots[1].state,__builtin_offsetof(State,fight));
 s=empty;load(1);assert(s.chapter==6&&s.ammo==12&&BTL.grenades==2);
 diff=1;departure(4,0);press(13);update(.016);s.hp=60;
 for(int i=0;i<3;i++){UTS[i]=(Unit){1.65,0,66,2};s.cool[0]=0;press('Q');}
 assert(s.hp==87&&BTL.chain==3&&s.kills==3);
 BTL.parts=12;key['I']=1;press('1');press('1');assert(BTL.up[0]==2&&!BTL.parts);key['I']=0;
 s.ammo=7;press('F');assert(BTL.gun==SIDEARM&&s.ammo==7&&BTL.grenades==0);
 s.stage=2;press('F');assert(BTL.gun==BUCK&&s.ammo==6);
 s.chapter=6;change=0;selectGun(RIFLE);assert(s.ammo==30);selectGun(BUCK);assert(s.ammo==6);
 UTS[0]=(Unit){2,0,180,1};shoot();assert(UTS[0].hp>0&&s.ammo==5);shoot();assert(UTS[0].hp<=0);
 selectGun(0);assert(s.ammo==7);save(1);s.ammo=0;load(1);assert(s.ammo==7);
 nextFight();assert(BTL.up[0]==2&&s.kills==4);
 departure(6,0);press(13);update(.016);selectGun(BUCK);change=0;BTL.parts=7;
 for(int i=0;i<3;i++){
  UTS[i]=(Unit){6+i*2,(i-1)*2,95,1,1,0,180};BTL.ai[i]=(Tactics){i==0?GUARD:i==1?GUNNER:SPRINTER,1,110};
 }
 BTL.ai[1].lock=.61;s.pitch=-.082;frame("combat12.ppm");
 key['I']=1;frame("bench12.ppm");key['I']=0;press('G');assert(BTL.grenades==1&&s.kills>0);
 departure(11,0);press(13);update(.016);s.stage=2;s.x=82;s.y=1;hitguards();update(.016);
 assert(locked()&&BTL.ai[0].role==CAPTAIN);
 s.yaw=angle(UTS[0].x-s.x,UTS[0].y-s.y);s.pitch=-.065;selectGun(1);change=0;frame("boss12.ppm");
 strike(0,BTL.ai[0].max*.52,0);for(int i=0;i<15;i++)update(.016);
 assert(BTL.panic);save(1);load(1);assert(BTL.panic&&locked());
 // Exercise live encounter gates with normal weapon timers on each route.
 int count=0,total=0;
 for(int c=4;c<=11;c++)for(int k=0;k<3;k++){
  if(c==4&&!k)continue;
  departure(c,0);press(c==5||c==10?'1':13);s.stage=k;hitguards();plan();Goal g=goal();s.x=g.x;s.y=g.y;
  selectGun(unlocked(RIFLE)?RIFLE:SIDEARM);change=0;update(.016);assert(locked());count++;
  for(int j=0;j<1800&&locked()&&page==1;j++){
   int nearest=-1;float best=100;
   for(int i=0;i<16;i++)if(UTS[i].hp>0&&range(UTS[i].x,UTS[i].y)<best&&clearLine(UTS[i].x,UTS[i].y)){
    best=range(UTS[i].x,UTS[i].y);nearest=i;}
   if(nearest>=0){
    Unit f=UTS[nearest];s.yaw=angle(f.x-s.x,f.y-s.y);
    s.pitch=angle(best,1.58*sizeOfFoe(BTL.ai[nearest].role)-s.z+altitude(f.x,f.y)-altitude(s.x,s.y));
   }
   key[1]=nearest>=0;update(.033333f);key[1]=0;
   if(s.hp<55&&s.kits)press('H');
  }
  if(locked()||page!=1||!s.kills)fprintf(stderr,"failed %d %d locked=%d hp=%.1f kills=%d\n",c,k,threats(),s.hp,s.kills);
  assert(!locked()&&page==1&&s.kills>0);
  if(seals()){s.x=180;s.y=0;s.pitch=0;s.yaw=0;frame("seals12.ppm");s.x=g.x;s.y=g.y;shootSeals();}
  total+=s.kills;
 }
 printf("%d armed objectives, %d live kills, magazines, combo, upgrades, boss and saves PASS\n",count,total);
}
