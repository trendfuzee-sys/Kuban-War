static void reel18(){
 static B pix[960*540*3];
 for(int j=0;j<4;j++){
  departure(j==0?4:j==1?6:j==2?11:4,0);press(13);hitguards();update(.016);notice=0;elapsed=8;hideHUD=j<3;
  selectGun(0);change=0;opt[10]=2;opt[20]=0;
  if(j==3){
   s.stage=1;s.x=12;s.y=-.6;s.pitch=-.11;s.yaw=.06;BTL.tag=4;BTL.phase=2;s.road.tag=9;s.road.start=113;
   start18(21,0,2);until=0;
  }
  for(int n=0;n<(j==3?66:34);n++){
   float t=n/24.f;
   if(j<3){
    s.clock=gameTime=t+.45f;s.x=j==0?6.5+t:j==1?60-t:100-t;s.y=j==0?-.95+t*.43:j==1?1+t:-2+t;
    s.yaw=angle((j==0?12:j==1?54:94)-s.x,(j==0?2.86:j==1?-4:3)-s.y);s.pitch=-.094;
   }else{
    if(n<=24){s.pitch=angle(range(21,0),altitude(21,0)-altitude(s.x,s.y)+.4-s.z);s.yaw=angle(21-s.x,-s.y);}
    key[1]=n==24;update(1.f/24);key[1]=0;
    if(n==24)assert(s.road.done);
   }
   syncUI();age=1;slide=sel;draw(960,540);glReadPixels(0,0,960,540,6407,5121,pix);assert(!glGetError());
   fwrite(pix,1,sizeof pix,stdout);
   if(n%12==0)fprintf(stderr,"%d %d\n",j,n);
  }
 }
}
