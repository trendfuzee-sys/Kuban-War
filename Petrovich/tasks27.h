static int tab27(){return (P27.seed*3+1)%4;}
static int sheet27(){return (P27.seed*7+3)%5;}
static int channel27(int row){return 1+((P27.seed*3+row*2+row*row)%7);}
static void input27(float dt){
 int kind=P27.modal,ok=tap[13]||tap['E'],h=(tap[39]||tap['D'])-(tap[37]||tap['A']),v=(tap[40]||tap['S'])-(tap[38]||tap['W']);
 blockFire=1;
 if(tap[27]){P27.modal=0;return;}
 if(kind>=5&&kind<=9){
  int yes=tap['1']||ok,no=tap['2'];
  if(!yes&&!no)return;
  P27.modal=0;
  if(kind==5){
   if(no){
    P27.skips++;TR.step+=TR.step%4?3:1;TR.wave=0;TR.dial=0;BTL.tag=-1;G25.ambush=0;
    say(L"Петрович. Прости. У меня полный автобус, я за них отвечаю.");save(0);
   }else{P27.accept=1;sound(4);say(L"Петрович. Давай за стену. Выйдешь, когда позову.");}
  }else if(kind==6){
   if(yes){P27.club=1;P27.clubTime=0;say(L"Вера. Миш, держи брата за капюшон. Бежим на счёт три. Раз...");}
   else{s.reinforced=0;stopover(2);}
  }else if(kind==7){
   P27.bike=1;
   if(yes)startRide27(2);else say(L"Фельдшер. Ладно. Пойду через огороды, там короче.");
  }else if(kind==8){
   P27.radio=1;if(yes){TR.support++;say(L"Богдан. Снизу ответили стуком. Запишу место для спасателей.");}
   save(0);
  }else{
   if(yes){G25.rescued++;s.kits++;BTL.parts+=3;TR.practice[2]++;sound(4);}
   G25.evac=0;
  }
  return;
 }
 if(h||v||ok)change29=gameTime;
 if(h||v){P27.fail=0;sound(17);}
 if(kind==10){
  P27.col=(P27.col+h+4)%4;
  if(tap['R']){P27.answer[0]=grid29(P27.seed);P27.step=0;return;}
  if(ok){P27.answer[0]^=pressMask29(4*P27.row+P27.col);P27.step++;
   queue20(field20[39+(P27.step&1)],UI20,1.3,.32,0);
   if(P27.answer[0])return;}
 }
 if(kind==11){
  P27.col=(P27.col+h+4)%4;
  int *d=P27.answer+P27.col;*d=1+(*d+8-v)%9;v=0;
 }
 int n=kind==1?5:kind==3?3:4;
 P27.row=(P27.row+v+n)%n;
 int r=P27.row;
 if(kind==1)P27.col=(P27.col+h+4)%4;
 if(kind==2&&h){
  int b=(r+h+4)%4,t=P27.answer[r];P27.answer[r]=P27.answer[b];P27.answer[b]=t;
 }
 if(kind==3&&h){
  P27.answer[r]=(P27.answer[r]+h+7)%7;
  int next=(r+1)%3;P27.answer[next]=(P27.answer[next]+2*h+7)%7;
 }
 if(!ok)return;
 int pass=1;
 if(kind==11)for(int j=0;j<4;j++)if(P27.answer[j]!=digit29(j))pass=0;
 if(kind==1)pass=P27.col==tab27()&&(r+2*P27.col)%5==sheet27();
 if(kind==2)for(int j=0;j<4;j++)if(P27.answer[j]!=(P27.seed+3*j)%4)pass=0;
 if(kind==3)for(int j=0;j<3;j++)if(P27.answer[j]+1!=channel27(j))pass=0;
 if(kind==4){
  static const int order[]={2,0,3,1};
  if(r!=order[P27.step]){P27.step=0;pass=0;}
  else if(++P27.step<4){P27.fail=0;sound(2);return;}
 }
 if(!pass){queue20(field20[41],UI20,1.2,.36,0);P27.fail=1;sound(17);return;}
 P27.modal=0;queue20(field20[kind==1||kind==11?36:37],ENV20,.87,.82,0);
 if(!job24()){TR.practice[4]++;s.essence++;TR.searches++;}
 if(job24()==1)s.essence++;
 if(job24()==3||TR.step%4==1)TR.read=1;else complete24(0);
}
