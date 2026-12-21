static void guardTest32(){
 int total=0,bosses=0;
 for(int c=4;c<=11;c++)for(int k=0;k<3;k++){
  departure(c,0);s.scene=0;page=1;arena20=0;TR.full=G25.live=1;G25.mask=63;
  s.stage=k;TR.step=4*k;leg24();plan();recoverPosition();roster32();
  int count=0;
  for(int i=0;i<16;i++)if(UTS[i].hp>0){
   Unit f=UTS[i];count++;total++;
   assert(!solid(f.x,f.y)&&range(f.x,f.y)>=6);
   assert((f.x-s.x)*cs(s.yaw)+(f.y-s.y)*sn(s.yaw)<0||!clearLine(f.x,f.y));
   if(chief19(BTL.ai[i].role))bosses++;
  }
  printf("32 chapter %d stage %d roster %d\n",c,k,count);
  hitguards();roster32();pack(6,s.x,s.y,1,GUNNER);
  for(int i=0;i<16;i++)assert(UTS[i].hp<=0);
 }
 printf("3.2 patrols %d, chiefs %d, placement and early clearance PASS\n",total,bosses);
 assert(total>60&&bosses>=3);
}
