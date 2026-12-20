// Three shots per interlude. Only the renderer borrows the camera.
typedef struct {float x,y,tx,ty;int prop;} Set19;
static Set19 set19(){
 static const Set19 sets[]={
 {11,1.05,12,2.86,12},{8,1.7,9,3.8,17},{143,79,144,80,16},
 {143,-81,144,-80,15},{95,79,96,80,13},{255,1,256,0,16},
 {9,-1.7,10,-3.8,17},{93,1,94,3,12}};
 return sets[s.chapter-4];
}
static int film19(){return page==5&&!sub&&s.scene>=2&&s.scene<=14&&!(s.scene%2)&&age<10.5;}
static void shot19(){
 Set19 a=set19();int j=(int)(age/3.5);
 float t=opt[8]?age/3.5-j:.5,dir=s.chapter%2?1:-1;
 float x=a.tx,y=a.ty,h=1.05;
 if(s.chapter==10&&j==0){x=50;y=44;s.x=39+4*t;s.y=32;s.z=4-2*t;}else if(j==0){
  s.x=x-10+3*t;s.y=y+dir*(5+t*2);s.z=4.4-2*t;if(below22()){s.y=3;s.z=2;}
 }else if(j==1){
  x=a.x;y=a.y;h=a.prop==15?.47:.21;
  s.x=x-(a.prop==17?1.95:1.08)+.36*t;s.y=y+dir*(.78-t*.66);s.z=.57+.13*t;
 }else if(s.chapter==8){
  x=7;y=-2;s.x=12-2*t;s.y=1+t;s.z=1.1;
 }else if(s.chapter==6){
  x=54;y=-10;s.x=61-t*2;s.y=-5-t;s.z=1.28+.5*t;
 }else if(s.chapter==7||s.chapter==9){
  x=s.chapter==9?192:0;y=s.chapter==9?0:channelY();
  s.x=x+(t-.5)*3;s.y=y-(s.chapter==9?4:13)+t*3;s.z=1.3+2*t;
 }else{
  s.x=x+7-1.5*t;s.y=y+dir*(3+t*2);s.z=.64+.71*t;
 }
 s.yaw=angle(x-s.x,y-s.y);s.pitch=angle(range(x,y),altitude(x,y)+h-altitude(s.x,s.y)-s.z);s.clock+=age;
}
static void scenery18(){
 if(PET&&s.chapter<=11){
  Set19 a=set19();
  if(range(a.x,a.y)<32)prop18(a.prop,a.x,a.y,a.prop==17?107:35);
  if(s.chapter==9&&range(192,0)<40){prop18(14,192,1,15);prop18(15,193.3,1,-35);}
  if(s.chapter==4&&range(96,-80)<35)prop18(12,96,-79,-12);
  if(s.chapter==5&&range(52,-80)<35)prop18(12,52,-79,19);
  if(s.chapter==6&&range(54,-2)<35)prop18(14,54,-2.8,-23);
  if(s.chapter==11&&range(-48,-80)<35)prop18(16,-47,-80,10);
 }
 Road18 *r=&s.road;
 if(r->mode&&range(r->x,r->y)<65){
  if(r->mode==1&&!r->done)prop18(5,r->x,r->y,12);
  if(r->mode==2&&!r->done)prop18(4,r->x,r->y,0);
  if(r->mode!=3){
   prop18(6,r->x-2,r->y+1.5,0);
   prop18(6,r->x+2,r->y-1.5,0);
  }
  if(!casting&&r->timer>0){
   glDepthMask(0);
   if(r->mode==1)warningRing(r->x,r->y,4.2,GREEN);
   if(r->mode==2)warningRing(r->x,r->y,.73,0xff8427);
   if(r->fuse>0){warningRing(r->tx,r->ty,5,0xff281a);warningRing(r->tx,r->ty,5*r->fuse/1.72,0xff9a22);}
   glDepthMask(1);
  }
 }
 for(int j=0;j<3;j++){
  float x=wreckX18(j),y=wreckY18(j);
  if(range(x,y)<34+opt[10]*6&&wreck18(j)&&((x-s.x)*cs(s.yaw)+(y-s.y)*sn(s.yaw)>-10))prop18(3,x,y,j==1?180:0);
 }
}
