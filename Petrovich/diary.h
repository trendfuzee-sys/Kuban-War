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
 if(field24()){int t=job24();if(t==2)villager23(25,g.x,g.y,angle(s.x-g.x,s.y-g.y)*57.2958,s.clock);else if(t==1){
   Lot l=site24();float x=entryX(l,5.08)+2.36*l.c,y=entryY(l,5.08)+2.36*l.t;
   glPushMatrix();glTranslatef(x,y,altitude(l.x,l.y)+1.08);glRotatef(l.deg-90*l.f,0,0,1);asset18(46);glPopMatrix();
  }else if(t==3){prop18(57,g.x,g.y,0);glPushMatrix();glTranslatef(g.x,g.y,altitude(g.x,g.y)+.79);asset18(16);glPopMatrix();}return;}
 if(!(s.chapter==6&&s.stage==1)&&!(s.chapter==4&&!s.stage)&&!(s.chapter==5&&s.stage==2)&&!(s.chapter>=10&&s.stage==2)){
  int id=s.chapter==4&&s.stage==1?5:s.chapter==4?33:s.chapter==10||s.chapter==11||s.stage==2?32:s.stage==1?33:5;
  if(!(s.chapter==4&&s.stage==2)&&!(s.chapter==9&&s.stage==1)&&!((s.chapter==6||s.chapter==9)&&s.stage==2)&&!(s.chapter==11&&!s.stage))model(id,g.x,g.y,0,0);
 }
}
