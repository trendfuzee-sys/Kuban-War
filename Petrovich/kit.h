// Appended after the 1.1 state to allow in-place migration of existing saves.
enum {RAIDER,SPRINTER,GUNNER,GUARD,DIVER,CALLER,CAPTAIN,REBEL,HOUND,SCOPE,MORTAR,BELL};
enum {SIDEARM,RIFLE,BUCK};
typedef struct {
 int role,group;
 float max,lock,tx,ty,blind;
} Tactics;
typedef struct {
 int gun,clip[3],box[3],up[3],parts,grenades,chain,record;
 int phase,patrol,second,tag,final,panic;
 float combo,travel,invul,blastTime,bx,by,punch,burst,spark,sx,sy,sz;
 Tactics ai[16];
} Battle;
