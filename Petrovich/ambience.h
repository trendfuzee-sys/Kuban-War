static const float fires[5][3]={{9.08,6.20,1.04},{13.58,-6.13,.91},{39.4,6.1,.91},{60.13,-6.23,1.04},{87.42,6.23,.91}};
// Spatial bed and recorded sources feed the same 48 kHz stereo output.
static U rand09=823573u;
static float hiss(){rand09=1664525u*rand09+1013904223u;return (int)(rand09>>8)*(1.f/8388608)-1;}
static void renderSound(short *pcm,int count){
 static float bass,air,flame,pressure,noise,inhale,room,panL,panR,ph,wind;
 float left=0,right=0,wall=below22()?1:page?m.inside:0;
 if(page&&!below22()&&s.chapter>=4)for(int i=0;i<100;i++)if(amenity(i)==1){
  float x=yardX(i)-s.x,y=yardY(i)-s.y,d=dist(x,y);
  if(d<17){float a=(sn(s.yaw)*x-cs(s.yaw)*y)/(d+1),level=cap(1-d/17,0,1);
   left+=level*(1-a);right+=level*(1+a);}
 }
 if(page&&!below22()&&(URBAN||s.chapter==5)){
  for(int j=0;j<(URBAN?5:1);j++){
   float x=(URBAN?fires[j][0]:28)-s.x,y=(URBAN?fires[j][1]:-6)-s.y,d=dist(x,y);
   float pan=(sn(s.yaw)*x-cs(s.yaw)*y)/(d+1),level=cap(1-d/20,0,1);
   left+=level*(1-pan);right+=level*(1+pan);
  }
 }
 left=cap(left,0,1.35);right=cap(right,0,1.35);
 if(!page){left=.43;right=.34;}
 static int pos[3];static float streamL,streamR;
 float dy=s.chapter==4?ponura(s.x)-s.y:channelY()-s.y;
 float side=-cs(s.yaw)*dy/(ab(dy)+1),waterGain=page?cap(1-ab(dy)/26,0,1)*.52:0;
 for(int j=0;j<count;j++){
  float flow[3];
  for(int k=0;k<3;k++){
   flow[k]=field20[k].pcm[pos[k]++];
   if(pos[k]>=field20[k].count)pos[k]=0;
  }
  streamL+=.0002*(waterGain*(1-side*.65)-streamL);
  streamR+=.0002*(waterGain*(1+side*.65)-streamR);
  float r=hiss(),l=hiss();bass+=.008*(r-bass);air+=.11*(l-air);flame+=.19*(r-flame);
  ph+=.000048f;if(ph>6.283185f)ph-=6.283185f;
  wind+=.001*(sn(ph)-wind);noise+=.0003*((page?rain:.12)-noise);
  room+=.00025*(wall-room);panL+=.00045*(left-panL);panR+=.00045*(right-panR);
  pressure+=.00034*((page==1?m.exhaust:0)-pressure);
  inhale+=.00045*((page?ab(sn(m.breathe)):0)-inhale);
  float out=1-.78*room;
  float bed=(4100+1700*wind)*bass*out+pressure*inhale*inhale*air*5300;
  float fire=(flow[2]*.73+flame*810+(r>.992?5400:0))*out;
  float drops=noise*out*1120;
  pcm[2*j]=cap(bed+panL*fire+drops*l+out*streamL*flow[0],-32000,32000);
  pcm[2*j+1]=cap(bed+panR*fire+drops*r+out*streamR*flow[1],-32000,32000);
 }
 mix20(pcm,count);
}
#ifdef _WIN32
static void stream(){
 static H channel;static short blocks[4][2048];static __typeof__(wh) headers[4];
 static struct {W format,channels;U rate,bytes;W align,bits,extra;} fmt={1,2,48000,192000,4,16,0};
 static int failed,next;
 if(failed)return;
 if(!channel&&waveOutOpen(&channel,~0u,&fmt,0,0,0)){failed=1;return;}
 for(int j=0;j<4;j++){
  __typeof__(wh)*h=headers+next;
  if((*(volatile U*)&h->flags)&16)break;
  if(!(h->flags&2)){h->buf=blocks[next];h->size=sizeof blocks[0];if(waveOutPrepareHeader(channel,h,sizeof wh)){failed=1;break;}}
  renderSound(blocks[next],1024);
  if(waveOutWrite(channel,h,sizeof wh)){failed=1;break;}
  next=(next+1)%4;
 }
}
#endif
