static float roadY27(float x){return bend27(x)-bend27(s.run.road);}
static float roadZ27(float x){return slope27(x)-slope27(s.run.road);}
static void car27(int id,float x,float lane,float extra){
 glPushMatrix();glTranslatef(x-s.run.road,roadY27(x)+lane,roadZ27(x)+.035);
 glRotatef(57.29578*angle(6,bend27(x+3)-bend27(x-3))+extra,0,0,1);
 glRotatef(-57.29578*angle(6,slope27(x+3)-slope27(x-3)),0,1,0);
 asset18(id);glPopMatrix();
}
static void traffic26(){
 float u=s.run.road;int begin=(int)(u/8)-3;
 // Continuous edges for both surface and shoulders.
 for(int k=-1;k<=1;k++){
  glEnable(TEX);glBindTexture(TEX,k?156:150);glBegin(8);
  for(int j=begin*2;j<begin*2+65;j++)for(int h=0;h<2;h++){
   float x=j*4,y=k==0?(h?4.95:-4.95):k*(h?53:4.95);
   color(k?0x75796a:0xc2c5cb,255);glTexCoord2f(x*.134,y*.15);
   glVertex3f(x-u,roadY27(x)+y,roadZ27(x)+(k&&h?5:0));
  }
  glEnd();glDisable(TEX);
 }
 glEnable(TEX);glBindTexture(TEX,5);glDepthMask(0);glBegin(7);
 color(0x030611,215);tile(0,s.run.lane,.065,4.45,1.7);
 glEnd();glDepthMask(1);glDisable(TEX);
 for(int j=begin;j<begin+31;j++){
  float x=j*8+4,y=roadY27(x),z=roadZ27(x);int area=region27(x);
  if(tunnel27(x)){
   float mat[]={1,(bend27(x+4)-bend27(x-4))/8,(slope27(x+4)-slope27(x-4))/8,0,0,1.25,0,0,0,0,1.36,0,x-u,(roadY27(x-4)+roadY27(x+4))*.5,(roadZ27(x-4)+roadZ27(x+4))*.5-.07,1};
   glPushMatrix();glMultMatrixf(mat);tint20=j%3?0x667280:0xe9a46c;asset18(22);tint20=WHITE;glPopMatrix();
   continue;
  }
  for(int side=-1;side<=1;side+=2){
   U r=mixBits(j*97+side);int village=area==0||area==4||area==7;
   float gap=side*(8+r%5);
   glPushMatrix();glTranslatef(x-u,y+gap,z+.17);glRotatef(r%360,0,0,1);
   if(village&&j%3==0){glRotatef(-(int)(r%360)+90*(side<0),0,0,1);asset18(55+(r%2));}
   else if(!village||r%3)model(x-u>70?47:67,0,0,0,0);
   glPopMatrix();
   if(!village&&x-u<105)model(47,x-u+3,y+gap*1.72,z+1,r%360);
  }
 }
 for(int j=s.run.gate-1;j<s.run.gate+3;j++)if(j>=0){
  float x=obstacle26(j);if(x-u< -13||x-u>189)continue;
  car27(j%8==6?61:j%3==0?2:0,x,side26(j),j%2?175:6);
 }
 if(s.run.drive==1)car27(1,u,s.run.lane,6*s.run.steer);
 else car27(65,u,s.run.lane,4*s.run.steer);
 if(chase27()){
  float p=5+9*P27.chase+3*sn(s.clock*1.3);
  car27(0,u-11+p*.69,s.run.lane>0?-3.3:3.3,1);
 }
}
static void driveView26(int w,int h){
 float x=s.x,y=s.y,z=s.z,a=s.yaw,b=s.pitch,u=s.run.road;
 int bike=s.run.drive==2;
 float follow=bike?.52:chase27()?13:10;
 s.x=-follow;s.y=roadY27(u-follow)+s.run.lane*(bike?1:.73);
 s.z=(bike?1.41:4.04)+roadZ27(u-follow)-altitude(s.x,s.y)+.13*s.run.crash*sn(s.clock*41);
 s.yaw=angle(follow+12,roadY27(u+12)+s.run.lane-s.y);
 s.pitch=angle(follow+12,roadZ27(u+12)-roadZ27(u-follow))-(bike?.11:.187);
 world(w,h);
 glBlendFunc(770,1);rect(0,0,1280,720,0x758396,17);glBlendFunc(770,771);
 s.x=x;s.y=y;s.z=z;s.yaw=a;s.pitch=b;
}
