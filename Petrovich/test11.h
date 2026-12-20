static void fieldTest(){
 assert(finishProgram);
 departure(4,0);press(13);update(.016);s.stage=2;s.x=19;s.y=1.6;s.yaw=3.14;frame("rear.ppm");
 s.x=4.2;s.y=.2;s.yaw=.23;s.pitch=-.12;frame("close.ppm");
 s.x=lots[42].x+5;s.y=lots[42].y;assert(solid(s.x,s.y));save(1);load(1);assert(!solid(s.x,s.y));
 s.x=lots[42].x+7;s.y=lots[42].y;s.yaw=3.14;key['W']=1;press('C');
 for(int i=0;i<20;i++)update(.016);
 assert(!solid(s.x,s.y)&&s.x>lots[42].x+6);key['W']=0;
 departure(7,0);press(13);update(.016);s.x=14;s.y=channelY()-6;s.yaw=1.57;
 key['W']=1;press('C');for(int i=0;i<20;i++)update(.016);key['W']=0;
 assert(!water(s.x,s.y)&&s.y<channelY()-5);
 departure(11,0);press(13);hitguards();update(.016);
 hitguards();BTL.ai[0]=(Tactics){0};UTS[0]=(Unit){14,0,100,1,0,0,180};key[17]=1;update(.016);assert(UTS[0].x==14);
 press('L');assert(torch&&UTS[0].x<14);key[17]=0;
 UTS[0].x=4;frame("shore.ppm");press('L');assert(!torch);shoot();assert(s.cool[1]>2);
 float x=s.x;press('C');for(int i=0;i<10;i++)update(.016);
 assert(s.x>x+1&&s.z<1.09&&s.run.slide>0&&s.energy<90&&s.cool[2]>.5);
 departure(6,0);press(13);update(.016);s.x=9;s.y=1.8;s.pitch=-.08;frame("street.ppm");
 key[9]=1;frame("map11.ppm");key[9]=0;
 puts("1.1 migration, walls, water, stealth, torch, noise, forward slide, postprocess PASS");
}
