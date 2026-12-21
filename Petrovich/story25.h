// Pickups interrupt the district itinerary until their own scene has finished.
static Goal storyGoal25(){
 plan();int id=pickup25();Lot l=lots[3];
 if(id==1)return (Goal){l.x-.7*l.c+11.1*l.t,l.y-.7*l.t-11.1*l.c,L"Достать гаечный ключ из навоза",L"КЛЮЧ"};
 if(id==2){
  int index=danil26;
  l=lots[index];return (Goal){entryX(l,8),entryY(l,8),L"Раскопать тайник во дворе казака Данила",L"КЛАД"};
 }
 if(id==3)return (Goal){9,2,L"Забрать у деда ружьё перед посадкой",L"ДЕД"};
 if(id==4)return (Goal){-14,0,L"Забрать автомат погибшего полицейского",L"ПАТРУЛЬ"};
 if(id==5)return (Goal){111,axis22(111),L"Снять пулемёт с застрявшей БМП",L"БМП"};
 return (Goal){18,0,L"Проверить пост Кровчинского у берега",L"КОРДОН"};
}
static void begin25(){
 Goal g=storyGoal25();Lot h=lots[3];s.x=entryX(h,7);s.y=entryY(h,7);
 s.yaw=angle(g.x-s.x,g.y-s.y);s.pitch=-.22;
}
static float length25(int id){return id==6?12.4:id==2?7.2:id==5?6.2:id==3?6.6:id==4?5.8:3.75;}
static void startRide27(int);
static void sceneStep25(float dt){
 int id=G25.cut;float t=G25.time;G25.time+=dt;
 if(id==3&&t<3.32&&G25.time>=3.32)sound(4);
 if(id==4&&t<2.8&&G25.time>=2.8)sound(2);
 if(id==5&&t<4.64&&G25.time>=4.64)sound(4);
 if(id==2)for(int j=0;j<4;j++){float at=1.1+.94*j;if(t<at&&G25.time>=at)queue20(field20[5+j%2],ENV20,.68,.85,0);}
 if(id==6){
  if(t<2.1&&G25.time>=2.1)sound(1);
  if(t<2.69&&G25.time>=2.69)sound(7);
  if(t<2.96&&G25.time>=2.96)queue20(field20[32],ENV20,.71,1,0);
  if(t<4.26&&G25.time>=4.26)queue20(field20[1],ENV20,1.4,.74,0);
  if(t<5.55&&G25.time>=5.55)queue20(field20[6],BATTLE20,.47,1,0);
 }
 if(!tap[32]&&G25.time<length25(id))return;
 int guns[]={0,5,0,2,1,3,4};int gun=guns[id];
 G25.mask|=1<<gun;G25.cut=0;G25.time=0;BTL.tag=-1;
 if(id==2){BTL.clip[0]=12;BTL.box[0]=18;}
 if(id==5)torch=1;
 if(id==3){startRide27(1);queue20(field20[38],ENV20,.82,.8,0);}
 selectGun(gun);s.pickup19=1.28;change=0;blockFire=1;sound(4);
 say(id==1?L"Данил. Заходи ко мне во двор. Под рыхлой землёй лежит железный ящик.":id==2?L"Данил. Батя из Чечни привёз. Перед смертью показал, где искать. Сбереги патроны, Петрович.":id==3?L"Дед. Ружьё за спинку. Водилу ранило. За руль, Петрович!":id==4?L"Данил. Жетон с собой возьми. Родные должны знать.":id==5?L"Петрович. Лента на месте. Освещай спуск, я первый.":L"Данил. Это люди Эстона! Они лезут из воды!");
 save(0);
}
static void pressure25(Goal g,float d){
 if(!G25.live||job24()==2||job24()==3||printer27()||(!job24()&&chapterNote24()%2==0))return;

 if(TR.wave||G25.evac||TR.step%3!=1||s.chapter>=10)return;
 Lot l=site24();float x=entryX(l,7),y=entryY(l,7);
 if(range(x,y)<10||range(x,y)>57||solid(x,y)||clearLine(x,y))return;
 G25.civilianX=x;G25.civilianY=y;G25.evac=1;
 say(L"Данил. Связной у ворот. Если пойдёшь через двор, забери его.");
}
static void ballistic25(float dt){
 Gear25 *a=&G25;float c=cs(s.yaw),v=sn(s.yaw),z=altitude(s.x,s.y)+s.z;
 if(tap['G']&&BTL.grenades&&!a->pin&&!a->thrown&&s.reload<=0&&BTL.gun!=KEY25&&!pickup25()){
  a->pin=1;a->hold=0;sound(2);
 }
 if(a->pin){
  a->hold+=dt;
  if(a->pin==1&&a->hold>=.34){a->pin=2;BTL.grenades--;a->fuse=3.65;sound(4);}
  if(a->pin==2){
   a->fuse-=dt;
   if(!key['G']||a->fuse<=0){
    float speed=key[2]?7:15;
    a->pin=0;a->thrown=1;a->gx=s.x;a->gy=s.y;a->gz=z-.16;
    a->vx=speed*c*cs(s.pitch);a->vy=speed*v*cs(s.pitch);a->vz=2.25+speed*sn(s.pitch);
    a->hold=0;s.cool[1]=2;
   }
  }
 }
 int steps=1+(int)(dt*180);float h=dt/steps;
 for(int k=0;k<steps;k++){
  if(a->thrown){
   a->fuse-=h;a->vz-=9.81*h;
   float x=a->gx+a->vx*h,y=a->gy+a->vy*h;
   if(solid(x,a->gy)){a->vx*=-.39;a->vy*=.84;}else a->gx=x;
   if(solid(a->gx,y)){a->vy*=-.39;a->vx*=.84;}else a->gy=y;
   a->gz+=a->vz*h;float floor=altitude(a->gx,a->gy)+.068;
   if(a->gz<floor){
    if(a->vz< -2)queue20(field20[6],BATTLE20,1.3,.46,0);
    float dx=(altitude(a->gx+.08,a->gy)-altitude(a->gx-.08,a->gy))*6.25;
    float dy=(altitude(a->gx,a->gy+.08)-altitude(a->gx,a->gy-.08))*6.25;
    float vn=(a->vz-a->vx*dx-a->vy*dy)/(1+dx*dx+dy*dy);
    int hard=vn< -1.05;float k=vn<0?-vn*(hard?1.38:1):0;
    float drag=hard?.81:1/(1+h*(s.chapter==7?1.7:4.7));
    a->gz=floor;a->vx=(a->vx-k*dx)*drag;a->vy=(a->vy-k*dy)*drag;a->vz+=k;
    if(!hard&&a->vx*a->vx+a->vy*a->vy<.008&&dx*dx+dy*dy<.006)a->vx=a->vy=a->vz=0;
   }
   if(a->fuse<=0){a->thrown=0;blast18(a->gx,a->gy,12+2*level25(1,2));}
  }
  if(a->rocket){
   float ds=h*47;a->flight+=ds;
   float x=a->rx+a->dx*ds,y=a->ry+a->dy*ds;
   a->rz+=a->dz*ds;
   int hit=solid(x,y)||a->rz<altitude(x,y)||a->flight>155;
   for(int j=0;j<16;j++)if(UTS[j].hp>0&&dist(UTS[j].x-x,UTS[j].y-y)<.65&&ab(a->rz-altitude(x,y)-1)<1.1)hit=1;
   if(hit){a->rocket=0;blast18(a->rx,a->ry,25);}else{a->rx=x;a->ry=y;}
  }
 }
}
static void evacuate25(float dt){
 Gear25 *a=&G25;
 if(!a->evac)return;
 float x=a->civilianX,y=a->civilianY,d=range(x,y);
 if(d>58||below22()){a->evac=0;return;}
 if(d<3&&tap[84])ask27(9);
}
