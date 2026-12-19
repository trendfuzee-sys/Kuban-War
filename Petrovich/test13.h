static void skyTest(){
 // Compare a fixed upper patch after moving, looking around and completing a turn.
 static B before[640*84*3],after[640*84*3];
 departure(4,0);press(13);update(.016);elapsed+=2;
 hideHUD=1;opt[20]=0;opt[10]=2;
 s.yaw=.12;s.pitch=.53;
 draw(1280,720);glReadPixels(320,592,640,84,6407,5121,before);
 s.yaw+=2.5;s.pitch=-.2;draw(1280,720);
 s.x=8;s.y=.4;s.yaw=.12+6.283185307;s.pitch=.53;draw(1280,720);
 glReadPixels(320,592,640,84,6407,5121,after);
 int mismatch=0;for(int i=0;i<640*84*3;i++)if(ab((int)before[i]-after[i])>4)mismatch++;
 printf("Sky turn: %d / %d channels changed by more than four levels\n",mismatch,640*84*3);
 assert(mismatch<1600);
 s.x=s.y=0;s.pitch=.13;s.yaw=.12;frame("sky13a.ppm");
 s.yaw=.58;frame("sky13b.ppm");
 hideHUD=0;
 for(int c=4;c<=11;c++){
  departure(c,0);plan();float lo=0,hi=0;
  for(int x=-192;x<=288;x+=4)for(int y=-200;y<=200;y+=4){
   float h=altitude(x,y);if(h<lo)lo=h;if(h>hi)hi=h;
   if(channelY()<300&&ab(y-channelY())<4)assert(ab(h)<.01);
  }
  printf("Episode %d relief %.1f m\n",c-3,hi-lo);assert(hi-lo>4);
  for(int j=0;j<100;j++){Lot l=lots[j];assert(ab(altitude(l.x,l.y)-altitude(entryX(l,4),entryY(l,4)))<.12);}
 }
 puts("Sky, relief and foundations PASS");
}
