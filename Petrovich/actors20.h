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
 poseAsset23(id,frame);tint20=0xffffff;
 if(dead&&(i%4==0||t.role==CAPTAIN)){glPushMatrix();glTranslatef(.07,0,1.61+.022*sn(frame*.52));asset18(45);glPopMatrix();}
}
