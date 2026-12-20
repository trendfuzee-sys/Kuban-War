static void campaign24(){
 departure(4,0);TR.full=1;arm();press(13);assert(s.spare==18);BTL.parts=50;s.essence=10;
 press('K');assert(book24==1);press(13);assert(BTL.up[0]==1);press(13);assert(BTL.up[0]==1);
 TR.practice[0]=10;press(13);assert(BTL.up[0]==2);press(37);assert(path24==5);press(13);assert(TR.more[2]==1);
 press('I');assert(book24==2);row24=5;press(13);assert(s.spare==28);press(27);
 save(1);s=empty;load(1);assert(TR.full&&TR.more[2]==1&&s.spare==28);
 slots[1].version=9;slots[1].sum=hash(&slots[1].state,__builtin_offsetof(State,trail));load(1);assert(TR.full&&!TR.more[2]&&s.spare==28);
 float length=0;
 for(int c=4;c<=11;c++){
  departure(c,0);TR.full=1;arm();press(c==5||c==10?'1':13);TR.stop=12;
  for(int j=0;j<12;j++){
   TR.step=j;Goal g=goal();Lot l=site24();assert(!solid(g.x,g.y));
   for(int k=0;k<j;k++)assert(sites24[k]!=sites24[j]);
   length+=range(g.x,g.y);s.x=g.x;s.y=g.y;
   hitguards();deploy24(g,0);assert(locked());hitguards();TR.wave=0;
   if(!job24()){s.x=entryX(l,6);s.y=entryY(l,6);useLot(1);assert(s.used[sites24[j]]&1);s.x=l.x;s.y=l.y;}
  }
 }
 printf("Field itinerary %.0f m\n",length);
}
