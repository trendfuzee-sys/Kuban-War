// mag[0] stores evacuees. mag[1] counts stripped houses, mag[2] is a
// neighbourhood warning. mag[3..5] track the receiver and winch.
static int receiver14(){return (s.chapter==6||s.chapter==9)&&s.stage==2&&!s.mag[3];}
static float frequency14(){return s.chapter==6?(s.route&1?.56:.36):(s.mag[1]?.82:.71);}
static int winch14(){return s.chapter==11&&s.stage==1&&s.mag[5]<3;}
static float target19(){return s.mag[5]==0?.32:s.mag[5]==1?.74:.46;}
static float width19(){return G25.live?.115-.013*s.mag[5]-.006*s.level:.175-.018*s.mag[5]-.009*s.level;}
static float needle14(){return .5+.47*sn(s.clock*(2.45+.39*s.mag[5])+(G25.live?.46*sn(s.clock*3.67):0));}
static int trial14(float d,float dt){
 if(d>3.1)return 0;
 if(receiver14()){
  if(key[37]||key[39]||tap[37]||tap[39]){
   int direction=(key[39]||tap[39])-(key[37]||tap[37]);
   s.progress[0]=cap(s.progress[0]+direction*dt*.5,0,1);
  }
  if(tap['E']){
   float error=ab(s.progress[0]-frequency14());
   if(error<.059){
    if(error<.015){BTL.parts++;s.focus18=2.2;}
    s.mag[3]=1;sound(4);
    say(s.chapter==6?L"Араб. Слышу! Студентов ведём через двор. Подгони автобус.":L"Богдан. Не спускайся за нами. Если услышишь гудок — уезжай!");
   }else{sound(17);say(L"Данил. Помехи. Веди стрелку к зелёной полосе.");}
  }
  return 1;
 }
 if(winch14()){
  if(tap['E']){
   if(ab(needle14()-target19())<width19()){s.mag[5]++;sound(2);if(s.mag[5]==3)say(L"Данил. Трос натянулся. Держи привод, я проеду!");}
   else{if(s.mag[5])s.mag[5]--;sound(3);s.cool[1]=3;say(L"Сорвалось! Жми E, пока стрелка в зелёной зоне.");}
  }
  return 1;
 }
 return 0;
}
