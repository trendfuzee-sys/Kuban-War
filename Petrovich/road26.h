static void traffic26(){
 float x=s.run.road-138,y=avenue(0,x);
 model(91,x,y+s.run.lane,0,57.29578*angle(6,avenue(0,x+3)-avenue(0,x-3))+8*s.run.steer);
 for(int j=0;j<8;j++){
  float u=obstacle26(j)-138;
  model(j%3==0?92:53,u,avenue(0,u)+side26(j),0,j%2?175:6);
 }
}
static void driveView26(int w,int h){
 float x=s.x,y=s.y,z=s.z,a=s.yaw,b=s.pitch,u=s.run.road-138;
 s.x=u-9;s.y=avenue(0,s.x)+.68*s.run.lane;s.z=4.25+.18*s.run.crash*sn(s.clock*41);
 s.yaw=angle(17,avenue(0,u+8)+s.run.lane-s.y);s.pitch=-.23;
 world(w,h);
 // Keep road silhouettes visible in the night chase.
 glBlendFunc(770,1);rect(0,0,1280,720,0x758396,27);glBlendFunc(770,771);
 s.x=x;s.y=y;s.z=z;s.yaw=a;s.pitch=b;
}
