static void pathCard23(int i,int x){
 static const W *name[]={L"СТРЕЛОК",L"МЕХАНИК",L"СПАСАТЕЛЬ"};
 static const W *effects[][4]={
 {L"Отдача ниже на 26%",L"Разброс очереди ниже на 38%",L"Броня гасит меньше урона",L"В голову — 1,1 с концентрации"},
 {L"Вместимость магазина выше",L"Перезарядка быстрее на 21%",L"Точный тайминг даёт 2,3 с фокуса",L"Рывок готов вдвое быстрее"},
 {L"Входящий урон ниже на 12%",L"Удар ключом сильнее на 13",L"Ещё 5 здоровья за ближний бой",L"9 здоровья за серию из трёх"}};
 int rank=BTL.up[i],active=s.aspect==i+1,locked=barred23(i);
 plate(x,278,298,210,active?0x29453e:0x233136,255);
 rect(x,278,298,3,active?GREEN:ready23(i)?AMBER:0x546061,255);
 figure(x+15,291,20,AMBER,i+1);title(x+43,292,19,active?GREEN:PAPER,name[i]);
 for(int j=0;j<4;j++){
  U col=j<rank?GREEN:j==rank&&!locked?AMBER:0x91a19e;
  rect(x+15,329+j*25,6,6,col,255);body(x+31,322+j*25,14,col,effects[i][j]);
 }
 if(rank==4||locked)title(x+15,451,14,active?GREEN:PALE,locked?L"ВЫБРАН ДРУГОЙ ПУТЬ":L"ПУТЬ ОСВОЕН");
 else{
  if(rank==2)title(x+15,426,12,AMBER,L"ЗАКРЕПИТЬ СПЕЦИАЛИЗАЦИЮ");
  body(x+15,453,14,PALE,L"Детали");figure(x+83,451,17,BTL.parts>=price23(i)?PAPER:RED,price23(i));
  if(stock23(i)){body(x+133,453,14,PALE,L"Материалы");figure(x+250,451,17,s.essence>=stock23(i)?PAPER:RED,stock23(i));}
 }
}
