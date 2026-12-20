extern const B *glGetString(U);
GL(TexParameterf,U,U,float);
GL(PolygonOffset,float,float);
static void filtering20(){
 static int last=-1;static float limit;
 if(last==opt[10])return;
 if(last<0){
  const B *list=glGetString(7939);const char *name="texture_filter_anisotropic";
  if(list)for(;*list;list++){
   int k=0;while(name[k]&&list[k]==name[k])k++;
   if(!name[k]){glGetFloatv(34047,&limit);break;}
  }
 }
 last=opt[10];
 if(limit<2)return;
 float factor=last==3?4:1<<last;if(factor>limit)factor=limit;
 for(int i=150;i<nextMap18;i++){
  glBindTexture(TEX,i);glTexParameterf(TEX,34046,i<158?factor:factor>4?4:factor);
  if(i<158)glTexParameteri(TEX,33084,last<2?1:0);
 }
 glBindTexture(TEX,0);
}
