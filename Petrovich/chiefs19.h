static int chief19(int r){return r==CAPTAIN||(r>=HOUND&&r<=BELL);}
static float radius19(int r){
 return r==HOUND?1.95:r==SCOPE?1.2:r==MORTAR?2.45:r==BELL?5.5:r==CAPTAIN?3.7:r==DIVER?4.2:1.38;
}
static float windup19(int r){
 return (r==HOUND?.97:r==SCOPE?.82:r==MORTAR?1.46:r==BELL?1.65:1.16)*(BTL.panic?.86:1);
}
static const W *warning19(int r){
 return r==HOUND?L"Рывок   /   Уходи вбок":r==SCOPE?L"Прицел   /   Смени позицию":r==MORTAR?L"Залп   /   Выйди из огня":r==BELL?L"Звон   /   Отойди от него":L"Удар   /   Выйди из круга";
}
static float flank19(int r){return r==MORTAR&&BTL.panic?4.1:0;}
