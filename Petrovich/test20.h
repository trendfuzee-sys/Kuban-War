static int energy20(short *p,int n){int a=0;for(int j=0;j<n;j++)a+=ab(p[j]);return a;}
static void test20(){
 page=0;s=empty;arena20=0;syncUI();sub=0;age=1;hideHUD=0;notice=0;
 clickAt(130,449);assert(sub==1);press(9);press(9);assert(advanced==2);
 clickAt(742,168);assert(opt[MASTER20]==50);opt[MASTER20]=0;prefs(0);assert(opt[MASTER20]==50);
 mx=542;my=237;key[1]=1;press(1);mx=782;update(.016);key[1]=0;update(.016);
 assert(opt[MUSIC20]==60&&drag20<0);
 press(48);frame("audio20.ppm");press(27);
 short out[2048];
 for(int i=0;i<24;i++){assert(field20[i].count>1000);voices20[i].clip.count=0;}
 play(-1);sound(0);sound(19);sound(7);int live=0;
 for(int i=0;i<24;i++)live+=!!voices20[i].clip.count;
 assert(live==3);opt[MASTER20]=0;renderSound(out,1024);assert(!energy20(out,2048));
 opt[MASTER20]=85;renderSound(out,1024);assert(energy20(out,2048)>10000);
 for(int j=22;j<=26;j++){
  for(int k=22;k<=26;k++)opt[k]=k==j?100:0;
  play(8);sound(0);sound(19);sound(17);renderSound(out,1024);assert(energy20(out,2048)>500);
 }
 for(int j=21;j<=26;j++)opt[j]=defaults[j];
 U autoSum=slots[0].sum,quickSum=slots[1].sum;
 opt[0]=1;press(117);assert(page==1&&arena20&&BTL.gun==RIFLE&&s.hp==130);
 plan();assert(!solid(s.x,s.y));press(116);
 for(int j=0;j<10;j++){
  for(int t=0;t<310&&wave20<=j;t++)update(.016);
  assert(wave20==j+1&&threats()>=6&&threats()<=16);
  int b=0;
  for(int k=0;k<16;k++)if(UTS[k].hp>0&&chief19(BTL.ai[k].role)){b++;s.yaw=angle(UTS[k].x-s.x,UTS[k].y-s.y);}
  assert(b==1);
  if(!j){until=0;s.pitch=-.09;for(int t=0;t<45;t++)update(.016);frame("arena20.ppm");}
  for(int k=0;k<16;k++)if(UTS[k].hp>0)strike(k,9999,0);
  assert(fury20>0);update(.016);
  if(threats()){hitguards();update(.016);}
 }
 s.hp=0;update(.016);assert(page==3);syncUI();sel=0;press(13);assert(arena20&&s.hp==130&&!wave20);
 assert(autoSum==slots[0].sum&&quickSum==slots[1].sum);execute(2);assert(!arena20);
 puts("2.0 mixer, six sliders, 10 arena waves, five bosses, retry and save isolation PASS");
}
