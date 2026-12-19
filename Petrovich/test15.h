static void immersion15(){
 int total=0,full=0;
 for(int i=0;i<20;i++){
  int id=i<4?43+i:71+i,n=cnt[id];full+=n;
  outside15(id,meshes[id],&n);assert(n>0&&n<cnt[id]&&n%3==0);total+=n;
 }
 for(int c=4;c<=11;c++){
  departure(c,0);plan();int inner=0;
  for(int j=0;j<100;j++)inner+=core15(lots[j].x,lots[j].y)<14500;
  printf("Episode %d: %d central lots\n",c-3,inner);
  assert(inner>=30);
  for(int k=1;k<=6;k++)assert(*talk15(c-4,k));
 }
 departure(6,0);press(13);until=0;update(.016);notice=0;
 for(int i=0;i<45;i++)update(.033);
 assert(s.progress[2]>=1);save(1);float stamp=s.progress[2];s.progress[2]=0;load(1);assert(s.progress[2]==stamp);
 notice=0;frame("trip15.ppm");
 departure(4,0);press(13);update(.016);notice=0;
 for(int i=0;i<100;i++){
  Lot l=lots[i];int style=mixBits(i*1543+s.chapter)%5;
  if(kind(i)||style<2||core15(l.x,l.y)<16000)continue;
  s.x=entryX(l,16)-4;s.y=entryY(l,16);s.yaw=angle(l.x-s.x,l.y-s.y);s.pitch=.058;
  frame("village15.ppm");break;
 }
 printf("Facade LOD %d of %d vertices. Dialogue and zoning PASS\n",total,full);
}
