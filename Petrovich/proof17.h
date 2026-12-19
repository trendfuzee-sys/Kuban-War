static void preview17(){
 assert(hands17&&sky17&&depth17&&finishProgram);
 int list[]={4,5,10};
 for(int j=0;j<3;j++){
  departure(list[j],0);press(j?'1':13);hitguards();update(.016);notice=0;elapsed+=6;hideHUD=1;
  selectGun(0);change=0;opt[10]=2;opt[20]=0;s.yaw=.12;s.pitch=-.09;s.clock=.3;m.aim=0;
  assert(s.pistol&&joints17==81);frame(j==0?"day17.ppm":j==1?"night17.ppm":"rain17.ppm");
  if(!j){
   m.pace=1;frame("walk17.ppm");m.pace=0;
   m.aim=1;frame("aim17.ppm");m.aim=0;s.reload=reloadTime()*.5;frame("load17.ppm");s.ammo=0;s.reload=reloadTime()*.23;frame("full17.ppm");s.reload=0;
   s.cd=.18;BTL.burst=.045;frame("fire17.ppm");s.cd=BTL.burst=0;
  }
 }
}
