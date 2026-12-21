static void drops29(){
 glDepthMask(0);glEnable(TEX);glBindTexture(TEX,5);glBegin(7);
 for(int i=0;i<36;i++){
  Spot29 b=spots29[i];float age=s.clock-b.t;
  if(age<0||age>14||b.chapter!=s.chapter||range(b.x,b.y)>24)continue;
  U tint=b.blue?0x153768:0x680b12;
  color(tint,238*cap((14-age)*.4,0,1));
  float ground=altitude(b.x,b.y);
  for(int j=0;j<(b.big?15:7);j++){
   float a=2.39996*j+4.77*i,v=.54+.143*(j%6),up=.44+.28*(j%5);
   float t=cap(age,0,.92),flight=b.z+t*up-5.8*t*t;
   if(flight>0&&age<.92){
    float r=.019+.011*(j%4);
    quad(b.x+cs(a)*v*t,b.y+sn(a)*v*t,ground+flight,r*sn(s.yaw),-r*cs(s.yaw),r*1.6);
   }else{
    float dx=.46*v*cs(a),dy=.46*v*sn(a),x=b.x+dx,y=b.y+dy;
    if(j==0){x=b.x;y=b.y;}
    float r=j?.018+.014*(j%4):(.14+.15*b.big)*ease(age*2);
    tile(x,y,altitude(x,y)+parking16(x,y)+.024,r,r*.79);
   }
  }
 }
 glEnd();glDisable(TEX);glDepthMask(1);
}
static void roadside29(){
 if(!PET||below22()||s.run.drive)return;
 float ca=cs(s.yaw),sa=sn(s.yaw);
 for(int i=0;i<100;i++){
  Lot l=lots[i];float dx=l.x-s.x,dy=l.y-s.y,d=dx*dx+dy*dy;
  if(d>(opt[10]>=2?4000:1500)||dx*ca+dy*sa< -13)continue;
  U h=mixBits(i*8191+s.chapter*41);
  float x=l.x-7.42*l.c+2*l.t,y=l.y-7.42*l.t-2*l.c;
  if(s.chapter==10&&y>35)continue;
  int village=s.chapter<6||s.chapter==8;
  int id=village?(h%3?72:76):(h%3?77:73);
  if(id==76&&d>650)continue;
  if(h%5==1)id=71;
  if(h%5==2)id=74;
  if(id==71){x-=.64*l.c;y-=.64*l.t;}
  prop18(id,x,y,l.deg+(id==71?90:0)+(int)(h%17)-8);
  if(d<700&&id==77){prop18(8,x+1.23*l.t,y-1.23*l.c,l.deg-5);}
 }
}
