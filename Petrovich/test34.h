static void cuts34(){
 arena20=0;
 assert(ab(shortest34(179,-179,.5)-180)<.01);
 for(int i=1;i<=6;i++){
  G25.cut=i;float end=length25(i),prev=0;
  for(int j=0;j<=120;j++){
   G25.time=end-1.6f+1.6f*j/120;
   float t=take25(),q=lower34();
   assert(t+.0001>=prev&&t>=0&&t<=1&&q>=0&&q<=1);
   if(q>.001)assert(t>.999);
   prev=t;
  }
  assert(prev>.999&&lower34()>.999);
 }
 for(int k=0;k<3;k++){
  int hz=k==0?30:k==1?60:144;
  ride34.mode=0;s.run.drive=1;s.run.road=1079;s.run.velocity=18;s.run.steer=0;s.run.lane=0;
  track34(1.f/hz);assert(ride34.pull==0);
  for(int j=0;j<hz;j++){
   s.run.road=1080+18.f*j/hz;float old=ride34.pull;
   track34(1.f/hz);assert(ride34.pull>=old&&ride34.pull-old<.12);
  }
  assert(ride34.pull>.95);
 }
 puts("3.4 six pickup curves, crowd turns and chase camera at 30/60/144 Hz PASS");
}
