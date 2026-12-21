static float slam27[100],hinge14[100],leave23[100];
static int cabin(){
 if(below22())return -1;
 for(int i=0;i<100;i++){
  Lot l=lots[i];
  if(ab(s.x-l.x)<8&&ab(s.y-l.y)<8&&ab(localX(l,s.x,s.y))<4.8&&ab(localY(l,s.x,s.y))<4.4)return i;
 }
 return -1;
}
static int occupied(int i){return (i%7==0||beacon(i))&&!(s.used[i]&64);}
static void household(float dt){
 for(int i=0;i<100;i++){
  leave23[i]=cap(leave23[i]-dt,0,7);
  Lot l=lots[i];
  if(!(s.used[i]&17)&&key[16]&&key['W']&&s.energy>2&&range(entryX(l,4.9),entryY(l,4.9))<2.1&&
    (l.c*sn(s.yaw)-l.t*cs(s.yaw))*l.f>.62){
   s.used[i]|=1;slam27[i]=.68;s.cool[1]=2;s.energy-=2;queue20(field20[34],ENV20,1.25,1,0);sound(3);
  }
  float t=(s.used[i]&1)?1:0;
  if(slam27[i]>0&&t){
   slam27[i]=cap(slam27[i]-dt,0,.68);
   float u=cap((.68-slam27[i])/.32,0,1);
   hinge14[i]=u<1?1.69*u*u*(3-2*u):1.57+.12*cs((.36-slam27[i])*19)*slam27[i]/.36;
  }else{slam27[i]=0;hinge14[i]=cap(hinge14[i]+(t?1:-1)*dt*3.7,0,t&&hinge14[i]>1.1?1.57:1);}

 }
 int i=cabin();if(i<0)return;
 B *state=s.used+i;
 if(occupied(i)&&tap['J']){
  if(s.spare<10){say(L"Чтобы прикрыть выход семьи, оставь им десять патронов.");return;}
  s.spare-=10;*state=(*state&~16)|67;leave23[i]=7;TR.practice[2]+=2;s.oldtown++;s.mag[0]+=2;s.mag[2]=1;s.essence++;BTL.parts+=2;
  sound(4);say(L"Родители. Патроны подошли. Доведу малого до автобуса. Инструменты забирай.");return;
 }
 if(tap['T']&&occupied(i)){
  if(s.kits){
   s.kits--;*state=(*state&~16)|67;leave23[i]=7;s.mag[0]+=2;s.mag[2]=1;
   TR.practice[2]+=2;s.oldtown++;s.essence+=2;BTL.parts+=3;
   say(grateful15(i));
   sound(4);
  }else say(L"Хозяйка. Чистого бинта хватит. Глянь в аптеке, если там ещё что осталось.");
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
