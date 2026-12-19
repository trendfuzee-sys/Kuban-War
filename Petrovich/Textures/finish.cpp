// Kuban 0.6: periodic material wear. g++ -O3 -std=c++17 -fopenmp finish.cpp -o finish; OMP_NUM_THREADS=3 ./finish
// Output per material: RGB8 scanlines from 4096 to 1, each next level box filtered.
#include <cstdint>
#include <string>
#include <cmath>
#include <vector>
#include <random>
#include <cstdio>
#include <algorithm>
using namespace std;
constexpr int N=4096, M=N-1;
using B=uint8_t;
static int names[]={0,1,2,6,9,26,27,28,29,30,31,42};
static inline unsigned mixhash(unsigned x){
 x^=x>>16; x*=0x7feb352d; x^=x>>15; x*=0x846ca68b; x^=x>>16; return x;
}
static inline float noise(unsigned x) {return (mixhash(x)>>8)*(1.f/8388608)-1.f;}
float curve(float x){return x*x*(3-2*x);}
float linear(float x,float y,float a){return x+(y-x)*a;}
static inline int indexOf(int x,int y){return (x&M)+N*(y&M);}
struct Wear {
 int id; unsigned seed; mt19937 mt;
 vector<float> base,mark;
 Wear(int n):id(n),seed(651239+45187*n),mt(seed),base(N*N),mark(N*N){}
 float rnd(){return (mt()>>8)*(1.f/16777216);}
 // Sample a rectangular toroidal grid of smooth random values.
 void layer(int sx,int sy,float scale){
  unsigned key=mt();
  int nx=N/sx,ny=N/sy;
  vector<float> top(nx+1);
  for(int y=0;y<N;y++){
   int u=y/sy;float v=curve(float(y%sy)/sy);
   for(int a=0;a<nx;a++) top[a]=scale*linear(noise(key+a+N*u),noise(key+a+N*((u+1)%ny)),v);
   top[nx]=top[0];
   for(int a=0;a<nx;a++){
    float left=top[a],right=top[a+1];
    for(int x=0;x<sx;x++)base[y*N+a*sx+x]+=linear(left,right,curve(float(x)/sx));
   }
  }
 }
 void dot(float x,float y,float r,float strength){
  int w=int(r+1),ix=int(x),iy=int(y);
  float q=1/(r*r);
  for(int j=iy-w;j<=iy+w;j++)for(int i=ix-w;i<=ix+w;i++){
   float k=((i-x)*(i-x)+(j-y)*(j-y))*q;
   if(k<1){
    auto &m=mark[indexOf(i,j)];
    float f=strength*(1-k);
    m=strength>0?max(m,f):min(m,f);
   }
  }
 }
 void score(float x,float y,float a,int len,float width,float depth,float wobble,int branch){
  for(int l=0;l<len;l++){
   float r=width*(.72f+.5f*rnd())*(.5f+.5f*(len-l)/len);
   if(wobble>.08f)dot(x,y,r*3.4f,depth*.14f);
   dot(x+1.6f*r,y+r,r,depth*-.3f);
   dot(x,y,r,depth);
   if(branch && rnd()<.003f)score(x,y,a+(rnd()<.5f?-1.f:1.f),len/4,width*.65f,depth*.7f,wobble,branch-1);
   a+=wobble*(rnd()-.5f);x+=cosf(a);y+=sinf(a);
  }
 }
 void generate(){
  float broad=8,mid=10,grit=11,grain=12,stain=8;
  int pocks=55000,gouges=150;float width=2,spread=.14f,depth=-68;
  switch(id){
   case 0: // Settled dust and small flaked paint pits
    layer(8,128,3.8);layer(64,512,3.5);pocks=85000;break;
   case 1: // Fine snow and windblown frost
    broad=5;mid=5;grain=14;stain=2;layer(128,8,7);layer(32,4,3);
    depth=-43;pocks=43000;gouges=420;spread=.106;break;
   case 2: // Baked clay, coarse fabric
    layer(4,64,5);layer(128,4,3);mid=14;stain=12;spread=.41;break;
   case 6: // Rain streaks, concrete and voids
    layer(16,256,7);layer(4,128,5);pocks=135000;stain=6;gouges=57;spread=.37;break;
   case 9: // Machining on blued steel
    layer(256,2,7);layer(64,1,5);broad=4;mid=5;grit=4;grain=5;
    pocks=11000;gouges=950;spread=.007;width=1.6;depth=-54;stain=2;break;
   case 26: // Broken asphalt with dark fissures and loose aggregate
    pocks=410000;gouges=117;spread=.46;width=4.8;depth=-135;
    layer(2,2,31);layer(4,4,23);grain=25;stain=10;break;
   case 27: // Broken stucco, dirty water trails
    layer(32,512,10);layer(8,256,7);layer(2,128,3.6);width=3.1;depth=-107;gouges=105;spread=.52;mid=13;stain=15;break;
   case 28: // Smoke and rust
    layer(32,256,11);layer(8,64,7);mid=15;stain=24;pocks=170000;gouges=640;width=2.3;spread=.032;break;
   case 29: // Scratches in nitrided steel
    layer(1,64,4);layer(2,256,4);layer(8,16,2);broad=4;mid=5;grit=4;grain=7;
    pocks=17000;gouges=1250;width=1.35;spread=.025;depth=-49;stain=2;break;
   case 30: // Roadside grime on enamel
    layer(16,512,5);layer(4,128,6);layer(32,4,3);mid=6;gouges=330;spread=.062;stain=13;break;
   case 31: // Salt scuffs on painted hull
    layer(512,32,9);layer(128,4,7);stain=3;pocks=33000;gouges=630;spread=.014;depth=-52;break;
   case 42: // Dried mud on field vehicle
    layer(128,256,9);layer(8,32,7);mid=12;pocks=157000;gouges=264;spread=.043;stain=17;break;
  }
  layer(512,512,broad);layer(256,256,broad*.65f);
  layer(64,64,mid);layer(16,16,mid*.8f);layer(4,4,grit);
  for(int i=0;i<pocks;i++){
   float x=N*rnd(),y=N*rnd(),r=1+3.1f*rnd()*rnd();
   if(id==28||id==42||id==26)r*=1.33f;
   dot(x,y+1,r*1.22f,12+13*rnd());
   dot(x,y,r,-10-rnd()*53);
  }
  for(int i=0;i<gouges;i++){
   float a=6.283185f*rnd();if((id==9||id==31)&&i%3)a=.12f*rnd();
   float l=(id==26||id==27?1200:310)*(.08f+rnd()*rnd());
   score(N*rnd(),N*rnd(),a,(int)l,width*(.58f+.73f*rnd()),depth,spread,spread>.2f?2:0);
  }
  vector<B> pix(N*N*3);
  double sum=0;
  auto byte=[](float c){return B(min(255.f,max(15.f,c+.5f)));};
  for(int i=0;i<N*N;i++){
   float f=base[i],v=mark[i],s=noise(i+seed);
   float dark=max(0.f,-.053f*f-.023f*v+.23f*s-.44f);
   float y=233+f+v+s*grain;
   float b=stain*dark;
   B *p=pix.data()+3*i;
   p[0]=byte(y+b*.21f);p[1]=byte(y-b*.47f);p[2]=byte(y-b*.83f);
   sum+=p[1];
  }
  auto path=to_string(id)+".bin";FILE *file=fopen((path+".new").c_str(),"wb");
  for(int n=N;n;n>>=1){
   if(fwrite(pix.data(),3,n*n,file)!=size_t(n*n))abort();
   for(int y=0;y<n/2;y++)for(int x=0;x<n/2;x++)for(int k=0;k<3;k++){
    int j=3*(y*2*n+2*x)+k;
    pix[(y*(n/2)+x)*3+k]=(pix[j]+pix[j+3]+pix[j+3*n]+pix[j+3*n+3]+2)/4;
   }
  }
  if(ftell(file)!=67108863||fclose(file)!=0)abort();
  rename((path+".new").c_str(),path.c_str());
  printf("mesh %d, G mean %.2f\n",id,sum/(N*N));fflush(stdout);
 }
};
int main(){
 #pragma omp parallel for schedule(dynamic)
 for(int i=0;i<12;i++)Wear(names[i]).generate();
}
