static float roadY27(float x){return bend27(x)-bend27(s.run.road);}
static float roadZ27(float x){return slope27(x)-slope27(s.run.road);}
static void car27(int id,float x,float lane,float extra){
 glPushMatrix();glTranslatef(x-s.run.road,roadY27(x)+lane,roadZ27(x)+.035);
 glRotatef(57.29578*angle(6,bend27(x+3)-bend27(x-3))+extra,0,0,1);
 glRotatef(-57.29578*angle(6,slope27(x+3)-slope27(x-3)),0,1,0);
 if(id==68||id==0||id==1||id==2||id==65){
  float length=id==0?2.12:id==65?1.06:3.64;
  glEnable(TEX);glBindTexture(TEX,5);glDepthMask(0);glBegin(7);
  color(0x0b1120,215);tile(0,0,.022,length*1.41,id==65?.66:1.75);
  glEnd();glDepthMask(1);glDisable(TEX);
 }
 if(x==s.run.road&&((id==1&&s.run.drive==1)||(id==65&&s.run.drive==2))){
  float weight=ease33(s.run.velocity/15);
  glTranslatef(0,0,.022*weight*sn(x*.91)+.046*s.run.crash*sn(s.clock*28));
  glRotatef(ride34.pitch,0,1,0);glRotatef(ride34.bank,1,0,0);
 }
 asset18(id);glPopMatrix();
}
static void shoulder29(int id,float x,float lane,float angle){
 glPushMatrix();glTranslatef(x-s.run.road,roadY27(x)+lane,roadZ27(x)+.104*(ab(lane)-4.95)-.033);
 glRotatef(angle,0,0,1);glRotatef(lane>0?5.93:-5.93,1,0,0);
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
 glBegin(7);
 for(int j=begin*2;j<begin*2+46;j++){
  float x=j*4;
  for(int k=-1;k<=1;k++){
   if(!k&&j%2)continue;
   color(k?0xb7af97:0xe9c579,175);
   for(int a=0;a<4;a++){
    float q=x+(a==1||a==2?4:0);
    glVertex3f(q-u,roadY27(q)+4.58*k+(a<2?-.065:.065),roadZ27(q)+.025);
   }
  }
 }
 glEnd();
 for(int j=begin;j<begin+(opt[10]<2?22:31);j++){
  float x=j*8+4,y=roadY27(x),z=roadZ27(x);int area=region27(x);
  if(tunnel27(x)){
   float mat[]={1,(bend27(x+4)-bend27(x-4))/8,(slope27(x+4)-slope27(x-4))/8,0,0,1.25,0,0,0,0,1.36,0,x-u,(roadY27(x-4)+roadY27(x+4))*.5,(roadZ27(x-4)+roadZ27(x+4))*.5-.07,1};
   glPushMatrix();glMultMatrixf(mat);tint20=j%3?0x667280:0xe9a46c;asset18(22);tint20=WHITE;glPopMatrix();
   continue;
  }
  if(j%75==32){shoulder29(M_TOWER,x,26,18);shoulder29(M_SHED,x,-25,0);}
  if(j%37==21)shoulder29(M_TRACTOR,x,-9,16);
  if(j%21==6)shoulder29(M_FENCE,x,6.3,0);
  if(j%33==12)shoulder29(M_POLE,x,-7.2,0);
  if(j%47==11){
   shoulder29(70,x,-13,0);shoulder29(78,x-13,-8,0);
   shoulder29(79,x,12,90);
  }else if(j%23==7)shoulder29(69,x,8,0);
  else if(j%11==3)shoulder29(74,x,-6,90);
  else if(area==0&&j%4==0)shoulder29(72,x,7,9*j);
  else if(area==1&&j%7==1&&x-u<66)shoulder29(76,x,-7,83);
  for(int side=-1;side<=1;side+=2){
   U r=mixBits(j*97+side);int village=area==0||area==4||area==7;
   float gap=side*(10+r%8);if(ab(j%47-11)<=2||j%23==7)gap=side*22;
   glPushMatrix();glTranslatef(x-u,y+gap,z+.17);glRotatef(r%360,0,0,1);
   if(village&&j%3==0){glRotatef(-(int)(r%360)+90*(side<0),0,0,1);asset18(55+(r%2));}
   else if(!village||r%3)model(x-u>70?47:67,0,0,0,0);
   glPopMatrix();
   if(area==1&&x-u<80&&opt[10]>1&&j%2)shoulder29(M_PINE,x,side*18,17*j);
   if(x-u<120&&opt[10]>0){
    float far=side*(23+(r>>6)%14);
    model(47,x-u+3,y+far,z+.105*(ab(far)-5),r%360);
    if(!village&&x-u<61)model(48,x-u+4,y+side*7,z+.15,r%360);
   }
  }
 }
 for(int j=s.run.gate-1;j<s.run.gate+3;j++)if(j>=0){
  float x=obstacle26(j);if(x-u< -48||x-u>160)continue;
  car27(j%8==6?61:j%3==0?2:0,x,side26(j),j%2?175:6);
  if(jam29(j)){
   car27(68,x+9,side26(j),178);car27(0,x+17,side26(j),182);
   car27(2,x+25,side26(j),180);car27(75,x+31,side26(j),0);
  }
 }
 Vehicle29 cars[12];int n=convoy29(cars);
 for(int i=0;i<n;i++){
  Vehicle29 v=cars[i];car27(v.id,v.x,v.y,180);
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
 float follow=bike?.52:10+3*ride34.pull;
 float lane=ab(ride34.road-u)<3&&ride34.mode==s.run.drive?ride34.lane:s.run.lane;
 Body saved34=m;
 m.cy=m.cz=m.rush=m.aim=0;
 m.roll=(bike?.31:-.29)*ride34.bank*opt[15]*.25;
 s.x=-follow;s.y=roadY27(u-follow)+lane*(bike?1:.73);
 s.z=(bike?1.41:4.04)+roadZ27(u-follow)-altitude(s.x,s.y)+(.083*s.run.crash*sn(s.clock*32)+.014*sn(u*.91)*ease33(s.run.velocity/15))*opt[16]*.25;
 s.yaw=angle(follow+12,roadY27(u+12)+lane-s.y);
 s.pitch=angle(follow+12,roadZ27(u+12)-roadZ27(u-follow))-(bike?.11:.187);
 world(w,h);
 glBlendFunc(770,1);rect(0,0,1280,720,0x758396,17);glBlendFunc(770,771);
 m=saved34;s.x=x;s.y=y;s.z=z;s.yaw=a;s.pitch=b;
}
