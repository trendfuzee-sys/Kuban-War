static void activity14(float d){
 if(!locked()&&d<=3.1&&(receiver14()||winch14())){
  int radio=receiver14();float center=radio?frequency14():target19(),delta=radio?.059:width19();
  float needle=radio?s.progress[0]:needle14();
  plate(336,378,608,117,0x243330,249);
  title(362,395,17,AMBER,radio?L"ПОЛЕВАЯ РАЦИЯ":L"ЛЕБЁДКА   /   НАТЯЖЕНИЕ ТРОСА");
  if(!radio){figure(825,394,18,PAPER,s.mag[5]);title(852,395,17,PALE,L"/ 3");}
  rect(364,423,548,25,INK,255);
  rect(364+548*(center-delta),423,1096*delta,25,0x497e62,255);
  if(radio)rect(364+548*(center-.015),423,16,25,AMBER,255);
  for(int j=0;j<=54;j++)rect(368+j*10,424,1,j%5?7:13,0xecc78d,188);
  rect(363+548*needle,420,3,31,PAPER,255);
  body(362,461,16,PAPER,radio?L"Стрелки влево и вправо    /    E    Поймать сигнал":L"Нажимайте E, когда стрелка в зелёной зоне");
 }
 int i=cabin();
 if(i>=0){
  plate(315,171,650,occupied(i)?96:58,0x18272a,220);
  body(340,190,16,PAPER,s.used[i]&16?L"B    Снять засов           Y    Свет           E    Осмотреть дом":L"B    Запереться           Y    Свет           E    Осмотреть дом");
  if(occupied(i))body(340,226,16,AMBER,L"Семья     T   Отдать аптечку      J   Оставить 10 патронов");
 }
}
