static float change29;
static int pressMask29(int i){
 int x=i%4,y=i/4;
 return (1<<i)|(x?1<<(i-1):0)|(x<3?1<<(i+1):0)|(y?1<<(i-4):0)|(y<3?1<<(i+4):0);
}
static int grid29(int seed){
 int state=0,steps=(mixBits(seed+111)&65535)|0x2082;
 for(int i=0;i<16;i++)if(steps&(1<<i))state^=pressMask29(i);
 return state?state:pressMask29(5);
}
static int digit29(int i){return 1+mixBits(391*P27.seed+111*i)%9;}
static int checksum29(int omit){
 int n=0;for(int j=0;j<4;j++)if(j!=omit)n+=digit29(j);return n;
}
static int useGrid29(){return chapterNote24()%2==1&&!printer27();}
