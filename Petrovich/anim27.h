// Vertex cache interpolation uses the same frame pair in the light and camera passes.
static void gaitPose33(int id,float phase,float kneel,int period,float stride){
 static float posed[125000][8];
 Model18 *a=lib18+id;B *original[16];int n=0,k=(int)phase%period;
 float t=phase-(int)phase;
 for(int j=0;j<a->count;j++){
  int count=actorCount20[id][j];
  original[j]=a->mesh[j].v;
  if(n+count>125000)continue;
  float *p=(float*)original[j]+8*count*k,*q=(float*)original[j]+8*count*((k+1)%period);
  float *base=(float*)original[j];
  a->mesh[j].v=(B*)(posed+n);
  for(int m=0;m<count;m++,p+=8,q+=8){
   float *v=posed[n++];
   for(int l=0;l<6;l++)v[l]=p[l]+(q[l]-p[l])*t;
   if(stride<.999f)for(int l=0;l<6;l++)v[l]=base[8*m+l]+stride*(v[l]-base[8*m+l]);
   v[6]=p[6];v[7]=p[7];
   if(kneel>0){
    float z=v[2],left=cap(.5+v[1]*9,0,1),hip=ease(z/.91),knee=ease(z/.42)*(1-ease((z-.42)/.51));
    v[0]+=kneel*(.42*knee-.12*hip+.22*left*ease(z/.9));
    v[2]-=kneel*(.44*hip+.18*knee*(1-left));
   }
  }
 }
 asset18(id);for(int j=0;j<a->count;j++)a->mesh[j].v=original[j];
}

static void poseSmooth30(int id,float phase,float kneel,int period){gaitPose33(id,phase,kneel,period,1);}
static void actorPose27(int id,float phase,float kneel){poseSmooth30(id,phase,kneel,24);}
