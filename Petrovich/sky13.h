// Fixed world directions. The view and perspective are shared with the level,
// but translation, depth writes and fog are disabled for the celestial sphere.
static void skyColor(U a,U b,float t,float f,U light){
 float k=1-t;
 glColor4ub(cap(((a>>16)*k+(b>>16)*t)+(light>>16)*f,0,255),
 cap(((a>>8&255)*k+(b>>8&255)*t)+(light>>8&255)*f,0,255),
 cap(((a&255)*k+(b&255)*t)+(light&255)*f,0,255),255);
}
static void sky13(int night,int mist){
 U zen=night?0x040a18:mist?0x142b40:0x274b6a,mid=night?0x132339:mist?0x48677b:0x9295a1;
 U low=night?0x685363:mist?0x9bb7c1:0xffbc82;
 if(!page){zen=0x07121d;mid=0x304c60;low=0xf5bd84;}
 float az=page?.24+(s.chapter-4)*.076:.62,e=page?elevation16():.26;
 float X=cs(az)*cs(e),Y=sn(az)*cs(e),Z=sn(e);
 glDisable(DEP);glDisable(FOG);glDepthMask(0);glDisable(TEX);
 float dx[97],dy[97];for(int i=0;i<=96;i++){dx[i]=cs(i*.06544984695f);dy[i]=sn(i*.06544984695f);}
 if(sky17&&opt[10]){
  activate(sky17);glEnable(TEX);glBindTexture(TEX,136);
  set4(uSky17,night?.064:mist?.58:1.10,night?.85:mist?.82:rain*.64,night,e);
  for(int j=-24;j<24;j++){
   glBegin(8);
   for(int i=0;i<=96;i++)for(int k=0;k<2;k++){
    float a=(j+k)*.06544984695f;
    glTexCoord2f(.5+i/96.f-az*.15915494,.5-a*.31830989);
    glVertex3f(260*dx[i]*cs(a),260*dy[i]*cs(a),260*sn(a));
   }
   glEnd();
  }
  activate(0);
 }else for(int layer=0;layer<3;layer++){
  if(layer){glEnable(TEX);glBindTexture(TEX,81+layer);}
  for(int j=layer?0:-6;j<24;j++){
   float z[2],r[2];for(int k=0;k<2;k++){
    float a=(j+k)*.06544984695f;if(j==-6&&!k)a=-1.57079633f;
    z[k]=sn(a);r[k]=cs(a);
   }
   glBegin(8);
   for(int i=0;i<=96;i++)for(int k=0;k<2;k++){
    float x=dx[i]*r[k],y=dy[i]*r[k],h=z[k],d=cap(1-(x*X+y*Y+h*Z),0,2);
    if(!layer){
     float f=(night?.14:mist?.21:.58)/(1+24*d);
     skyColor(h<.39?low:mid,h<.39?mid:zen,h<.39?cap(h/.39,0,1):cap((h-.39)*2,0,1),f,night?0x91ceff:0xffde81);
    }else{
     float scale=(layer==1?.33:.64)/(.18+h);
     glTexCoord2f(.19*layer+x*scale,.24*s.chapter+y*scale*1.6);
     color(layer==1?(night?0x0b1626:mist?0x20364a:0x404052):(night?0x6383ad:mist?0xb7d4da:0xffdfb3),
      (layer==1?136:107)*cap(h*8,0,1)*cap(d*82+.24,0,1));
    }
    glVertex3f(260*x,260*y,260*h);
   }glEnd();
  }
  if(!layer&&night){
   glBegin(4);
   for(int i=0;i<680;i++){
    float a=i*2.3999632,b=phase06(i*.43865)*1.46+.085;
    float x=192*cs(a)*cs(b),y=192*sn(a)*cs(b),z=192*sn(b),q=.16+(i%4)*.069;
    color(0xd0e6ff,109+i%129);glVertex3f(x+q*sn(a),y-q*cs(a),z);glVertex3f(x-q*sn(a),y+q*cs(a),z);glVertex3f(x,y,z+q*1.8);
   }glEnd();
  }
 }
 glDisable(TEX);
 if(!sky17||!opt[10])for(int j=0;j<3;j++){
  float r=j==0?44:j==1?16:4.1;
  glBegin(6);color(night?0xc2e4ff:0xfff6cb,j==2?255:178);glVertex3f(160*X,160*Y,160*Z);
  color(night?0xbde9ff:0xffedb5,j==2?251:0);
  for(int i=0;i<=48;i++){
   float u=r*dx[i*2],v=r*dy[i*2];
   glVertex3f(160*X-u*sn(az)-v*Z*cs(az),160*Y+u*cs(az)-v*Z*sn(az),160*Z+v*cs(e));
  }glEnd();
 }
 // Haze layers along the foothills, continuous around the azimuth seam.
 for(int j=0;j<3;j++){
  glBegin(8);
  for(int i=0;i<=512;i++){
   float a=i*.0122718463f,x=300*cs(a),y=300*sn(a);
   float h=14-4*j+(6*sn(a*4+j+s.chapter)+3*sn(a*11-j)+1.4*sn(a*27+j)+.85*sn(a*83))*(CAMP?1.5:.85);
   color(night?0x162334:mist?0x48647a:0x505664,103+j*28);glVertex3f(x,y,h);
   color(night?0x162334:mist?0x627d89:0x958779,247);glVertex3f(x,y,-16);
  }glEnd();
 }
 glDepthMask(1);
}
