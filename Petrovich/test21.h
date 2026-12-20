static void musicTest21(){
 static B mock[52+12*100*1024];
 mock[0]='K';mock[1]='W';mock[2]='M';mock[3]='1';
 for(int i=0;i<12;i++){
  *(U*)(mock+4+4*i)=100;
  for(int j=0;j<100;j++){
   B *p=mock+52+1024*(i*100+j);p[1]=24;p[5]=12;
  }
 }
 assert(!attach21(mock,sizeof mock-1));assert(attach21(mock,sizeof mock));
 execute(2);direct21();assert(!request21);
 static float out[1024];for(int i=0;i<145;i++)scoreMix21(out,512,.5);
 assert(score21[0].gain==1&&out[1018]>out[1019]&&out[1019]>0);
 departure(4,0);direct21();assert(request21==1&&target21<.6);
 press(13);UTS[0]=(Unit){8,0,101};BTL.ai[0]=(Tactics){HOUND,1,101};direct21();assert(request21==8);BTL.burst=.07;s.hurt=.2;say(L"Тест");direct21();assert(target21==1);
 for(int i=0;i<80;i++)scoreMix21(out,512,.5);
 assert(score21[0].gain>0&&score21[8].gain>0);
 hitguards();gameTime+=4;direct21();assert(request21==1);
 page=2;direct21();assert(request21==1&&target21<.5);
 page=6;direct21();assert(request21==11);
 start20();direct21();assert(request21==10);wave20=4;direct21();assert(request21==8);BTL.burst=.07;s.hurt=.2;say(L"Тест");direct21();assert(target21==1);
 execute(2);ready21=0;
 puts("2.1 music bank, fade, menu, chapter, boss, pause, ending and arena PASS");
}
