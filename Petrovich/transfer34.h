// Move the existing world object to its grip in the camera basis.
// The same lift and lowering curves drive the support hand in render.h.
static float lower34(void){return ease33((G25.time-length25(G25.cut)+.37)/.37);}
static void collect34(int id,float x,float y,float z,float yaw,float pitch,float roll){
 if(!G25.cut){at25(id,x,y,z,yaw,pitch,roll);return;}
 float u=take25(),q=ease33(u),down=lower34();
 float along=id==29?.462:id==42?.424:id==66?.551:id==43?.49:.63;
 float left=id==29?-.159:id==42?-.119:id==66?-.158:id==43?-.153:-.17;
 float up=(id==29?-.158:id==42?-.162:id==66?-.192:id==43?-.202:-.174)-.48*down;
 float forward=along*cs(s.pitch)-up*sn(s.pitch);
 float wx=s.x+forward*cs(s.yaw)-left*sn(s.yaw);
 float wy=s.y+forward*sn(s.yaw)+left*cs(s.yaw);
 float wz=s.z+altitude(s.x,s.y)+along*sn(s.pitch)+up*cs(s.pitch);
 float delta=s.yaw-yaw*.017453293;
 glPushMatrix();
 glTranslatef(x+(wx-x)*q,y+(wy-y)*q,z+(wz-z)*q+.098*sn(3.141593*q));
 glRotatef(yaw+angle(cs(delta),sn(delta))*57.29578*q,0,0,1);
 glRotatef(pitch*(1-q)-57.29578*s.pitch*q,0,1,0);
 glRotatef(roll*(1-q)-8*sn(3.141593*q),1,0,0);
 if(id==29){
  glRotatef(11*q,0,0,1);glRotatef(-66*q,0,1,0);
  glRotatef(22*q,1,0,0);glRotatef(57*q,0,0,1);glTranslatef(.059*q,-.103*q,0);
 }
 asset18(id);glPopMatrix();
}
