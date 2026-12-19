// Retain the complete outer envelope. Cull shelves, stock and counters hidden
// behind opaque walls at distance. The source stream is mapped read-only.
static B shell15[20][24000*24];
static int count15[20];
static B *outside15(int id,B *p,int *count){
 int h=id<47?id-43:id-71;
 if(*count>24000)return p;
 B *dest=shell15[h];
 if(!count15[h]){
  for(int j=0;j<*count;j+=3){
   int inner=1;
   for(int a=0;a<3;a++){
    float *v=(float*)(p+24*(j+a));
    if(ab(v[0])>5.8||ab(v[1])>4.8||v[2]>2.94||v[2]<.032)inner=0;
   }
   if(inner)continue;
   for(int a=0;a<72;a++)dest[count15[h]*24+a]=p[j*24+a];
   count15[h]+=3;
  }
 }
 *count=count15[h];return dest;
}
