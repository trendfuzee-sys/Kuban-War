
static int skin20(int i){
 int r=BTL.ai[i].role;
 return chief19(r)||r==GUARD||r==DIVER||r==CALLER?18:19;
}
static void actor20(int i){
 int id=skin20(i);Unit f=UTS[i];Tactics t=BTL.ai[i];
 int frame=t.lock>0||f.hp<=0||f.stun>0?0:(int)(f.walk*.9f)%24;
 int dead=!arena20&&s.chapter>=10&&(t.role==RAIDER||t.role==DIVER||t.role==CALLER||t.role==BELL||t.role==CAPTAIN);
 if(dead){id=40;if(f.hp>0)frame=((int)(f.walk*.64)+i*5)%24;}
 tint20=dead?0x399aff:chief19(t.role)?0xffc28c:t.role==REBEL?0xc1b3a3:0xffffff;
 float fold=cap(P27.leg[i]*4,0,1)*cap((1.06-P27.leg[i])*5,0,1);
 if((!casting||fold>0)&&range(f.x,f.y)<(opt[10]>=2?23:12)&&f.hp>0)actorPose27(id,dead?f.walk*.64+i*5:f.walk*.9,fold);
 else if(f.hp<=0&&!casting&&s.fall[i]<1.35&&range(f.x,f.y)<24){
  float bend=sn(cap(s.fall[i]*1.18,0,1)*3.14159);
  actorPose27(id,cap(4*bend,0,4),.49*bend);
 }
 else poseAsset23(id,frame);
 tint20=0xffffff;
 if(dead&&(i%4==0||t.role==CAPTAIN)){glPushMatrix();glTranslatef(.07,0,1.61+.022*sn(frame*.52));asset18(45);glPopMatrix();}
}
