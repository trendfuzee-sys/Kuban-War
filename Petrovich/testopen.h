static void walkTest(){
 for(int c=4;c<=11;c++){
  departure(c,0);press(c==5||c==10?'1':13);hitguards();plan();
  for(int j=0;j<3;j++){s.stage=j;Goal g=goal();assert(!solid(g.x,g.y));}
  s.stage=0;
  for(int i=0;i<100;i++){
   hitguards();s.hp=130;Lot l=lots[i];s.x=l.x;s.y=l.y-7*l.f;s.yaw=l.f*1.57079633f;
   key['W']=1;for(int k=0;k<15;k++)update(.05);key['W']=0;
   assert((s.y-l.y)*l.f<-5.25);
   press('E');assert(s.used[i]&1);
   key['W']=1;for(int k=0;k<24;k++)update(.05);key['W']=0;
   assert(range(l.x,l.y)<1.2);press('E');assert(s.used[i]&2);
   if(beacon(i)){s.x=l.x+2.7;s.y=l.y+1.6*l.f;press('E');assert(s.used[i]&4);s.x=l.x;s.y=l.y;}
   key['S']=1;for(int k=0;k<35;k++)update(.05);key['S']=0;
   assert((s.y-l.y)*l.f<-5.25);press('E');assert(!(s.used[i]&1));
   s.x=yardX(i);s.y=yardY(i)-2;s.hp=80;s.energy=20;press('E');
   assert(amenity(i)==0?s.hp>80:amenity(i)==1?s.energy==100:!!(s.used[i]&8));
  }
  assert(stations()==3&&people()==9);save(1);s=empty;load(1);assert(s.used[1]&2);assert(stations()==3);
 }
 departure(4,0);press(13);plan();key[9]=1;frame("atlas.ppm");key[9]=0;
 Lot l=lots[48];s.x=l.x;s.y=l.y-9;s.yaw=1.5707963;frame("outside.ppm");s.y=l.y-6;press('E');s.y=l.y-3;s.pitch=-.13;frame("inside.ppm");
}
