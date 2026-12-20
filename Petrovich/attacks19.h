// The charge follows a fixed destination. Substeps prevent crossing closed doors.
static int rushing19(Unit *f,Tactics *a,float dt){
 if(a->role!=HOUND||a->blind<=0)return 0;
 float budget=dt*(BTL.panic?20:15);
 while(budget>0){
  float x=a->tx-f->x,y=a->ty-f->y,d=dist(x,y),step=cap(budget,0,.18);
  if(range(f->x,f->y)<1.5){wound(26);break;}
  if(d<.24)break;
  float u=f->x+x*step/d,v=f->y+y*step/d;
  if(solid(u,v))break;
  f->x=u;f->y=v;f->walk+=step*4;budget-=step;
  if(budget<=0)return 1;
 }
 a->blind=0;f->stun=.62;f->wait=BTL.panic?.58:1.2;return 1;
}
static void phase19(Unit *f,int r){
 BTL.panic=1;
 if(r==CAPTAIN){pack(3,f->x,f->y,1,DIVER);say(L"Данил. Он стучит по борту. Слышишь? Из воды лезут ещё трое!");}
 if(r==HOUND)say(L"Данил. Разозлил ты Борза. Дай ему врезаться в стену!");
 if(r==SCOPE){pack(2,f->x,f->y,1,SPRINTER);say(L"Данил. У Линзы двое на подхвате. Они уже бегут к тебе!");}
 if(r==MORTAR)say(L"Петрович. Вилку взял, зараза. Надо рвать вперёд!");
 if(r==BELL){pack(2,f->x,f->y,1,DIVER);say(L"Богдан. На второй звон из подвала пойдут с гранатами!");}
}
static void impact19(Unit *f,Tactics *a,float miss){
 int r=a->role;
 if(r==HOUND){a->blind=1;return;}
 if(r==BELL&&threats()<6)pack(BTL.panic?2:1,f->x,f->y,1,SPRINTER);
 float w=flank19(r);
 if(miss<radius19(r)||(w&&(range(a->tx+w,a->ty)<2.45||range(a->tx-w,a->ty)<2.45)))
  wound(r==SCOPE?17:r==BELL?23:32);
 if(r==SCOPE)sound(0);
 else{sound(7);BTL.bx=a->tx;BTL.by=a->ty;BTL.blastTime=.36;}
 f->wait=(r==SCOPE?.92:r==BELL?4.2:r==MORTAR?2.1:1.55)*(BTL.panic?.52:1);
}
