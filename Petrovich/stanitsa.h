// Compressed street plan based on the submitted map, metres in game space.
static float ponura(float x){
 static const float path[]={-36,-49,-58,-61,-55,-45,-40,-35,-24,-17,-21,-32,-39,-44,-47,-45,-40};
 float u=cap((x+192)/30,0,15.999);
 int i=u;float t=u-i;
 return path[i]+(path[i+1]-path[i])*t;
}
static float bank(float x){return 6.2+4*cap(1-ab(x-83)/54,0,1)+2*cap(1-ab(x+90)/58,0,1);}
static int crossing(int n){return n==-2||n==1||n==4;}
static float villageRoad(int j,float x){
 float len=cap(x-.15*ab(x),-130,142);
 if(j==0)return len*.14+3*sn(.014*x);
 if(j>0)return (j==1?66:137)+.184*len+4*sn(.018*x+j);
 if(j==-1)return ponura(x)-42;
 return -157+.06*len+7*sn(.021*x);
}
static float villageSide(int j,float y){
 float x=j*48,dy=y-ponura(x);
 return x-cap((ab(dy)-13)/45,0,1)*(j==4?.06:.14)*y;
}
static int villageLink(int v,int n,float t){
 if(!v)return n!=-2||t>-108;
 if(crossing(n))return 1;
 float dy=t-ponura(n*48);
 if(ab(dy)<bank(n*48)+6)return 0;
 if(dy<0)return n!=-3&&n!=0&&n!=5;
 return n!=-4&&n!=6&&(n!=2||t<110);
}
