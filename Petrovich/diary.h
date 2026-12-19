static void road(){
 if(s.chapter==4){
  model(42,12,2.86,0,180);
  model(10,7,1,0,180);
  for(int i=0;i<3;i++)model(10+i,10+i*1.5,-2.5,0,155+i*12);
 }else{
  if(s.chapter==5)model(30,9,3,0,0);
  if(s.chapter==6)model(42,54,-3,0,90);
  if(s.chapter==10){model(31,46,3,0,0);model(30,10,-3,0,0);}
  if(s.chapter==11)model(30,94,3,0,0);
  model(34,s.chapter==11?93:7,s.chapter==11?1:-2,0,175);
 }
 Goal g=goal();
 if(!(s.chapter==4&&!s.stage)&&!(s.chapter==5&&s.stage==2)&&!(s.chapter>=10&&s.stage==2)){
  int id=s.chapter==4&&s.stage==1?5:s.chapter==4?33:s.chapter==10||s.chapter==11||s.stage==2?32:s.stage==1?33:5;
  model(id,g.x,g.y,0,0);
 }
}
