// Rank tracks within each scene pool by sampled signal level and transient energy.
// Decode short, independent KWM blocks once. Never disturb the playback cursor.
static float energy32[TRACKS21];
static void scan32(int count){
 for(int i=0;i<count;i++){
  Track21 *t=score21+i;
  float rms=0,attack=0;
  for(int j=1;j<=16;j++){
   unpack21(t,(t->frames/FRAMES21)*j/17);
   for(int k=4;k<FRAMES21*2;k+=8){
    float a=t->block[k]/32768.f,b=t->block[k-4]/32768.f;
    rms+=a*a;attack+=(a-b)*(a-b);
   }
  }
  energy32[i]=rms+2.7*attack;
 }
}
static int choose32(int a,int b,int c,int intense){
 int v=intense?(energy32[a]>energy32[b]?a:b):(energy32[a]<energy32[b]?a:b);
 return (intense?energy32[v]>energy32[c]:energy32[v]<energy32[c])?v:c;
}
