// Stereo environment channel, independent of PlaySound and the music loop.
static U rand09=823573u;
static float hiss(){rand09=1664525u*rand09+1013904223u;return (int)(rand09>>8)*(1.f/8388608)-1;}
static void renderSound(short *pcm,int count){
 static float bass,air,flame,pressure,noise,inhale,room,panL,panR,ph,wind;
 float left=0,right=0,wall=page?m.inside:0;
 if(page&&s.chapter>=4)for(int i=0;i<100;i++)if(amenity(i)==1){
  float x=yardX(i)-s.x,y=yardY(i)-s.y,d=dist(x,y);
  if(d<17){float a=(sn(s.yaw)*x-cs(s.yaw)*y)/(d+1),level=cap(1-d/17,0,1);
   left+=level*(1-a);right+=level*(1+a);}
 }
 if(!page){left=.43;right=.34;}
 for(int j=0;j<count;j++){
  float r=hiss(),l=hiss();bass+=.008*(r-bass);air+=.11*(l-air);flame+=.19*(r-flame);
  ph+=.000096f;if(ph>6.283185f)ph-=6.283185f;
  wind+=.001*(sn(ph)-wind);noise+=.0003*((page?rain:.12)-noise);
  room+=.00025*(wall-room);panL+=.00045*(left-panL);panR+=.00045*(right-panR);
  pressure+=.00034*((page==1?m.exhaust:0)-pressure);
  inhale+=.00045*((page?ab(sn(m.breathe)):0)-inhale);
  float out=1-.78*room;
  float bed=(4100+1700*wind)*bass*out+pressure*inhale*inhale*air*5300;
  float fire=(flame*2450+(r>.992?5400:0))*out;
  float drops=noise*out*1120;
  pcm[2*j]=cap(bed+panL*fire+drops*l,-32000,32000);
  pcm[2*j+1]=cap(bed+panR*fire+drops*r,-32000,32000);
 }
}
#ifdef _WIN32
static void stream(){
 static H channel;static short blocks[5][2048];static __typeof__(wh) headers[5];
 static struct {W format,channels;U rate,bytes;W align,bits,extra;} fmt={1,2,24000,96000,4,16,0};
 static int failed,next;
 if(failed)return;
 if(!opt[6]){
  if(channel){waveOutReset(channel);for(int j=0;j<5;j++){waveOutUnprepareHeader(channel,&headers[j],sizeof wh);headers[j].flags=0;}waveOutClose(channel);channel=0;}return;
 }
 if(!channel&&waveOutOpen(&channel,~0u,&fmt,0,0,0)){failed=1;return;}
 for(int j=0;j<5;j++){
  __typeof__(wh)*h=headers+next;
  if((*(volatile U*)&h->flags)&16)break;
  if(!(h->flags&2)){h->buf=blocks[next];h->size=sizeof blocks[0];if(waveOutPrepareHeader(channel,h,sizeof wh)){failed=1;break;}}
  renderSound(blocks[next],1024);
  if(waveOutWrite(channel,h,sizeof wh)){failed=1;break;}
  next=(next+1)%5;
 }
}
#endif
