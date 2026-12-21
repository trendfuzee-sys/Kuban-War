static float ease(float);
// Fixed road coordinates, shared by collision, headlights and HUD. Phase survives checkpoints.
typedef struct {float x,y;int id;} Vehicle29;
static int jam29(int j){return j>=0&&j%5==2;}
static float clearLane29(int j){return side26(j)>0?-2.68:2.68;}
static int convoy29(Vehicle29 *cars){
 int n=0;
 float u=s.run.road,origin=u+P27.trip*12;
 int cycle=(int)(origin/248);
 for(int j=cycle-1;j<=cycle+1;j++){
  int count=2+mixBits(j+91)%3;
  for(int m=0;m<count;m++){
   float x=j*248+60+19*m-12*P27.trip,d=x-u;
   if(d< -18||d>155||x<1)continue;
   float lane=2.84;
   // Traffic follows the open lane past queues and stranded vehicles.
   int near=(int)(x/138);
   for(int a=near-2;a<=near;a++)if(a>=0&&side26(a)>0){
    float gap=x-obstacle26(a);
    float merge=ease((gap+32)/22)*(1-ease((gap-(jam29(a)?38:10))/22));
    lane-=5.55*merge;
   }
   int id=m==0?(j%2?68:2):m==3?68:0;
   cars[n++]=(Vehicle29){x,lane,id};
  }
 }
 return n;
}
static void crash29(float lane,int heavy){
 __typeof__(s.run) *r=&s.run;
 if(r->crash>0)return;
 r->velocity*=heavy?.36:.58;r->hits++;r->crash=.72;
 r->lane=lane<0?2.45:-2.45;r->steer=0;
 queue20(field20[heavy?44:45],ENV20,.89,.58,0);sound(3);
}
static void flow29(){
 Vehicle29 cars[12];int n=convoy29(cars);
 float u=s.run.road,bike=s.run.drive==2;
 for(int k=0;k<n;k++){
  Vehicle29 v=cars[k];float delta=v.x-u;
  if(ab(delta)<(bike?1:3.7)+(v.id?3.5:2)&&ab(s.run.lane-v.y)<(bike?1.38:2.16))
   crash29(v.y,v.id!=0);
 }
 int j=s.run.gate-1;
 if(jam29(j)&&u<obstacle26(j)+31&&ab(s.run.lane-side26(j))<(bike?1.5:2.32))crash29(side26(j),1);
}
