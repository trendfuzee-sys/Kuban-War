// Each material retains a small resident mip tail. Promote only visible texture pairs.
typedef struct {B *pixels;int base,tail,width;U stamp;} Page30;
static Page30 pages30[2048];
static U frame30;static int budget30;
static void upload30(int id,int level){
 Page30 *a=pages30+id;B *p=a->pixels;int w=a->width;
 glBindTexture(TEX,id);
 for(int j=0;j<a->base&&w;j++,w/=2){
  if(j>=level)glTexImage2D(TEX,j,6408,w,w,0,6408,5121,p);
  p+=w*w*4;
 }
 a->base=level;glTexParameteri(TEX,33084,level);
}
static void visible30(int id){
 if(id<158||id>=2048)return;
 Page30 *a=pages30+id;
 a->stamp=frame30;
 int limit=opt[10]==3?2048:opt[10]==2?1024:opt[10]?512:256;
 if(a->base>0&&(a->width>>a->base)<limit&&budget30>0){
  int w=a->width>>(a->base-1);
  budget30-=w*w*4;upload30(id,a->base-1);
 }
}
static void streamFrame30(void){
 frame30++;budget30=opt[10]>1?4194304:1048576;
 for(int i=158;i<nextMap18;i++){
  Page30 *p=pages30+i;
  if(p->base==p->tail||frame30-p->stamp<480)continue;
  glBindTexture(TEX,i);glTexParameteri(TEX,33084,p->tail);
  for(int j=p->base;j<p->tail;j++)glTexImage2D(TEX,j,6408,0,0,0,6408,5121,0);
  p->base=p->tail;break;
 }
}
