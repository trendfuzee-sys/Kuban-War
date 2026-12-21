typedef unsigned int U;typedef unsigned char B;typedef long long L;typedef void* H;typedef unsigned short W;
#define GL(n,...) extern void gl##n(__VA_ARGS__)
GL(DrawElements,U,int,U,H);GL(GetFloatv,U,float*);GL(CopyTexImage2D,U,int,U,int,int,int,int,int);GL(NormalPointer,U,int,H);GL(DepthMask,B);GL(MultMatrixf,const float*);GL(Begin,U);GL(End,void);GL(Color4ub,B,B,B,B);GL(Vertex3f,float,float,float);GL(TexCoord2f,float,float);GL(Enable,U);GL(Disable,U);GL(MatrixMode,U);GL(LoadIdentity,void);GL(Frustum,double,double,double,double,double,double);GL(Ortho,double,double,double,double,double,double);GL(Rotatef,float,float,float,float);GL(Translatef,float,float,float);GL(PushMatrix,void);GL(PopMatrix,void);GL(Clear,U);GL(ClearColor,float,float,float,float);GL(Viewport,int,int,int,int);GL(BlendFunc,U,U);GL(BindTexture,U,U);GL(TexParameteri,U,U,int);GL(TexImage2D,U,int,int,int,int,int,U,U,const void*);GL(PixelStorei,U,int);GL(DrawArrays,U,int,int);GL(Fogfv,U,const float*);GL(Fogf,U,float);GL(Fogi,U,int);GL(EnableClientState,U);GL(DisableClientState,U);GL(VertexPointer,int,U,int,H);GL(ColorPointer,int,U,int,H);GL(TexCoordPointer,int,U,int,H);
#ifdef _WIN32
static B *assets;
#else
extern B assets[];
#endif
#ifdef _WIN32
extern int waveOutOpen(H,U,H,L,L,U),waveOutPrepareHeader(H,H,U),waveOutWrite(H,H,U),waveOutReset(H),waveOutUnprepareHeader(H,H,U),waveOutClose(H);
static struct {H buf;U size,recorded;L user;U flags,loops;L next,res;} wh;
#endif
static int opt[27]={1,5,3,4,0,1,1,0,1,1,2,2,4,1,3,3,3,3,3,3,0,85,48,90,75,68,60};
static const int defaults[27]={1,5,3,4,0,1,1,0,1,1,2,2,4,1,3,3,3,3,3,3,0,85,48,90,75,68,60};
static B *widths[2];
static B *snd[29],*meshes[93],*hd[93]; static int cnt[93],loaded[93],song=-1;
#include "mixer20.h"
#define TEX 3553
#define DEP 2929
#define FOG 2912
static void texture(int id,int width,int h,int fmt,B*p,int mip){
 glBindTexture(TEX,id);glTexParameteri(TEX,10241,mip?9987:9729);glTexParameteri(TEX,10240,9729);
 if(id>=3&&id<=10){glTexParameteri(TEX,10242,33071);glTexParameteri(TEX,10243,33071);}
 for(int j=0;width;width/=2,h/=2,j++){glTexImage2D(TEX,j,fmt,width,h,0,fmt,5121,p);if(!mip)break;p+=width*h*(fmt==6407?3:1);}
}
static void ensure(int i){if(hd[i]&&!loaded[i]){texture(11+i,4096,4096,6407,hd[i],1);loaded[i]=1;}}
#include "camera17.h"
#include "library18.h"
#include "filtering20.h"
static void setupSurface();static void setupGPU30();
static void init(){
 setupSurface();
 B*p=assets;for(int i=0;i<43;i++){cnt[i]=*(U*)p;p+=4;meshes[i]=p;p+=cnt[i]*24;}
 glPixelStorei(3317,1);texture(1,1024,1024,6409,p,1);p+=1398101;texture(2,512,512,6406,p,0);p+=262144;
 for(int i=0;i<9;i++){U n=*(U*)p;p+=4;snd[i]=p;p+=n;}
 for(int j=0;j<6;j++){texture(3+j,256,256,6408,p,0);p+=262144;}
 texture(9,1024,1024,6407,p,0);p+=3145728;texture(10,4096,1024,6406,p,0);p+=4194304;
 p+=35; int ids[]={0,1,2,6,9,26,27,28,29,30,31,42};
 for(int i=0;i<12;i++){hd[ids[i]]=p;p+=67108863;}
 for(int i=9;i<17;i++){U n=*(U*)p;p+=4;snd[i]=p;p+=n;}
 for(int i=43;i<53;i++){cnt[i]=*(U*)p;p+=4;meshes[i]=p;p+=cnt[i]*24;}
 for(int i=0;i<2;i++){widths[i]=p;p+=256;texture(80+i,1024,1024,6406,p,0);p+=1048576;}
 for(int j=0;j<2;j++){texture(82+j,2048,1024,6406,p,0);p+=2097152;}
 for(int j=17;j<29;j++){U size=*(U*)p;p+=4;snd[j]=p;p+=size;}
 for(int i=53;i<75;i++){cnt[i]=*(U*)p;p+=4;meshes[i]=p;p+=cnt[i]*40;}
 for(int i=91;i<=92;i++){cnt[i]=*(U*)p;p+=4;meshes[i]=p;p+=cnt[i]*40;}
 for(int i=75;i<91;i++){cnt[i]=*(U*)p;p+=4;meshes[i]=p;p+=cnt[i]*24;}
 initSound20(init18(init17(p)));setupGPU30();glBlendFunc(770,771);glEnable(3042);
}
float sn(float a){float x;__asm__("fsin":"=t"(x):"0"(a));return x;}
float cs(float a){return sn(a+1.57079633f);}
float angle(float a,float b){float v;__asm__("fpatan":"=t"(v):"0"(a),"u"(b):"st(1)");return v;}
float cap(float a,float l,float r){return a<l?l:a>r?r:a;}
float ab(float a){return a<0?-a:a;}
float dist(float a,float b){return __builtin_sqrtf(a*a+b*b);}
static float gameTime,notice,bob,blast[6],change;static int page,focus,ads,running=1,diff=1,info,hideHUD;
static B key[256],tap[256];
#include "kit.h"
typedef struct {int practice[6];int full,step,stop,wave,read,more[3],notes[24],support,searches;float dial;} Trail24;
enum {PKM25=3,RPG25,KEY25};
typedef struct {int rescued,convoy,live,mask,clip[3],box[3],cut,rank[6],fork[6],pin,thrown,rocket,disaster,ambush;
 float civilianX,civilianY,evac,time,gx,gy,gz,vx,vy,vz,fuse,hold,rx,ry,rz,dx,dy,dz,flight,collapse;} Gear25;
#define G25 s.gear
static int book24,wheel24;
#define TR s.trail
typedef struct {int tag,mode,leader,done,wave;float start,x,y,timer,hold,tx,ty,fuse;} Road18;
typedef struct{float x,y,hp,wait,walk,stun,face;} Unit;
typedef struct{
 float x,y,z,yaw,pitch,vz,hp,pickup19,energy,cool[3],reload,cd,hurt,hit,hold,progress[3],clock,bonus19,flash;
 int chapter,stage,ammo,kills,kits,reloadTried19,found,posts,mag[6],fort,essence,wave,pending,level,aspect,reinforced;
 Unit u[36];int pistol,spare,oldtown;float fall[36];int route,scene;float nx,ny,warm; B used[100];Battle fight;Road18 road;float focus18;Trail24 trail;Gear25 gear;
 struct {int last,drive,gate,hits,enemy;float road,lane,velocity,steer,crash,fin,vault,x,y,endX,endY,slide;B visited[100];int lost;float strain;} run;
 struct {int modal,row,col,answer[5],step,seed,fail,accept,skips,club,radio,delivery,bike,checkpoint,escapes;
 float trip,chase,alert[16],vx[16],vy[16],leg[16],shot[16],impact,clubTime,aidTime;
 } play;
} State;
static State s,empty;static int mReset;
static int pickup25(){
 if(!G25.live)return 0;
 int v=G25.mask;
 if(s.chapter==4)return !(v&32)?1:!(v&1)?2:0;
 if(s.chapter==5&&s.stage==2&&TR.step>=12&&!(v&4))return 3;
 if(s.chapter==6&&!(v&2))return 4;
 if(s.chapter==9&&s.stage==1&&!(v&8))return 5;
 if(s.chapter==10&&!(v&16))return 6;
 return 0;
}
static int level25(int,int);
static int medical25(){return 70+12*level25(2,2);}
static int field24(){return !pickup25()&&TR.full&&TR.step<TR.stop;}
static void leg24(){
 if(!TR.full)return;
 TR.stop=s.chapter==9?12:s.chapter==4&&!s.stage?0:s.chapter==10&&!s.stage&&s.reinforced?8:4*(s.stage+1);
}
#define P27 s.play
#define BTL s.fight
#define UTS s.u
#define ICE (s.chapter==7)
#define CAMP (s.chapter==8)
#define URBAN (s.chapter>=6&&s.chapter<=9)
#define EST 0
float px(int i){return 11+14*i;}float py(int i){return i%2?-4:4;}float ax(int i){return 18+i*20;}float ay(int i){return 0;}
float range(float a,float b){return dist(s.x-a,s.y-b);}
int clearAt(float a,float b,float r){for(int j=0;j<16;j++)if(UTS[j].hp>0&&dist(UTS[j].x-a,UTS[j].y-b)<r)return 0;return 1;}
static const W *caption(int i){return i==1?L"Сохранено":i==2?L"Контрольная точка":i==3?L"Ошибка записи":i==4?L"Сохранение не найдено":L"Прогресс восстановлен";}
static void hint(int i){info=i;notice=2;}
typedef struct{U version,sum;State state;}Save;
static Save file;
static U hash(State *st,U bytes){U h=2166136261u;for(U i=0;i<bytes;i++)h=(h^((B*)st)[i])*16777619;return h;}
#ifdef _WIN32
extern H CreateFileW(const W*,U,U,H,U,U,H);
extern int ReadFile(H,H,U,U*,H),WriteFile(H,H,U,U*,H),CloseHandle(H),MoveFileExW(const W*,const W*,U);
static const W *path(int i){return i?L"KubanQuick07.sav":L"KubanAuto07.sav";}
#else
static Save slots[2];
#endif
static int arena20;
static void save(int i){
 if(arena20)return;
 file.version=13;file.state=s;file.sum=hash(&s,sizeof s);
#ifdef _WIN32
 H f=CreateFileW(L"Kuban07.tmp",0x40000000,0,0,2,128,0);U n=0;if(f==(H)-1){hint(3);return;}
 int ok=WriteFile(f,&file,sizeof file,&n,0);CloseHandle(f);
 if(!ok||n!=sizeof file||!MoveFileExW(L"Kuban07.tmp",path(i),9)){hint(3);return;}
#else
 slots[i]=file;
#endif
 hint(i?1:2);
}
static void arm();static void restore14();static int torch;static void recoverPosition();
static void load(int i){
#ifdef _WIN32
 H f=CreateFileW(path(i),0x80000000u,1,0,3,128,0);U n=0;if(f==(H)-1){hint(4);return;}
 int ok=ReadFile(f,&file,sizeof file,&n,0);CloseHandle(f);if(!ok||n!=(file.version==7?8+__builtin_offsetof(State,fight):file.version==8?8+__builtin_offsetof(State,road):file.version==9?8+__builtin_offsetof(State,trail):file.version==10?8+__builtin_offsetof(State,gear):file.version==11?8+__builtin_offsetof(State,run):file.version==12?8+__builtin_offsetof(State,play):sizeof file)){hint(4);return;}
#else
 file=slots[i];
#endif
 State*p=&file.state;
 if((file.version!=7&&file.version!=8&&file.version!=9&&file.version!=10&&file.version!=11&&file.version!=12&&file.version!=13)||file.sum!=hash(p,file.version==7?__builtin_offsetof(State,fight):file.version==8?__builtin_offsetof(State,road):file.version==9?__builtin_offsetof(State,trail):file.version==10?__builtin_offsetof(State,gear):file.version==11?__builtin_offsetof(State,run):file.version==12?__builtin_offsetof(State,play):sizeof s)||p->chapter<4||p->chapter>11||p->stage<0||p->stage>3||p->scene<0||p->scene>16||p->hp<=0){hint(4);return;}
 arena20=book24=0;s=*p;if(file.version<13){P27=empty.play;if(s.run.drive){s.run.road=0;s.run.gate=0;}}if(file.version<12)s.run=empty.run;if(file.version<=9){TR=empty.trail;TR.full=1;TR.step=TR.stop=s.chapter==9&&s.stage?12:s.stage*4;}if(file.version<11){
  G25=empty.gear;G25.live=TR.full;
  if(G25.live)G25.mask=33|(s.chapter>4||s.stage==2?4:0)|(s.chapter>6||s.route&1?2:0)|(s.chapter>=10?8:0)|(s.chapter>10?16:0);
  G25.clip[0]=50;G25.box[0]=30;G25.clip[1]=1;G25.box[1]=2;s.road=empty.road;
 }if(file.version<=8){s.road=empty.road;s.focus18=0;}if(file.version==7){BTL=empty.fight;arm();}change=0;restore14();recoverPosition();mReset=1;diff=s.level;page=s.scene?(s.stage==3?6:5):1;hint(5);
}
static int solid(float,float),clearLine(float,float);
#ifndef _WIN32
#include <stdio.h>
#endif
#include "terrain.h"
#include "maplogic.h"
#include "journey.h"
#include "open.h"
#include "trail24.h"
#include "story25.h"
#include "motion.h"
#include "action26.h"
#include "lens14.h"
#include "ui_control.h"
#include "ambience.h"
#include "director21.h"
#include "aid23.h"
#include "book24.h"
#include "tasks27.h"
static void settle32(float dt){
 for(int i=0;i<16;i++){
  Unit *f=UTS+i;
  if(f->hp>0){s.fall[i]=0;continue;}
  if(!f->x&&!f->y)continue;
  s.fall[i]+=dt;
  if(s.fall[i]>1.35)continue;
  int n=1+(int)(dt*90);float h=dt/n;
  for(int j=0;j<n;j++){
   float vx=P27.vx[i],vy=P27.vy[i];
   if(vx*vx+vy*vy<.002)break;
   float x=f->x+vx*h,y=f->y+vy*h,z=altitude(f->x,f->y);
   if(solid(x,f->y)||altitude(x,f->y)>z+.25)vx*=-.18;else f->x=x;
   if(solid(f->x,y)||altitude(f->x,y)>z+.25)vy*=-.18;else f->y=y;
   float friction=1/(1+h*(s.fall[i]<.39?2.75:s.chapter==7?4.7:9.2));
   P27.vx[i]=vx*friction;P27.vy[i]=vy*friction;
  }
 }
}
static void update(float dt){
 gameTime+=dt;notice-=dt;
 int before=sel,oldpage=page;
 parX=blend(parX,cap((mx-640)/640.f,-1,1),5,dt);parY=blend(parY,cap((my-360)/360.f,-1,1),5,dt);
 if(mReset){ride34.mode=0;clearBrass();for(int k=0;k<36;k++)spots29[k].chapter=0;for(int i=0;i<100;i++){hinge14[i]=s.used[i]&1;slam27[i]=0;leave23[i]=0;}resetView();kick=sideKick=heat=shove=0;}
 if(page==1&&G25.cut){sceneStep25(dt);return;}
 if(page==1&&P27.modal){input27(dt);return;}
 if(page==1&&!s.run.drive&&bookInput24(dt))return;
 if(uiInput(dt)){
  if(oldpage!=1&&(tap[1]||tap[13]||tap[27]))sound(18);
  else if(oldpage!=1&&before!=sel)sound(17);
  return;
 }
 plan();roster32();if(s.run.drive){drive26(dt);return;}if(key[9])return;if(!TR.full&&key['I']){workshop();return;}
 if(tap['L'])torch=!torch;
 if(tap[116])save(1);
 G25.collapse=cap(G25.collapse-dt,0,4);change-=dt;s.clock+=dt;s.cd-=dt;s.hurt-=dt;s.hit-=dt;s.cool[0]-=dt;
 settle32(dt);
 if(actions26(dt)){step33(dt);return;}
 districtRules26(dt);
 if(!G25.pin&&change<=0){
  if(tap['F']){
   int g=s.run.last-1;
   if(g>=0&&g<6&&g!=BTL.gun&&unlocked(g))selectGun(g);else cycleWeapon();
   if(change>0)change=switchLength33=.14;
  }else if(arena20||field24()||(!puzzle()&&(s.chapter!=8||s.stage))||range(goal().x,goal().y)>3.1){
   static const int slot[]={5,0,2,1,3,4};
   for(int i=0;i<6;i++)if(tap[49+i]&&slot[i]!=BTL.gun)selectGun(slot[i]);
  }
 }
 if(!arena20&&!below22())household(dt);
 float fromX=s.x,fromY=s.y;locomotion(dt);
 paceX20=(s.x-fromX)/dt;paceY20=(s.y-fromY)/dt;
 if(tap['H']&&s.hp<130&&s.kits){TR.practice[2]++;s.kits--;s.hp=cap(s.hp+medical25(),0,130);sound(4);}
 weapons(dt);
 survival(dt);step33(dt);if(G25.live&&page==1&&!pickup25())evacuate25(dt);if(pickup25())return;help23(dt);if(!arena20&&!below22())passenger15(dt);
}
static int ox,oy;
#include "surface.h"
#include "render.h"
#include "film25.h"
#include "road26.h"
#include "ui_draw.h"
#include "pane14.h"
static void draw(int w,int h){
 int vw=w,vh=h;if(w*9>h*16)vw=h*16/9;else vh=w*9/16;
 ox=(w-vw)/2;oy=(h-vh)/2;glViewport(ox,oy,vw,vh);
 if(mReset){ride34.mode=0;clearBrass();for(int k=0;k<36;k++)spots29[k].chapter=0;for(int i=0;i<100;i++){hinge14[i]=s.used[i]&1;slam27[i]=0;leave23[i]=0;}resetView();kick=sideKick=heat=shove=0;}
 syncUI();filtering20();streamFrame30();direct21();
 if(s.run.drive&&page==1)driveView26(vw,vh);else if(G25.cut&&page==1)film25(vw,vh);else if(dawn23()||film19()){float x=s.x,y=s.y,z=s.z,a=s.yaw,b=s.pitch,t=s.clock;if(dawn23())morningCamera23();else shot19();world(vw,vh);s.x=x;s.y=y;s.z=z;s.yaw=a;s.pitch=b;s.clock=t;}else world(vw,vh);
 if(opt[3]!=4)rect(0,0,1280,720,opt[3]>4?0xfff4dd:0,ab(opt[3]-4)*15);
 panelPass(vw,vh);
}
#ifdef _WIN32
typedef struct {int x,y;} Pt;
typedef struct {U style;L (*proc)(H,U,L,L);int c1,c2;H instance,icon,cursor,bg;const W *menu,*name;} Class;
extern H GetModuleHandleW(H),CreateWindowExW(U,const W*,const W*,U,int,int,int,int,H,H,H,H),GetDC(H),wglCreateContext(H),GetForegroundWindow(void),LoadCursorW(H,H);
extern void Sleep(U),ExitProcess(U);
extern int GetSystemMetrics(int),RegisterClassW(Class*),ChoosePixelFormat(H,H),SetPixelFormat(H,int,H),wglMakeCurrent(H,H),SwapBuffers(H),PeekMessageW(H,H,U,U,U),TranslateMessage(H),GetCursorPos(Pt*),ClientToScreen(H,Pt*),SetCursorPos(int,int),ShowCursor(int),GetClientRect(H,H),QueryPerformanceCounter(L*),QueryPerformanceFrequency(L*),MessageBoxW(H,const W*,const W*,U),SetProcessDPIAware(void);
extern short GetAsyncKeyState(int);
extern L DefWindowProcW(H,U,L,L),DispatchMessageW(H);
static L proc(H wnd,U msg,L a,L b){if(msg==522&&book24)wheel24=(short)(a>>16)>0?-1:1;if(msg==16||msg==2){running=0;return 0;}return DefWindowProcW(wnd,msg,a,b);}
static void fail(void){MessageBoxW(0,L"Не удалось открыть окно OpenGL. Проверьте драйвер видеокарты.",L"Kuban War",16);ExitProcess(1);}
extern int SetWindowLongW(H,int,int),SetWindowPos(H,H,int,int,int,int,U);
#include "resources28.h"
void start(void){
 openPack28();
 SetProcessDPIAware();H inst=GetModuleHandleW(0);
 Class wc={32,proc,0,0,inst,0,LoadCursorW(0,(H)32512),0,0,L"KubanNative"};
 if(!RegisterClassW(&wc))fail();
 int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1),w=sw>1930?1920:sw-60;if(w*9/16>sh-112)w=(sh-112)*16/9;int h=w*9/16;
 H win=CreateWindowExW(0,wc.name,L"Кубань: Война  |  Без номера 3.4",0x10ca0000,(sw-w)/2,(sh-h)/2-12,w+16,h+39,0,0,inst,0);
 if(!win)fail();
 H dc=GetDC(win);B fmt[40]={40,0,1,0,37,0,0,0,0,32,[23]=24};int id=ChoosePixelFormat(dc,fmt);
 if(!id||!SetPixelFormat(dc,id,fmt)||!wglMakeCurrent(dc,wglCreateContext(dc)))fail();
 init();prefs(0);openMusic21();int full=0,ww=w,hh=h;L now,last,freq,msg[8];QueryPerformanceFrequency(&freq);QueryPerformanceCounter(&last);
 while(running){
 while(PeekMessageW(msg,0,0,0,1)){TranslateMessage(msg);DispatchMessageW(msg);}
 if(!running)break;
 QueryPerformanceCounter(&now);float dt=cap((double)(now-last)/freq,.0001,.06);last=now;
 if(full!=opt[4]){
  full=opt[4];SetWindowLongW(win,-16,full?0x90000000:0x10ca0000);
  SetWindowPos(win,0,full?0:(sw-ww)/2,full?0:(sh-hh)/2-12,full?sw:ww+16,full?sh:hh+39,0x24);
 }
 int r[4];GetClientRect(win,r);w=r[2];h=r[3];
 if(GetForegroundWindow()!=win||!w||!h){if(focus){ShowCursor(1);focus=0;}if(page==1)page=2;Sleep(60);continue;}
 for(int j=0;j<256;j++){B down=GetAsyncKeyState(j)<0;tap[j]=down&&!key[j];key[j]=down;}
 Pt center={w/2,h/2},m;ClientToScreen(win,&center);GetCursorPos(&m);
 int vw=w,vh=h;if(w*9>h*16)vw=h*16/9;else vh=w*9/16;
 int newx=(m.x-center.x)*1280/(vw?vw:1)+640,newy=(m.y-center.y)*720/(vh?vh:1)+360;
 mapPointer(&newx,&newy);moved=mx!=newx||my!=newy;mx=newx;my=newy;
 if(page==1&&!P27.modal&&!s.run.drive&&!book24&&!TR.read&&!G25.cut){if(focus&&!key[9]&&!key[73]){float rate=(key[2]?.0011f:.0021f)*(.25f+.15f*opt[1]);s.yaw-=(m.x-center.x)*rate;s.pitch=cap(s.pitch-(m.y-center.y)*rate*(opt[7]?-1:1),-1.23,1.23);}
 else if(!focus){ShowCursor(0);focus=1;}SetCursorPos(center.x,center.y);}
 else if(focus){ShowCursor(1);focus=0;}
 update(dt);if(cacheJob)buildCache();stream();draw(w,h);SwapBuffers(dc);Sleep(2);
 }
 if(cacheOut)finishCache(0);if(focus)ShowCursor(1);ExitProcess(0);
}
#else
#include "test.h"
#endif
