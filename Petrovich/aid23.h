// A runner from the rescued families brings one emergency delivery per objective.
// fort records the stage of the last delivery, warm is the remaining approach time.
static void help23(float dt){
 if(page!=1||arena20||!s.oldtown||below22()||cabin()>=0)return;
 if(G25.live){
  if(s.fort==s.stage||!locked()||(s.hp>52&&s.spare>5))return;
  if(!P27.delivery){P27.delivery=1;say(L"Данил. От соседей тебе свёрток в рюкзаке. Нажми U, когда прижмёт.");}
  if(tap['U']){s.fort=s.stage;P27.delivery=0;s.hp=cap(s.hp+21,0,130);supplies(7);sound(4);}
  return;
 }
 if(s.warm<=0){
  if(s.fort==s.stage||!locked()||(s.hp>52&&s.spare>5))return;
  for(int j=0;j<12;j++){
   float yaw=s.yaw+(j%2?1:-1)*(.87+.43*(j/2));
   float x=s.x+cs(yaw)*8,y=s.y+sn(yaw)*8;
   if(ab(y)>198||x<-190||x>286||!segmentFree(s.x,s.y,x,y)||!clearAt(x,y,2))continue;
   s.nx=x;s.ny=y;s.warm=10;
   say(L"Данил. Наши тебя видят. Прикрой их, они несут перевязочный пакет.");
   break;
  }
  return;
 }
 s.warm=cap(s.warm-dt,0,10);
 float d=range(s.nx,s.ny);
 if(d<1.6){
  if(s.fort!=s.stage){
   s.hp=cap(s.hp+21,0,130);supplies(7);s.fort=s.stage;s.warm=2.2;
   say(L"Соседка. Ты нас тогда не бросил. Держи, ещё патроны в кармане.");
   sound(4);
  }
  return;
 }
 if(s.fort==s.stage)return;
 float k=dt*3.48/d,x=s.nx+(s.x-s.nx)*k,y=s.ny+(s.y-s.ny)*k;
 if(!solid(x,s.ny))s.nx=x;
 if(!solid(s.nx,y))s.ny=y;
}
