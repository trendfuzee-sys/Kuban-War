
static int skin20(int i){
 int r=BTL.ai[i].role;
 return chief19(r)||r==GUARD||r==DIVER||r==CALLER?18:19;
}
static void actor20(int i){
 int id=skin20(i);Unit f=UTS[i];Tactics t=BTL.ai[i];

 int dead=!arena20&&s.chapter>=10&&(t.role==RAIDER||t.role==DIVER||t.role==CALLER||t.role==BELL||t.role==CAPTAIN);
 if(dead)id=40;
 tint20=dead?0x399aff:chief19(t.role)?0xffc28c:t.role==REBEL?0xc1b3a3:0xffffff;
 Gait33 g=gait33[i];float distance=range(f.x,f.y);
 float phase=g.alive?g.phase:wrap33(f.walk*.9);
 float fold=g.down;
 float stride=g.stride;
 float end=opt[10]>=2?29:16;
 if(f.hp>0){
  float weight=1-ease33((distance-end+6)/6);
  if(fold>.001||(stride>.003&&weight>.001)){
   float nearest=(int)(phase+.5);
   float sample=nearest+(phase-nearest)*weight;
   gaitPose33(id,wrap33(sample),fold,24,stride);
  }else poseAsset23(id,stride<.32?0:(int)(phase+.5)%24);
 }else if(!casting&&s.fall[i]<1.35&&distance<24){
  float t=ease33(s.fall[i]/.65),bend=sn(cap(s.fall[i]*1.18,0,1)*3.14159);
  gaitPose33(id,g.phase,g.down*(1-t)+.49*bend,24,g.stride*(1-t));
 }else poseAsset23(id,0);
 tint20=0xffffff;
 if(dead&&(i%4==0||t.role==CAPTAIN)){glPushMatrix();glTranslatef(.07,0,1.61+.022*sn(phase*.52)*stride-.44*fold);asset18(45);glPopMatrix();}
}
