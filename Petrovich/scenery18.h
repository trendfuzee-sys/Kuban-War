static void scenery18(){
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
