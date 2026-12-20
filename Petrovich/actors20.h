static int skin20(int i){
 int r=BTL.ai[i].role;
 if(r==HOUND||r==BELL||r==CAPTAIN||r==DIVER||r==CALLER)return 18;
 if(r==MORTAR||r==REBEL||r==SPRINTER||r==RAIDER)return 19;
 return 0;
}
static void actor20(int i){
 int id=skin20(i);Unit f=UTS[i];Tactics t=BTL.ai[i];
 float walk=f.walk*.9f;
 if(t.lock>0||f.hp<=0||f.stun>0)walk=id==19?24+((int)(s.clock*7.2+i)%24):0;
 int frame=(int)walk%24+(id==19&&(t.lock>0||f.hp<=0||f.stun>0)?24:0);
 Model18 *a=lib18+id;
 B *base[16];
 for(int j=0;j<a->count;j++){
  Mesh18 *m=a->mesh+j;base[j]=m->v;
  m->v+=frame*32*actorCount20[id-18][j];
 }
 if(id==19)glRotatef(180,0,0,1);
 tint20=t.role==BELL?0x89ffcd:t.role==CAPTAIN?0xefaaff:t.role==HOUND?0xffac7c:t.role==MORTAR?0xffad6a:0xffffff;
 asset18(id);tint20=0xffffff;
 if(id==19)glRotatef(-180,0,0,1);
 for(int j=0;j<a->count;j++)a->mesh[j].v=base[j];
}
