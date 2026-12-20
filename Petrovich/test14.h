static void regression14(){
 assert(glassProgram&&!flatUI);
 int x=52,y=48;mapPointer(&x,&y);assert(x<52&&y<48);
 for(int i=0;i<4;i++){x=(i&1)*1280;y=(i>>1)*720;mapPointer(&x,&y);assert(x==(i&1)*1280&&y==(i>>1)*720);}
 x=640;y=360;mapPointer(&x,&y);assert(x==640&&y==360);
 press(113);assert(flatUI);x=52;y=48;mapPointer(&x,&y);assert(x==52&&y==48);press(113);
 page=0;s=empty;syncUI();x=96;y=447;mapPointer(&x,&y);clickAt(x,y);assert(sub==1);
 x=1051;y=164;mapPointer(&x,&y);int old=opt[1];clickAt(x,y);assert(opt[1]==old+1);press(27);
 departure(4,0);press(13);update(.016);elapsed+=1;age=1;notice=0;
 key[9]=1;draw(1280,720);elapsed+=1;frame("stanitsa.ppm");key[9]=0;draw(1280,720);elapsed+=1;
 assert(!water(-96,ponura(-96))&&!water(48,ponura(48))&&!water(192,ponura(192))&&water(10,ponura(10)));
 s.x=48;s.y=ponura(48)+13;s.yaw=-1.52;s.pitch=-.11;frame("bridge.ppm");
 Lot l=lots[14];s.x=l.x;s.y=l.y-2*l.f;s.yaw=angle(-2.37,3.27*l.f);s.pitch=-.1;s.used[14]=1;
 update(.016);frame("house14.ppm");assert(occupied(14));press('B');press('Y');assert(darkCabin()&&s.used[14]&16);
 press('T');assert(s.mag[0]==2&&people()==10&&!occupied(14));save(1);s=empty;load(1);assert(s.mag[0]==2&&s.mag[2]&&(s.used[14]&17)==1);
 nextFight();assert(people()==10);press('1');update(.016);assert(locked());
 int n=threats();for(int i=0;i<100;i++){s.x=i*.12;update(.016);}assert(threats()==n);
 departure(6,0);press(13);s.stage=2;plan();Goal g=goal();s.x=g.x;s.y=g.y;
 for(int u=0;u<4;u++){update(.016);hitguards();}until=0;notice=0;
 for(int i=0;i<36;i++)press(39);
 frame("radio14.ppm");assert(receiver14());press('E');assert(receiver14());
 for(int i=0;i<10;i++)press(39);
 press('E');assert(!receiver14());
 departure(4,0);press(13);s.stage=1;plan();g=goal();s.x=g.x;s.y=g.y;
 for(int u=0;u<4;u++){update(.016);hitguards();}
 key['E']=1;for(int j=0;j<130&&s.stage==1;j++)update(.016);key['E']=0;
 assert(s.stage==2&&BTL.gun==BUCK);save(1);s=empty;load(1);assert(BTL.gun==BUCK&&!unlocked(RIFLE));
 puts("1.4 lens, mouse, bridges, shelter, rescue, patrols, receiver PASS");
}
