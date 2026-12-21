static void terrainDetail(){
 if(!opt[10])return;
 glEnable(32823);glPolygonOffset(-1,-2);glDepthMask(0);
 int cx=(int)cap((s.x+192)/30,0,15),cy=(int)cap((s.y+200)/25,0,15);
 static int bump29[9];int updates=0;
 for(int pass=0;pass<=1;pass++)for(int y=cy-pass;y<=cy+pass;y++)for(int x=cx-pass;x<=cx+pass;x++){
  if((s.chapter==10&&y>9)||x<0||x>15||y<0||y>15||(pass&&x==cx&&y==cy))continue;
  int id=y*16+x,k=x%3+y%3*3,code=256*s.chapter+id;
  if(terrainSlot[k]!=code){
   if(updates)continue;
   if(!fetchTile(s.chapter,id))paintTile(s.chapter,id);
   texture(110+k,1024,1024,6407,tilePixels,1);terrainSlot[k]=code;updates++;
  }
  if(range(-177+30*x,-187.5+25*y)>53)continue;
  if(sunPanel&&opt[10]>=2&&!updates&&ab(bump29[k])!=code){
   bump29[k]=-code;
   if(fetchTile(s.chapter+8,id)){
    texture(900+k,1024,1024,6407,tilePixels,1);bump29[k]=code;
   }
   updates++;
  }
  if(sunPanel){
   bind18(7,bump29[k]==code?900+k:110+k);
   activate(shader);set4(uAsset18,0,0,bump29[k]==code&&opt[10]>=2,0);
  }
  surface(5);glEnable(TEX);glBindTexture(TEX,154);if(sunPanel){bind18(6,110+k);bind18(2,155);bind18(4,156);bind18(5,157);}
  color((s.chapter==5||s.chapter==9)?0x767992:0xf9f3ea,255);
  glBegin(7);fieldMesh(-192+30*x,-200+25*y,30,s.chapter==10&&y==9?6:25,-.14,15,13);glEnd();glDisable(TEX);if(sunPanel)set4(uAsset18,0,0,0,0);surface(-1);
 }
 glDepthMask(1);glDisable(32823);
}
