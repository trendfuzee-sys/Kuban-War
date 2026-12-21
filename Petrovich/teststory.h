static void shootSeals(){
 if(!seals())return;
 float yaw=s.yaw,pitch=s.pitch;
 for(int i=0;i<3;i++){s.pitch=angle(range(runeX(i),runeY(i)),altitude(runeX(i),runeY(i))-altitude(s.x,s.y));s.yaw=angle(runeX(i)-s.x,runeY(i)-s.y);shoot();}
 assert(!seals());s.pitch=pitch;s.yaw=yaw;
}
static void storyTest(int route,int snaps){
 page=0;prevPage=-1;syncUI();sel=1;press(13);if(sub==3){press(40);press(13);}
 for(int i=0;i<8;i++){
  assert(page==5&&s.scene==2*i+1&&s.chapter==i+4);
  if(snaps&&i==0)frame("intro.ppm");
  press(i==1?(route&1?'1':'2'):i==6?(route&2?'1':'2'):13);
  assert(page==1);
  if(snaps&&i==0)frame("danil.ppm");
  for(int j=0;j<24&&page==1;j++){
   hitguards();Goal g=goal();s.x=g.x;s.y=g.y;for(int u=0;u<4;u++){update(.016);hitguards();}
   if(pickup25()){press(69);assert(G25.cut);press(32);assert(!G25.cut);
    if(s.run.drive){key['W']=1;for(int z=0;z<40000&&s.run.drive;z++)update(.016);key['W']=0;assert(page==5&&!s.run.drive&&P27.trip>479&&P27.trip<620);}
    continue;}
   if(field24()){
    int old=TR.step;
    if(job24()==2&&!P27.accept){press(69);assert(P27.modal==5);press(route==2?'2':'1');if(TR.step!=old)continue;}
    for(int z=0;z<6;z++){hitguards();update(.016);}hitguards();press(69);
    if(P27.modal==1){
     int r=(sheet27()+10-2*tab27())%5;
     for(int k=0;k<tab27();k++)press(39);
     for(int k=0;k<r;k++)press(40);
     press(13);
    }else if(P27.modal==2){
     for(int row=0;row<4;row++){
      int t=row;while(t<4&&P27.answer[t]!=(P27.seed+3*row)%4)t++;assert(t<4);
      while(t>row){while(P27.row!=t)press(40);press(37);t--;}
     }
     press(13);
    }else if(P27.modal==10){
     int goal=P27.answer[0],sol=0;
     for(;sol<65536;sol++){int b=0;for(int i=0;i<16;i++)if(sol&(1<<i))b^=pressMask29(i);if(b==goal)break;}
     assert(sol<65536);
     for(int i=0;i<16&&P27.modal;i++)if(sol&(1<<i)){
      while(P27.row!=i/4)press(40);while(P27.col!=i%4)press(39);press(13);
     }
    }else if(P27.modal==11){
     int sum=0;for(int j=0;j<4;j++)sum+=checksum29(j);
     for(int j=0;j<4;j++){for(int k=1;k<sum/3-checksum29(j);k++)press(38);press(39);}press(13);
    }else if(P27.modal==3){
     int a[3];for(int j=0;j<3;j++)a[j]=channel27(j)-1-P27.answer[j]+7;
     int x=(4*(a[0]-2*a[2]+4*a[1]+28))%7,y=(a[1]-2*x+14)%7,z=(a[2]-2*y+14)%7;
     int rot[]={x,y,z};
     for(int k=0;k<3;k++){for(int j=0;j<rot[k];j++)press(39);press(40);}
     press(13);
    }else if(P27.modal==4){
     int v[]={2,0,3,1};for(int k=0;k<4;k++){while(P27.row!=v[k])press(40);press(13);}
    }
    assert(!P27.modal);if(TR.read)press(49+route%2);
    assert(TR.step>old&&TR.step<=TR.stop);continue;
   }
   if((s.chapter==5&&!s.stage)||(s.chapter==8&&s.stage==1&&!P27.bike)||(s.chapter==9&&s.stage==2&&!P27.radio)){
    press(69);assert(P27.modal);press(s.chapter==8?'2':'1');
    if(s.chapter==5){for(int q=0;q<340&&!s.stage;q++){hitguards();update(.016);}continue;}
   }
   if(s.chapter==8&&!s.stage){press(route%2?'1':'2');continue;}
   if(receiver14()){for(int q=0;q<125&&s.progress[0]<frequency14();q++)press(39);press('E');assert(s.mag[3]);}
   if(winch14()){for(int q=0;q<400&&winch14();q++){if(ab(needle14()-target19())<width19()*.68)press('E');else update(.016);}assert(!winch14());}
   shootSeals();if(puzzle()){
    int seq=puzzle()==1?213:puzzle()==2?132:321;
    press(48+seq/100);press(48+seq/10%10);press(48+seq%10);assert(s.pending==3);
   }
   key['E']=1;
   int t=s.stage;
   for(int a=0;a<1400&&page==1&&s.stage==t&&!field24();a++){if(a%10==0)hitguards();update(.016);}
   key['E']=0;
  }
  assert(page==5&&s.scene==2*i+2);press(13);
 }
 assert(page==6&&s.route==route&&people()==8+(route&1)*3+(route&2));
 press(13);assert(page==0);
}
