static void reel17(){
 static B pix[960*540*3];
 for(int j=0;j<3;j++){
  departure(j==0?4:j==1?5:10,0);press(j?'1':13);hitguards();update(.016);notice=0;elapsed=8;hideHUD=1;
  selectGun(0);change=0;opt[10]=2;opt[20]=0;
  for(int n=0;n<(j?36:96);n++){
   float t=n/24.f;s.clock=gameTime=t+.45f;s.yaw=j?.19-.34*t:.14-.38*smooth13(t*.89);s.pitch=-.085+.025*sn(t*2);
   s.x=j?t*1.1:2.5*smooth13((t-.35)/1.07);m.pace=j?.42:sn(3.14159*cap((t-.35)/1.07,0,1));
   m.aim=j?0:smooth13((t-1.42)*3.8)*(1-smooth13((t-2.14)*4));
   float shot=j==1?t-.58:j?4:t<1.8?t-1.29:t-1.87;
   s.cd=shot>=0?.23-shot:0;BTL.burst=shot>=0?.074-shot:0;
   s.ammo=0;s.reload=!j&&t>=2.44?cap(reloadTime()-(t-2.44),0,reloadTime()):0;
   syncUI();age=1;slide=sel;draw(960,540);glReadPixels(0,0,960,540,6407,5121,pix);assert(!glGetError());
   fwrite(pix,1,sizeof pix,stdout);
   if(n%12==0)fprintf(stderr,"%d %d\n",j,n);
  }
 }
}
