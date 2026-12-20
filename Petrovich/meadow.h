// Fixed planting beds. Cull by patch before drawing individual stalks.
static void meadow(){
 int count=opt[10]*42+42;
 for(int k=0;k<100;k++){
  Lot l=lots[k];float x=l.x,y=l.y,f=l.f;
  float road=avenue(l.row,x);
  float near=range(x,y);
  if(near>78||(near>24&&ab(s.pitch)<.9&&((x-s.x)*cs(s.yaw)+(y-s.y)*sn(s.yaw))<near*.35-16)||(near>28&&(x-s.x)*cs(s.yaw)+(y-s.y)*sn(s.yaw)<-20))continue;
  U h=mixBits(k*634+s.chapter);
  if(!URBAN&&near<63&&h%3!=1&&!(s.chapter==4&&k==3)){
   float b=y-f*8.6;
   glBegin(7);
   for(int a=-1;a<=1;a+=2){
    float p=x+(a<0?-7:2);
    U c=h%2?0x796248:0x668178;
    for(int j=0;j<2;j++)block10(p,b,-.05+.44*j+.33,5,.075,.079,0x523c29);
    for(int j=0;j<19;j++)block10(p+.27*j,b-.05,-.13,.184,.076,.99+.064*sn(j*51+k),c);
   }glEnd();
  }
  if(near>52||URBAN)continue;
  glBegin(4);
  for(int j=0;j<count;j++){
   h=h*1664525u+1013904223u;
   float a=x-12+(h%2400)*.01,b=road+f*(7+((h>>16)%930)*.01);
   if(ab(a-x)<2||ab(b-y)<7||!roadside(l.row,a))continue;
   float z=.19+.018*((h>>8)%32),w=.028+(h%5)*.006;
   float lean=.13*sn(s.clock*1.6f+.77*a+b);
   for(int v=-1;v<=1;v++){
    color(0x443423,244);glVertex3f(a-w,b,-.14);glVertex3f(a+w,b+.04,-.14);
    color(v?0x897342:0xbda257,238);glVertex3f(a+lean+v*.17,b+.075*v,z);
   }
   if((CAMP||s.chapter==4)&&(h%6==0)){
    float u=.87+z*.87;
    color(0x4c5829,255);glVertex3f(a-.023,b,-.14);glVertex3f(a+.026,b,-.14);glVertex3f(a+lean,b,u);
    a+=lean;
    for(int t=0;t<10;t++){
     float c=cs(t*.62832),d=sn(t*.62832);
     color(t%2?0xffb52b:0xe6961a,255);
     glVertex3f(a-.046*d,b,u+.046*c);glVertex3f(a+.046*d,b,u-.046*c);glVertex3f(a+.173*c,b,u+.173*d);
     color(0x4e301e,255);glVertex3f(a,b-.012*f,u);glVertex3f(a+.074*c,b-.012*f,u+.074*d);glVertex3f(a+.074*(c-d*.74),b-.012*f,u+.074*(d+c*.74));
    }
   }
  }glEnd();
 }
}
