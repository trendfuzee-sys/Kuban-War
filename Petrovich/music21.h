// KWM1: little-endian counts of 1024-byte stereo IMA WAV blocks at 48 kHz.
// Each block starts with independent predictors so playback can resume mid-song.
enum {TRACKS21=30, FRAMES21=1017};
typedef struct {
 const B *data;U frames,pos,cache;
 float gain;
 short block[FRAMES21*2];
} Track21;
static Track21 score21[TRACKS21];
static int expanded29,extended26,ready21,request21;
static float volume21,target21=1;
static void scan32(int);
static int attach21(const B *data,U size){
 ready21=0;
 if(size<52||data[0]!='K'||data[1]!='W'||data[2]!='M'||(data[3]!='1'&&data[3]!='2'&&data[3]!='3'))return 0;
 expanded29=data[3]=='3';extended26=expanded29||data[3]=='2';
 U offset=expanded29?124:extended26?96:52;
 if(size<offset)return 0;
 for(int i=0;i<(expanded29?30:extended26?23:12);i++){
  U n=*(const U*)(data+4+i*4);
  if(n<100||n>30000||n>(size-offset)/1024)return 0;
  Track21 *t=score21+i;
  t->data=data+offset;t->frames=n*FRAMES21;t->pos=0;t->gain=0;t->cache=~0u;
  offset+=n*1024;
 }
 ready21=offset==size;if(ready21)scan32(expanded29?30:extended26?23:12);return ready21;
}
static void unpack21(Track21 *t,U block){
 static const int step[]={
  7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,
  130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,
  1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,
  5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,
  24623,27086,29794,32767};
 static const int change[]={-1,-1,-1,-1,2,4,6,8};
 const B *p=t->data+block*1024;
 for(int ch=0;ch<2;ch++){
  const B *b=p+4*ch;int x=(short)(b[0]+256*b[1]),idx=b[2]>88?88:b[2];
  t->block[ch]=x;
  for(int j=0;j<1016;j++){
   int code=(b[8+(j/8)*8+(j%8)/2]>>(4*(j%2)))&15;
   int delta=((2*(code&7)+1)*step[idx])>>3;
   x+=(code&8)?-delta:delta;
   idx+=change[code&7];idx=idx<0?0:idx>88?88:idx;
   x=x< -32768?-32768:x>32767?32767:x;
   t->block[2*j+2+ch]=x;
  }
 }
 t->cache=block;
}
#include "mood32.h"
static void scoreMix21(float *out,int n,float level){
 float start=volume21;
 volume21+=(target21-volume21)*n/(6000.f+n);
 for(int i=0;i<(expanded29?30:extended26?23:12);i++){
  Track21 *t=score21+i;int playing=i==request21;
  if(!playing&&t->gain<=0)continue;
  for(int j=0;j<n;j++){
   t->gain+=(playing?1.f:-1.f)/67200.f;
   if(t->gain<=0){t->gain=0;break;}
   if(t->gain>1)t->gain=1;
   U frame=t->pos++,block=frame/FRAMES21,k=2*(frame%FRAMES21);
   if(block!=t->cache)unpack21(t,block);
   U edge=frame<t->frames-frame?frame:t->frames-frame;
   float fade=edge<12000?edge/12000.f:1;
   float g=fade*level*t->gain*(start+(volume21-start)*j/n);
   out[2*j]+=g*t->block[k];out[2*j+1]+=g*t->block[k+1];
   if(t->pos==t->frames)t->pos=0;
  }
 }
}
