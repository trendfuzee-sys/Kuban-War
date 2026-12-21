// Presentation only. Advance once per simulation tick, never once per render pass.
typedef struct {
 float x,y,phase,stride,turn,brace,flinch,fire,face,lean,down;
 int alive,role;
} Gait33;
static Gait33 gait33[16],rest33;
static float ease33(float t){
 t=cap(t,0,1);return t*t*t*(10+t*(6*t-15));
}
static float wrap33(float x){
 while(x>=24)x-=24;
 while(x<0)x+=24;
 return x;
}
static void step33(float dt){
 for(int i=0;i<16;i++){
  Unit f=UTS[i];Tactics a=BTL.ai[i];Gait33 *g=gait33+i;
  if(f.hp<=0){g->alive=0;continue;}
  float dx=f.x-g->x,dy=f.y-g->y,d=dist(dx,dy);
  if(!g->alive||d>1.8||a.role!=g->role){
   *g=rest33;g->face=f.face;g->phase=(i*7)%24;g->alive=1;g->role=a.role;
   dx=dy=d=0;
  }
  g->x=f.x;g->y=f.y;
  float diff=(f.face-g->face)*.017453293;
  float turn=angle(cs(diff),sn(diff))*57.29578;
  float delta=cap(blend(0,turn,18,dt),-440*dt,440*dt);
  g->face+=delta;
  float yaw=g->face*.017453293,forward=dx*cs(yaw)+dy*sn(yaw);
  float side=dy*cs(yaw)-dx*sn(yaw);
  float speed=cap(d/dt,0,8),run=ease33((speed-1.6)/3.2);
  float cycles=d/(1.42+.82*run);
  if(forward<-.4*d)cycles=-cycles;
  g->phase=wrap33(g->phase+24*cycles);
  g->stride=blend(g->stride,cap(speed*.82,0,1),d>.0001?16:12,dt);
  g->turn=blend(g->turn,cap(delta/(dt*280),-1,1),11,dt);
  g->lean=blend(g->lean,cap(side/(dt*3.4),-1,1),9,dt);
  g->brace=blend(g->brace,a.lock>0,15,dt);
  g->fire=blend(g->fire,P27.shot[i]>0,23,dt);
  g->flinch=blend(g->flinch,f.stun>0,22,dt);
  g->down=blend(g->down,cap(P27.leg[i]*4.5,0,1),15,dt);
 }
}
static float face33(int i){return gait33[i].alive?gait33[i].face:UTS[i].face;}
