enum {MASTER20=21,MUSIC20,BATTLE20,ENV20,MOVE20,UI20,OPTIONS20};
typedef struct {short *pcm;int count;} Sample20;
typedef struct {Sample20 clip;int bus;float pos,step,left,right;} Voice20;
static Sample20 field20[31];
static Voice20 voices20[24];
static int voice20,variant20;
#include "music21.h"
static double cursor20;
static float tail20[4096];static int tap20;
static void initSound20(B *p){
 for(int i=0;i<31;i++){
  int n=*(U*)p;p+=4;
  field20[i]=(Sample20){(short*)p,n};p+=2*n;
 }
}
static void queue20(Sample20 clip,int bus,float speed,float gain,float pan){
 if(!clip.count||(!opt[6]&&bus!=UI20))return;
 int slot=voice20;
 for(int k=0;k<24;k++)if(!voices20[(voice20+k)%24].clip.count){slot=(voice20+k)%24;break;}
 voices20[slot]=(Voice20){clip,bus,0,speed,gain*(1-pan),gain*(1+pan)};
 voice20=(slot+1)%24;
}
static void sound(int i){
 int bus=i==17||i==18?UI20:i>=19&&i<=24?MOVE20:i==27?ENV20:BATTLE20;
 if(i>=19&&i<=24){
  queue20(field20[(i<21?18:i<23?9:21)+variant20++%3],MOVE20,.88,.48,0);return;
 }
 if(i==7){queue20(field20[3],BATTLE20,.94,1,0);return;}
 int sample=i==0||i==1?25:i==2?5+variant20++%2:i==17?26:i==18?27:i==4?28:i==27?30:29;
 float speed=i==1?.74:i==0?1.08+.018*(variant20++%4):i==28?.78:1;
 queue20(field20[sample],bus,speed,bus==UI20?.37:i==4?.44:i==0?.58:.74,0);
}
static void play(int i){if(song!=i){song=i;cursor20=0;}}
static void mix20(short *pcm,int count){
 float level[OPTIONS20];
 for(int i=MASTER20;i<OPTIONS20;i++)level[i]=opt[i]*.01f;
 if(!opt[6])level[BATTLE20]=level[ENV20]=level[MOVE20]=0;
 for(int begin=0;begin<count;begin+=512){
  int n=count-begin;if(n>512)n=512;
  short *p=pcm+begin*2;
  static float sum[1024];
  for(int j=0;j<n*2;j++)sum[j]=p[j]*level[ENV20];
  if(ready21){if(opt[5])scoreMix21(sum,n,level[MUSIC20]);}
  else if(song>=8&&song<=16&&opt[5]){
   B *wav=snd[song];short *m=(short*)(wav+44);
   int len=*(U*)(wav+40)/4;double inc=*(U*)(wav+24)/48000.;
   for(int j=0;j<n;j++){
    int k=(int)cursor20*2;
    sum[j*2]+=m[k]*level[MUSIC20];sum[j*2+1]+=m[k+1]*level[MUSIC20];
    cursor20+=inc;if(cursor20>=len)cursor20-=len;
   }
  }
  for(int i=0;i<24;i++){
   Voice20 *v=voices20+i;
   if(!v->clip.count)continue;
   for(int j=0;j<n;j++){
    int k=(int)v->pos;
    if(k>=v->clip.count){v->clip.count=0;break;}
    float a=v->clip.pcm[k],b=k+1<v->clip.count?v->clip.pcm[k+1]:0;
    float val=(a+(b-a)*(v->pos-k))*level[v->bus];
    sum[j*2]+=val*v->left;sum[j*2+1]+=val*v->right;
    if(v->bus==BATTLE20){
     tail20[(tap20+j+3011)&4095]+=val*.14f;
     tail20[(tap20+j+3781)&4095]+=val*.07f;
    }
    v->pos+=v->step;
   }
  }
  for(int j=0;j<n;j++){
   float echo=level[BATTLE20]>0?tail20[tap20]:0;
   sum[j*2]+=echo;sum[j*2+1]+=echo*.85;
   tail20[tap20]=0;tap20=(tap20+1)&4095;
  }
  for(int j=0;j<2*n;j++){
   float x=sum[j]*level[MASTER20],a=x<0?-x:x;
   if(a>23500){a=23500+9000*(a-23500)/(a-14500);x=x<0?-a:a;}
   p[j]=(short)x;
  }
 }
}
