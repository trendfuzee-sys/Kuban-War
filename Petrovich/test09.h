static void regression09(){
 float first=0;
 for(int k=0;k<3;k++){
  int rate=k==0?30:k==1?60:144;
  departure(4,0);press(13);key['W']=1;
  for(int j=0;j<rate;j++)update(1.f/rate);key['W']=0;
  if(!k)first=s.x;else assert(ab(s.x-first)<.035);
  key[17]=1;float last=s.z;
  for(int j=0;j<rate;j++){update(1.f/rate);assert(s.z<=last+.001&&last-s.z<.18);last=s.z;}
  assert(ab(s.z-1.07)<.01);key[17]=0;
  for(int j=0;j<rate;j++)update(1.f/rate);
  press(32);float high=0;
  for(int j=0;j<rate*2;j++){update(1.f/rate);if(s.z>high)high=s.z;}
  assert(high>2.25&&high<2.4&&ab(m.landing)<.002);
 }
 departure(10,0);press('1');hitguards();update(.016);assert(rain>.5);
 key['I']=1;frame("inventory.ppm");key['I']=0;
 opt[20]=1;for(int j=0;j<3;j++){s.yaw+=.04;draw(1280,720);assert(!glGetError());}
 opt[20]=0;
 departure(4,0);press(13);update(.016);assert(!rain);
 for(int j=0;j<4;j++){opt[10]=j;draw(1280,720);assert(!glGetError());}
 opt[10]=2;
 for(int j=0;j<108000;j++){
  key['W']=j%360<180;key['S']=!key['W'];key[17]=j%450<10;
  update(1.f/60);assert(s.z>.99&&s.z<2&&s.x>=-192&&s.x<=288);
 }
 key['W']=key['S']=key[17]=0;
 short pcm[2048];renderSound(pcm,1024);int sum=0;for(int i=0;i<2048;i++)sum+=ab(pcm[i]);assert(sum>1000);
 puts("30/60/144 motion, 30 min simulated, weather, four presets, audio, blur PASS");
}
