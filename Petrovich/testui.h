static void clickAt(int x,int y){mx=x;my=y;moved=1;press(1);moved=0;}
static void testUI(){
 clickAt(120,450);assert(sub==1);frame("settings.ppm");
 clickAt(1010,165);assert(opt[1]==6);opt[1]=0;prefs(0);assert(opt[1]==6);
 for(int j=0;j<10;j++){sel=j;int v=opt[j];press(39);assert(opt[j]!=v);press(37);assert(opt[j]==v);}
 sel=11;press(13);assert(advanced);frame("advanced.ppm");sel=10;press(13);assert(opt[1]==5);press(27);assert(!sub&&sel==3);
 press(40);press(13);assert(sub==2);frame("keys.ppm");press(27);
 press(27);assert(sub==3);frame("confirm.ppm");press(13);assert(!sub&&running);
 clickAt(150,340);assert(page==5);clickAt(300,630);assert(page==1);
 press(27);assert(page==2);frame("pause.ppm");press(40);press(13);assert(quick);
 press(27);assert(page==1);departure(5,0);frame("choice.ppm");clickAt(125,645);assert(page==1&&s.stage==2);
 page=3;frame("death.ppm");press(13);assert(page==1);
 page=0;s=empty;syncUI();assert(available);clickAt(146,339);assert(sub==3);press(27);assert(page==0&&!sub);
}
