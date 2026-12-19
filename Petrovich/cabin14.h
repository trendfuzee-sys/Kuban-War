static float hinge14[100];
static int cabin(){
 for(int i=0;i<100;i++){
  Lot l=lots[i];
  if(ab(s.x-l.x)<8&&ab(s.y-l.y)<8&&ab(localX(l,s.x,s.y))<4.8&&ab(localY(l,s.x,s.y))<4.4)return i;
 }
 return -1;
}
static int occupied(int i){return (i%7==0||beacon(i))&&!(s.used[i]&64);}
static void household(float dt){
 for(int i=0;i<100;i++){
  float t=(s.used[i]&1)?1:0;
  hinge14[i]=cap(hinge14[i]+(t?1:-1)*dt*3.7,0,1);
 }
 int i=cabin();if(i<0)return;
 B *state=s.used+i;
 if(tap['T']&&occupied(i)){
  if(s.kits){
   s.kits--;*state|=64;s.mag[0]++;s.mag[2]=1;
   say(L"Хозяйка. Спасибо за перевязку. Я к Нине. Соседи отвлекут часть охраны у следующей цели.");
   sound(4);
  }else say(L"Хозяйка. У меня кровь не останавливается. Принеси аптечку, сынок.");
 }
 if(tap['B']){
  if(*state&16){*state&=~16;say(L"Засов снят. Теперь открой дверь клавишей E.");}
  else{*state=(*state|16)&~1;say(L"Дверь заперта изнутри. B    Отодвинуть засов.");}
  sound(2);
 }
 if(tap['Y']){
  *state^=32;sound(17);
  say(*state&32?L"Свет погашен. Двигайся тихо, чтобы тебя не заметили.":L"В доме снова горит свет.");
 }
}
