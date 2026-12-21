// Furniture coordinates are local to the rotated lot. Keep the centre and the door clear.
static void place30(int id,float x,float y,float z,float a){
 glPushMatrix();glTranslatef(x,y,z);glRotatef(a,0,0,1);asset18(id);glPopMatrix();
}
static void interior30(int i,Lot l,float d){
 int house=s.chapter==4&&i==3,dan=s.chapter==4&&i==danil26;
 int dorm=(s.chapter==6||s.chapter==9)&&i==hall26;
 float f=l.f,z=altitude(l.x,l.y)+.018;
 glPushMatrix();glTranslatef(l.x,l.y,z);
 if(house||dan||!kind(i)){
  place30(M_RUG,.13,.38*f,.008,90);
  place30(M_SOFA,-4.78,-1.34*f,0,90);
  place30(M_FRIDGE,4.52,-3.36*f,0,180);
  place30(M_CABINET,-4.56,3.8*f,0,0);
  if(dan){
   place30(M_DESK,.42,3.95*f,0,90);
   place30(M_MONITOR,.52,3.97*f,.859,90);
   place30(M_OFFICE,.18,2.96*f,0,68);
   place30(M_PACK,1.56,3.59*f,0,21);
  }else{
   place30(M_STOVE,3.57,-3.57*f,0,180);
   place30(M_TV,2.74,-3.71*f,0,90);
   place30(M_CHAIR,1.92,-3.92*f,0,67);
   if(house||i%3==0){
    place30(M_TOOLS,-2.62,-3.72*f,0,15);
    place30(M_BEER,-1.51,-3.69*f,0,-28);
    place30(M_BOOTS,.97,-4.04*f,0,70);
    place30(M_RADIO,-2.03,-3.94*f,0,65);
   }
  }
 }else if(dorm){
  place30(M_BED,-4.3,-1.94*f,0,90);place30(M_BED,-.54,3.74*f,0,90);
  place30(M_SINK,4.36,-3.6*f,0,180);place30(M_PACK,1.34,3.52*f,0,23);
  place30(M_CABINET,-4.63,3.65*f,0,0);
 }else if(kind(i)==1){
  place30(M_CLINIC,-4.84,-1.7*f,0,0);place30(M_SINK,4.46,-3.37*f,0,180);
  place30(M_CABINET,-4.48,3.72*f,0,0);place30(M_CHAIR,2.61,-3.65*f,0,57);
 }else if(kind(i)==3){
  place30(M_BOARD,-.61,4.41*f,1.23,90);
  place30(M_CLASS,-4.71,-2.13*f,0,0);place30(M_SEAT,-4.63,-3.15*f,0,14);
  place30(M_SHELF,4.76,-3.24*f,0,180);
 }else{
  place30(M_SHELF,-4.74,-2.11*f,0,0);place30(M_SHELF,-4.75,-.64*f,0,0);
  place30(M_DESK,3.72,-3.86*f,0,90);place30(M_OFFICE,3.34,-2.91*f,0,55);
 }
 glPopMatrix();
}
static void garden30(int i,Lot l,float d){
 if(d>57+opt[10]*10||below22())return;
 float f=l.f;
 int town=URBAN||s.chapter==7;
 U r=mixBits(i*133+s.chapter*713);
 glPushMatrix();glTranslatef(l.x,l.y,altitude(l.x,l.y));
 if(d<43&&opt[10]&&!wing26(i)){
  if(town){
   if(i%3==1){
    place30(M_BAGS,-3.35,5.87*f,0,i*17);
    place30(M_BOX,-4.88,5.96*f,0,8);
    if(d<25)place30(M_PACK,-2.14,5.64*f,0,47);
   }else if(i%3==2){
    place30(M_DRUM,-4.9,5.91*f,0,0);
    place30(M_DRUM,-4.12,6.32*f,0,24);
    place30(M_BRICK,-3.1,5.78*f,0,63);
   }else{
    place30(M_BENCH,-3.7,5.87*f,0,180);
    if(d<25)place30(M_CYCLE,-1.56,5.72*f,0,93);
   }
  }else if(r%5!=1&&r%5!=3){
   place30(M_WOOD,-4.01,6.28*f,0,89);
   place30(M_SAW,-2.63,5.94*f,0,23);
   if(d<28)place30(M_TOOLS,-1.84,5.62*f,0,15);
  }else{
   place30(M_DRUM,4.92,5.72*f,0,21);
   place30(M_CART,2.38,6.47*f,0,54);
  }
 }
 if(damage25(i)){
  for(int j=0;j<5;j++)place30(M_BRICK,3.1+.36*j,-5.43*f+.32*sn(i+j),0,j*69);
  place30(M_BAGS,-3.58,-5.95*f,0,0);
 }else if(town){
  place30(M_AC,-2.9,-4.99*f,2.65,90);
  if(i%4==0)place30(M_HYDRANT,-4.48,-6.27*f,0,0);
  if(i%3==0)place30(M_BENCH,3.38,-5.85*f,0,0);
  if(d<34&&i%5==1)place30(M_CYCLE,-3.4,-5.58*f,0,78);
 }else{
  int home=s.chapter==4&&i==3,dan=s.chapter==4&&i==danil26;
  if(home||dan||r%4==0)place30(M_CYCLE,3.03,-5.57*f,0,91);
  if(home||r%4==1)place30(M_CART,-3.94,-5.85*f,0,-29);
  if(dan||r%5==2)place30(M_WELL,-6.99,4.46*f,0,36);
  if(home||r%3==0)place30(M_WOOD,6.85,-.95*f,0,0);
  if(!wing26(i)){
   if(r%5==1)place30(M_LINE,-3,7.45*f,0,22);
   if(r%5==2)place30(M_TRACTOR,3.62,7.01*f,0,9);
   if(r%5==3)place30(M_HAY,-3.42,7.34*f,0,7);
  }
  if(d<23&&r%3==0){
   place30(M_SAW,6.72,-2.76*f,0,45);
   for(int j=0;j<3;j++)place30(M_PUMPKIN,3.1+.51*j,-5.24*f,0,j*45);
  }
 }
 glPopMatrix();
}
static void districtBackdrop30(void){
 int village=s.chapter<6||s.chapter==8,port=s.chapter==10;
 for(int k=0;k<100;k++){
  Lot l=lots[k];float dx=l.x-s.x,dy=l.y-s.y,d=dx*dx+dy*dy;
  if(casting){if(d>(opt[10]==3?3100:1800))continue;}
  else if(d>(opt[10]>=2?23104:14000)||dx*cs(s.yaw)+dy*sn(s.yaw)<-21)continue;
  if(port&&l.y>16)continue;
  if(!casting&&d<6800&&k%3==1){
   float x=l.x+5*l.f,y=avenue(l.row,x)+6.65*l.f;
   if(!water(x,y))prop18(village?M_POLE:M_LAMP,x,y,90*l.f);
  }
  if(!casting&&!village&&k%8==4&&d<4900)prop18(M_PLAY,l.x-2,l.y+12*l.f,0);
  if(!casting&&!village&&k%6==1&&d<4000)prop18(M_STOP,l.x+5,l.y+9*l.f,80);
  if(!opt[10])continue;
  int n=d>9500?1:d>5500&&village?2:village?opt[10]+1:1;
  for(int j=0;j<n;j++){
   U seed=mixBits(7919*k+j*889+37*s.chapter);
   float x=l.x+((int)(seed%190)-95)*.11,y=l.y+l.f*(11.7+((seed>>9)%71)*.1);
   if(!water(x,y)&&ab(y-avenue(l.row,x))>9)plant30((seed&4)?2:3,x,y,seed%360);
  }
 }
 // Mixed tree belts along the outer fields; keep the seaward horizon open.
 if(opt[10]>=2){
  for(int j=0;j<124;j++){
   U r=mixBits(j*1729+53*s.chapter);
   float x=(j%31)*16-192+((int)(r%130)-65)*.12,y=(j/31-2)*88+40+((int)((r>>8)%210)-105)*.16;
   float dx=x-s.x,dy=y-s.y,dd=dx*dx+dy*dy;
   if((casting?dd>2304:dd>25500||dx*cs(s.yaw)+dy*sn(s.yaw)<-20)||water(x,y)||(port&&y>20))continue;
   if(ab(x-48*(int)((x+504)/48)+480)<9)continue;
   int ok=1;
   for(int a=0;a<100;a++)if(ab(x-lots[a].x)<13&&ab(y-lots[a].y)<14){ok=0;break;}
   if(ok&&ab(y-avenue(j/31-2,x))>11&&ab(y-avenue(j/31-1,x))>11){
    plant30((r&8)?2:3,x,y,r%360);
    if(opt[10]==3)plant30(2,x+2.7,y-.9,(r>>10)%360);
   }
  }
 }
 flush30(2,M_BIRCH);flush30(3,M_PINE);
 if(casting)return;
 if(village){
  prop18(M_TOWER,91,157,7);prop18(M_MILL,-78,141,42);
 }else if(port){
  for(int j=0;j<4;j++)prop18(j==1?M_CONTAINER:M_BOX,11+j*8,27,0);
 }else{
  prop18(M_SHED,156,132,88);prop18(M_WAGON,142,146,0);prop18(M_DIG,113,139,92);
 }
}
