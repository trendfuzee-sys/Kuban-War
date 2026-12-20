// Reuse reserved campaign fields so saves from 2.2 retain their checksum and layout.
// aspect = specialization (1..3), essence = salvage, oldtown = rescued households.
static int price23(int i){int n=BTL.up[i];return n==0?4:n==1?8:n==2?14:22;}
static int stock23(int i){return arena20?0:BTL.up[i]<2?0:BTL.up[i]==2?2:4;}
static int barred23(int i){return BTL.up[i]>=2&&s.aspect&&s.aspect!=i+1;}
static int ready23(int i){
 return BTL.up[i]<4&&!barred23(i)&&BTL.parts>=price23(i)&&s.essence>=stock23(i);
}
static void workshop(){
 if(!arena20&&tap[52]&&s.essence>=2&&BTL.parts>=4&&s.kits<4){
  s.essence-=2;BTL.parts-=4;s.kits++;sound(4);return;
 }
 for(int i=0;i<3;i++)if(tap[49+i]){
  if(!ready23(i)){sound(17);return;}
  BTL.parts-=price23(i);s.essence-=stock23(i);
  if(++BTL.up[i]==3)s.aspect=i+1;
  sound(4);return;
 }
}
