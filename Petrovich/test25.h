static void arsenalTest25(){
 arena20=0;book24=path24=row24=0;execute(1);press(13);plan();assert(pickup25()==1&&!unlocked(0)&&s.spare==0);
 for(int i=1;i<=2;i++){
  Goal g=goal();assert(!solid(g.x,g.y));s.x=g.x;s.y=g.y;press('E');assert(G25.cut==i);press(32);assert(!G25.cut);
  assert(BTL.gun==(i==1?KEY25:0));
 }
 assert(s.ammo==12&&s.spare==18);G25.mask=63;BTL.grenades=2;s.pitch=.25;
 press('G');assert(G25.pin==1&&BTL.grenades==2);
 for(int j=0;j<28;j++)update(.016);
 assert(G25.thrown&&BTL.grenades==1&&!G25.pin);
 save(1);G25=empty.gear;load(1);assert(G25.thrown&&G25.mask==63);
 for(int j=0;j<226;j++)update(.016);
 assert(!G25.thrown&&BTL.blastTime>0);
 selectGun(2);s.ammo=1;s.spare=4;press('R');
 for(int j=0;j<48;j++)weapons(.016);
 assert(s.ammo==2&&s.spare==3&&s.reload>0);
 selectGun(PKM25);assert(s.ammo==50);selectGun(RPG25);assert(s.ammo==1);shoot();assert(G25.rocket&&s.ammo==0);
 BTL.parts=60;s.essence=10;BTL.up[0]=2;press('K');press('B');press(13);assert(level25(0,1)==1);
 press(39);press(13);assert(!level25(0,2));press(27);
 puts("2.5 pickups, fuse, persistence, shell loading, heavy weapons and exclusive branches PASS");
}
