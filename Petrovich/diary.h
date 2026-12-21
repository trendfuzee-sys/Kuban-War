static void road(){
 if(arena20||s.run.drive)return;
 step11=gameTime*1.6f;
 Vehicle car=transport16();
 if(car.mesh)model(car.mesh,car.x,car.y,0,car.heading);
 if(dawn23()&&age<12){morningProps23();return;}
 crowd23();
 if(casting)return;
 if(pickup25())return;
 Goal g=goal();
 if(field24()){int t=job24();
  if(G25.live&&(!t||printer27())){
   Lot l=site24();int i=sites24[TR.step];
   if(range(g.x,g.y)<30&&((s.used[i]&1)||cabin()==i)){
    glPushMatrix();glTranslatef(g.x+1.47*l.c-.7*l.f*l.t,g.y+1.47*l.t+.7*l.f*l.c,altitude(l.x,l.y));glRotatef(l.deg-90*l.f,0,0,1);
    asset18(t?59:58);glPopMatrix();
   }
   return;
  }
  if(t==2)villager23(25,g.x,g.y,angle(s.x-g.x,s.y-g.y)*57.2958,s.clock);else if(t==1){
   Lot l=site24();float x=entryX(l,5.08)+2.36*l.c,y=entryY(l,5.08)+2.36*l.t;
   glPushMatrix();glTranslatef(x,y,altitude(l.x,l.y)+1.08);glRotatef(l.deg-90*l.f,0,0,1);asset18(46);glPopMatrix();
  }else if(t==3){prop18(57,g.x,g.y,0);glPushMatrix();glTranslatef(g.x,g.y,altitude(g.x,g.y)+.79);asset18(16);glPopMatrix();}return;}
 if(s.chapter==5&&!s.stage){
  for(int j=0;j<3;j++){
   float t=cap((P27.clubTime-j*.39)/4,0,1),x=g.x+(j-1)*1.15+8*t,y=g.y+.8-2.1*t;
   if(t<1)villager23(t>0&&j==0?27:j==0?23:24,x,y,t>0?-15:angle(s.x-x,s.y-y)*57.3,s.clock+j);
  }return;
 }
 if(s.chapter==4&&s.stage==1){prop18(60,g.x,g.y,20);return;}
 if(s.chapter==8&&s.stage==1){
  prop18(64,g.x,g.y,0);
  if(!P27.bike){prop18(65,g.x+1.2,g.y+1.7,-9);villager23(25,g.x+1,g.y+.6,-134,s.clock);}
  return;
 }
 if(!s.stage&&(s.chapter==6||s.chapter==8||s.chapter==9)){
  prop18(50,g.x+.6,g.y,90);glPushMatrix();glTranslatef(g.x+.6,g.y,altitude(g.x,g.y)+.79);glRotatef(90,1,0,0);asset18(63);glPopMatrix();return;
 }
 if(s.chapter==7&&!s.stage){for(int i=0;i<5;i++)prop18(44,g.x+.16*(i%3),g.y+.19*(i/3),i*44);return;}
 if((s.chapter==6||s.chapter==9)&&s.stage==2){prop18(16,g.x,g.y,0);return;}
 if(s.chapter==9&&s.stage==1){prop18(14,g.x,g.y,0);return;}
 if(s.chapter==7&&s.stage==1)villager23(25,g.x+.86,g.y,180,s.clock);
 if(s.chapter==11&&!s.stage)prop18(16,g.x,g.y,0);
}
