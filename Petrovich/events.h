static int puzzle(){
 if(s.chapter==4&&s.stage==2)return 1;
 if(s.chapter==6&&s.stage==1)return 2;
 if(s.chapter==9&&s.stage==1)return 3;
 return 0;
}
static float pulse19(){return .5+.47*sn(s.clock*(2.1+.36*puzzle()));}
static float mark19(){return puzzle()==1?.68:puzzle()==2?.37:.56;}
static float band19(){return .17-.015*s.level;}
static const W *instruction(){
 if(s.chapter==8&&!s.stage)return s.kits?L"1   Отдать аптечку    /    2   Найти объезд":L"2    Пройти по объездной дороге";
 if(!puzzle())return 0;
 if(s.pending==3)return L"E в зелёной зоне или удерживайте E";
 if(puzzle()==1)return L"Клеммы и зажигание     2   1   3";
 if(puzzle()==2)return L"Передачи тягача     1   3   2";
 return L"Рубильники генератора     3   2   1";
}
static void say(const W *);
static int special(float d){
 if(d>3.1)return 0;
 if(s.chapter==8&&!s.stage){
  if(tap['1']&&s.kits){s.kits--;s.posts=1;stopover(1);say(L"Сборщик забрал аптечку. Открыл короткий путь к одеялам.");}
  else if(tap['2']){s.posts=2;stopover(1);say(L"Данил ждёт на дальней дороге. Аптечка осталась у тебя.");}
  return 1;
 }
 if(puzzle()&&s.pending==3&&tap['E']&&s.hold<=0){
  if(ab(pulse19()-mark19())<band19()){
   s.hold=5;BTL.parts+=2;sound(4);say(L"С первого оборота! Две детали в запас.");
  }else{sound(17);say(L"Поймай момент или держи E для ручного запуска.");}
 }
 if(puzzle()&&s.pending<3){
  int digit=tap['1']?1:tap['2']?2:tap['3']?3:0;
  if(digit){
   int code=puzzle()==1?213:puzzle()==2?132:321;
   int expected=code/(s.pending==0?100:s.pending==1?10:1)%10;
   if(digit==expected){s.pending++;sound(17);if(s.pending==3)say(L"Есть контакт. Лови зелёную зону!");}
   else{s.pending=0;sound(3);say(L"Не тот порядок. Начни с первой цифры.");}
  }
  return 1;
 }
 return 0;
}
