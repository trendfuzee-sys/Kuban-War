static void navigation10(){
 // Flood fill at a one-metre interval. Include every quest branch, supply entrance and crossing.
 static int queue[481*401];static B seen[481*401];
 int total=0;
 for(int chapter=4;chapter<=11;chapter++){
  departure(chapter,0);press(chapter==5||chapter==10?'1':13);hitguards();plan();
  for(int j=0;j<481*401;j++)seen[j]=0;
  int tail=0;queue[tail++]=200*481+192;seen[queue[0]]=1;
  for(int i=0;i<tail;i++){
   int u=queue[i];for(int d=0;d<4;d++){
    int v=u+(d==0?1:d==1?-1:d==2?481:-481);
    if(v<0||v>=481*401||seen[v]||ab(u%481-v%481)>1)continue;
    int x=v%481-192,y=v/481-200;seen[v]=2;
    if(solid(x,y))continue;
    seen[v]=1;queue[tail++]=v;
   }
  }
  for(int i=0;i<100;i++){Lot l=lots[i];assert(seen[(int)(entryY(l,7)+200)*481+(int)entryX(l,7)+192]==1);}
  for(int j=0;j<3;j++){
   s.stage=j;
   int count=(chapter==7&&j==0)?3:(chapter==8&&j==1)?2:1;
   for(int k=0;k<count;k++){
    s.found=k;s.posts=k+1;Goal g=goal();
    assert(seen[(int)(g.y+200)*481+(int)g.x+192]==1);total++;
   }
  }
 }
 assert(total==27);
 departure(9,0);press(13);s.stage=1;s.x=192;s.y=0;for(int u=0;u<4;u++){update(.016);hitguards();}shootSeals();press('3');press('1');assert(s.pending==0);
 press('3');press('2');assert(s.pending==2);save(1);s.pending=0;load(1);assert(s.pending==2);press('1');assert(s.pending==3);
 for(int j=7;j<=10;j+=3){
  departure(j,0);press(j==10?'1':13);hitguards();plan();
  assert(solid(17,channelY()));assert(!solid(0,channelY()));
  s.y=channelY()-12;s.x=2;s.yaw=1.48;s.pitch=-.2;
  for(int a=0;a<10;a++){update(.016);draw(1280,720);}
  frame(j==7?"canal.ppm":"pier.ppm");
 }
 puts("27 objectives, 800 entrances, switch persistence and crossings PASS");
}
