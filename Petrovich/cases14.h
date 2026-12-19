typedef struct {float x,y,z,vx,vy,vz,t;int shell;} Brass14;
static Brass14 cases14[20];static int ejectIndex;
static void eject14(int shell){
 float c=cs(s.yaw),v=sn(s.yaw);
 float speed=1.27+.63*sn(37*s.clock);
 cases14[ejectIndex]=(Brass14){s.x+.26*c+.16*v,s.y+.26*v-.16*c,s.z+altitude(s.x,s.y)-.16,
  c*.36+v*speed,v*.36-c*speed,1.81+.4*sn(s.clock*19),4,shell};
 ejectIndex=(ejectIndex+1)%20;
}
static void brassStep(float dt){
 for(int i=0;i<20;i++){
  Brass14 *b=cases14+i;if(b->t<=0)continue;
  b->t-=dt;b->vz-=dt*9.81;
  b->x+=b->vx*dt;b->y+=b->vy*dt;b->z+=b->vz*dt;
  float floor=altitude(b->x,b->y)+.034;
  if(b->z<floor){b->z=floor;b->vz=ab(b->vz)*.32;b->vx*=.68;b->vy*=.68;}
 }
}
static void clearBrass(){for(int i=0;i<20;i++)cases14[i].t=0;}
