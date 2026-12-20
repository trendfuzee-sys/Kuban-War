// Survival is isolated from campaign saves and always starts with all guns.
static int flock20;
static float break20,paceX20,paceY20;
static void start20(){
 arena20=1;diff=opt[0];departure(8,0);s.scene=0;page=1;s.stage=1;
 G25.mask=63;G25.clip[0]=50;G25.box[0]=75;G25.clip[1]=1;G25.box[1]=3;wave20=flock20=0;break20=.8;fury20=0;s.kits=3;
 s.x=0;s.y=0;s.yaw=0;BTL.grenades=4;selectGun(RIFLE);change=0;
 say(L"Арена. Убивай вблизи, чтобы лечиться. Серия из пяти убийств даёт форсаж.");
}
static void horde20(float dt){
 static const int bosses[]={HOUND,SCOPE,MORTAR,BELL,CAPTAIN};
 int alive=threats();
 if(alive){
  if(alive<=3+wave20/6&&flock20<1+wave20/4){
   flock20++;pack((int)cap(2+wave20/2,2,10),s.x,s.y,1,wave20%2?SPRINTER:DIVER);
  }
  return;
 }
 if(break20<=0){
  break20=cap(3.6-wave20*.13,1.1,3.6);if(BTL.gun==4)s.spare++;else supplies(32);s.hp=cap(s.hp+cap(36-wave20,12,35),0,130);s.energy=100;
  BTL.grenades=cap(BTL.grenades+2,0,5);if(!(wave20%3))s.kits++;
  say(L"Площадка чиста. Боезапас пополнен. K открывает навыки.");sound(4);
 }
 break20-=dt;if(break20>0)return;
 BTL.phase=0;BTL.panic=0;
 int n=(int)cap(6+wave20+s.level,6,14);
 if(!pack(n,s.x,s.y,1,bosses[wave20%5])){break20=.3;return;}
 wave20++;flock20=0;
 for(int i=0;i<16;i++)if(UTS[i].hp>0){
  Tactics *a=BTL.ai+i;
  if(!chief19(a->role)){
   static const int roles[]={SPRINTER,RAIDER,GUNNER,SPRINTER,DIVER,GUARD,SPRINTER};
   a->role=roles[(i+2*wave20)%7];
  }
  a->max=UTS[i].hp=vitality(a->role)*(.94+.037*wave20);
 }
}
static void aim20(Unit *f,Tactics *a){
 int r=a->role;
 float ahead=r==HOUND?.28:r==MORTAR?.53:r==SCOPE?.21:r==CAPTAIN?.37:0;
 if(ahead){
  float x=s.x+cap(paceX20*ahead,-2.8,2.8),y=s.y+cap(paceY20*ahead,-2.8,2.8);
  if(segmentFree(f->x,f->y,x,y)){a->tx=x;a->ty=y;}
 }
 float pan=(sn(s.yaw)*(f->x-s.x)-cs(s.yaw)*(f->y-s.y))/(range(f->x,f->y)+1);
 queue20(field20[r==MORTAR?4:r==BELL?6:5],BATTLE20,r==SCOPE?1.42:r==BELL?.53:.91,.47,.74*pan);
}
// Pick the first unblocked arc around the obstacle, preferring a clear sight line.
static int flankMove20(Unit *f,int i,float dt){
 float yaw=angle(s.x-f->x,s.y-f->y),sign=(i+(int)(s.clock*.52))%2?1:-1;
 if(below22()&&ab(s.x-f->x)>5){float x=f->x+(s.x>f->x?5:-5);yaw=angle(x-f->x,axis22(x)-f->y);}
 for(int j=0;j<7;j++){
  float t=yaw+sign*((j+1)/2)*.61*(j%2?1:-1),x=cs(t),y=sn(t);
  if(!segmentFree(f->x,f->y,f->x+x*.75,f->y+y*.75))continue;
  f->x+=x*dt*3.35;f->y+=y*dt*3.35;f->face=t*57.29578;f->walk+=dt*13;return 1;
 }
 return 0;
}
