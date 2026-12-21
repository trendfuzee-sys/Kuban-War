// One cross section per 8 m module. Each joint shares both floor and centreline.
static int below22(){return s.chapter==9&&s.stage>=1;}
static float joint22(int i){
 static const int offsets[]={0,0,0,3,7,10,10,7,3,0,0,0,0,0,0,0,0,-3,-7,-9,-8,-4,0,0,0};
 return offsets[(int)cap(i,0,24)];
}
static float axis22(float x){
 float u=cap((x-80)/8,0,24);int i=u;
 return joint22(i)+(joint22(i+1)-joint22(i))*(u-i);
}
static float floor22(float x){return -3-cap((x-96)*.25,0,12)-cap((x-200)*.18,0,7.2);}
static int rock22(float x,float y){
 if(x>112&&x<119&&y-axis22(x)>.17)return 1;
 if(x<89||x>265||ab(y-axis22(x))>4.45)return 1;
 for(int i=0;i<6;i++){
  float u=116+i*24;if(ab(u-188)<10)continue;
  if(ab(x-u)<.83&&ab(y-axis22(u)-(i%2?3:-3))<.8)return 1;
 }
 return 0;
}
