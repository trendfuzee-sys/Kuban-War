// Nearest fixtures chosen once per view, before per-object transforms.
static int uFixture35[3],uAir35;
static void fixtures35(float *view){
 float d[3]={625,625,625},pos[3][3]={{0}};
 int underground=below22();
 float power=underground?.98:s.chapter==5||s.chapter==9?1:s.chapter>=10?.51:s.chapter==4?.24:0;
 if(page&&opt[10]>=2&&!s.run.drive&&power>0&&(underground||cabin()<0)){
  for(int i=0;i<(underground?24:100);i++){
   float x,y,z;
   if(underground){
    x=84+8*i;y=axis22(x)+(i%2?2.75:-2.75);z=floor22(x)+3.12;
   }else{
    Lot l=lots[i];x=l.x-6*l.f;y=poleY(l)-2*l.f;
    if(ab(x-s.x)>25||ab(y-s.y)>25)continue;
    z=altitude(x,y)+6.8;
   }
   float dist2=(x-s.x)*(x-s.x)+(y-s.y)*(y-s.y);
   for(int j=0;j<3;j++)if(dist2<d[j]){
    for(int k=2;k>j;k--){d[k]=d[k-1];for(int c=0;c<3;c++)pos[k][c]=pos[k-1][c];}
    d[j]=dist2;
    for(int c=0;c<3;c++)pos[j][c]=view[c]*x+view[4+c]*y+view[8+c]*z+view[12+c];
    break;
   }
  }
 }
 for(int j=0;j<3;j++)set4(uFixture35[j],pos[j][0],pos[j][1],pos[j][2],power*ease((625-d[j])/305));
 set4(uAir35,underground,rain,s.chapter==4,opt[10]);
}
