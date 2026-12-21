static void motionTest33(){
 float ref=0;
 for(int k=0;k<3;k++){
  int hz=k==0?30:k==1?60:144;
  float dt=1.f/hz;
  s=empty;gait33[0]=rest33;
  UTS[0]=(Unit){1,2,100,0,0,0,179};
  step33(dt);
  for(int j=1;j<=hz;j++){
   UTS[0].x=1-3*j*dt;UTS[0].face=-179;
   step33(dt);
   assert(gait33[0].phase>=0&&gait33[0].phase<24);
   assert(ab(face33(0)-180)<1.1);
  }
  assert(gait33[0].stride>.99);
  if(k)assert(ab(ref-gait33[0].phase)<.02);else ref=gait33[0].phase;
  for(int j=0;j<hz;j++)step33(dt);
  assert(gait33[0].stride<.001);
 }
 assert(ease33(0)==0&&ease33(1)==1);
 puts("3.3 gait, shortest turn, stop at 30/60/144 Hz PASS");
}
