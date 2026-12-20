static void chapterTest19(){
 departure(4,0);press(13);s.ammo=1;press('R');assert(s.reload>0);
 press('R');assert(s.reload>0&&s.reloadTried19);
 while(s.reload>0)weapons(.016);
 assert(s.ammo==12&&s.spare==31);
 s.ammo=4;press('R');s.reload=reloadTime()*(1-reloadMark19());press('R');
 assert(s.reload<=0&&s.ammo==12&&s.spare==23&&s.bonus19>0);
 s.stage=2;awardGun(BUCK);assert(s.pickup19>0);save(1);s.pickup19=0;load(1);assert(s.pickup19>0);
 key[1]=1;weapons(.016);key[1]=0;assert(!s.pickup19&&s.ammo==5);
 s.pending=3;s.clock=.15;tap['E']=1;special(0);tap['E']=0;assert(s.hold==5&&BTL.parts==2);
 for(int c=4;c<=10;c++){
  departure(c,0);s.stage=2;scene(2*(c-4)+1);syncUI();plan();
  for(int j=0;j<3;j++){
   age=1+j*3.5;assert(film19());draw(480,270);assert(!glGetError()&&s.x==0&&s.y==0&&s.z==1.62f&&s.clock==0);
  }
  press(32);assert(!film19()&&page==5);press(13);assert(s.chapter==c+1);
 }
 int chapters[]={4,6,7,9,11},roles[]={HOUND,SCOPE,MORTAR,BELL,CAPTAIN};
 for(int j=0;j<5;j++){
  departure(chapters[j],0);press(13);s.stage=j==0||j==3?1:2;plan();Goal g=goal();s.x=g.x;s.y=g.y;
  update(.016);assert(BTL.ai[0].role==roles[j]);Unit *f=UTS;Tactics *a=BTL.ai;
  f->hp=a->max*.44;f->wait=0;combat(.016,g,0);assert(BTL.panic);
  save(1);load(1);assert(BTL.panic&&a->role==roles[j]);
  a->tx=s.x;a->ty=s.y;float hp=s.hp;BTL.invul=0;
  impact19(f,a,0);
  if(!j){assert(a->blind);f->x=s.x+1;f->y=s.y;rushing19(f,a,.02);assert(!a->blind);}
  assert(s.hp<hp);
 }
 puts("1.9 boss phases, skill checks, pickups and 21 shots PASS");
}
