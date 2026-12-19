static int puzzle(){
 if(s.chapter==4&&s.stage==2)return 1;
 if(s.chapter==6&&s.stage==1)return 2;
 if(s.chapter==9&&s.stage==1)return 3;
 return 0;
}
static const W *instruction(){
 if(s.chapter==8&&!s.stage)return s.kits?L"1   Отдать аптечку    /    2   Найти объезд":L"2    Пройти по объездной дороге";
 if(!puzzle())return 0;
 if(s.pending==3)return L"Готово. Удерживайте E";
 if(puzzle()==1)return L"Клеммы и зажигание     2   1   3";
 if(puzzle()==2)return L"Передачи тягача     1   3   2";
 return L"Рубильники генератора     3   2   1";
}
static void say(const W *);
static int special(float d){
 if(d>3.1)return 0;
 if(s.chapter==8&&!s.stage){
  if(tap['1']&&s.kits){s.kits--;s.posts=1;stopover(1);say(L"Сборщик забрал аптечку. Открыл короткий путь к одеялам.");}
  else if(tap['2']){s.posts=2;stopover(1);say(L"Нина ждёт на дальней дороге. Аптечка осталась у тебя.");}
  return 1;
 }
 if(puzzle()&&s.pending<3){
  int digit=tap['1']?1:tap['2']?2:tap['3']?3:0;
  if(digit){
   int code=puzzle()==1?213:puzzle()==2?132:321;
   int expected=code/(s.pending==0?100:s.pending==1?10:1)%10;
   if(digit==expected){s.pending++;sound(17);if(s.pending==3)say(L"Есть контакт! Теперь удерживайте E.");}
   else{s.pending=0;sound(3);say(L"Не тот порядок. Начни с первой цифры.");}
  }
  return 1;
 }
 return 0;
}
