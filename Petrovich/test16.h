static void fleetTest(){
 hideHUD=1;opt[10]=2;
 for(int k=0;k<3;k++){
  departure(k==0?4:k==1?6:11,0);press(13);hitguards();update(.016);notice=0;elapsed+=6;
  hideHUD=1;Vehicle car=transport16();assert(solid(car.x,car.y));
  s.x=k==0?7:k==1?60:100;s.y=k==0?-.9:k==1?1:-2;
  s.yaw=angle((k==0?12:k==1?54:94)-s.x,(k==0?2.86:k==1?-4:3)-s.y);s.pitch=-.085;
  frame(k==0?"jeep16.ppm":k==1?"tow16.ppm":"bus16.ppm");
  assert(shadowReady&&resolution16==1024);
  if(!k){
   opt[10]=0;draw(1280,720);assert(!shadowReady&&!glGetError());
   opt[10]=3;draw(1280,720);assert(shadowReady&&resolution16==2048&&!glGetError());
   opt[10]=2;
  }
  if(k==1){assert(solid(54,-4));s.stage=2;assert(!solid(54,-4));}
 }
 hideHUD=0;puts("Vehicles, collision, tow clearance and shadow quality PASS");
}
