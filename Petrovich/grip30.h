// The view rig uses +Z forward. Solve shoulder, elbow and wrist in the same space as the skin.
typedef struct {float x,y,z;} V30;
static V30 plus30(V30 a,V30 b){return (V30){a.x+b.x,a.y+b.y,a.z+b.z};}
static V30 mul30(V30 a,float k){return (V30){a.x*k,a.y*k,a.z*k};}
static V30 sub30(V30 a,V30 b){return plus30(a,mul30(b,-1));}
static float dot30(V30 a,V30 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static float len30(V30 a){return __builtin_sqrtf(dot30(a,a)+.00000001f);}
static V30 unit30(V30 a){return mul30(a,1/len30(a));}
static V30 cross30(V30 a,V30 b){return (V30){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static V30 axis30(int j,int k){float *p=skin17[j]+k;return (V30){p[0],p[4],p[8]};}
static V30 joint30(int j,V30 a){
 return plus30(axis30(j,3),plus30(mul30(axis30(j,0),a.x),plus30(mul30(axis30(j,1),a.y),mul30(axis30(j,2),a.z))));
}
static void rotateBone30(int j,V30 old,V30 dest,V30 from,V30 to){
 from=unit30(from);to=unit30(to);
 V30 v=cross30(from,to);float k=1/(1.00001+dot30(from,to));
 for(int i=0;i<4;i++){
  V30 p=axis30(j,i);if(i==3)p=sub30(p,old);
  V30 r=cross30(v,p);p=plus30(p,plus30(r,mul30(cross30(v,r),k)));
  if(i==3)p=plus30(p,dest);
  float *m=skin17[j]+i;m[0]=p.x;m[4]=p.y;m[8]=p.z;
 }
}
static void support30(int gun){
 V30 a=joint30(3,(V30){.18894,.16711,0}),b=axis30(4,3),c=joint30(19,(V30){.23370,-.03133,.35114});
 float u=len30(sub30(b,a)),v=len30(sub30(c,b));
 float t=s.reload>0?cap(1-s.reload/reloadTime(),0,1):0,reach=ease33(t/.36)*(1-ease33((t-.58)/.42));
 float insert=sn(3.141593*ease33((t-.39)/.33));
 V30 target={-.051,.028,gun==BUCK?.423:gun==RPG25?.344:.395};
 if(gun==BUCK){target.z-=.137*reach-.033*insert;target.y-=.088*reach-.054*insert;}
 else if(gun==RPG25){target.x+=.12*reach;target.y+=.097*reach;target.z+=.063*reach;}
 else if(gun==PKM25){target.y+=.12*reach;target.z-=.126*reach-.041*insert;}
 else{target.z-=.10*reach;target.x+=.033*reach;target.y-=.16*reach-.063*insert;}
 V30 dir=unit30(sub30(target,a));float d=cap(len30(sub30(target,a)),ab(u-v)+.003,u+v-.003);
 target=plus30(a,mul30(dir,d));
 V30 pole=sub30(b,a);pole=unit30(sub30(pole,mul30(dir,dot30(pole,dir))));
 float along=(u*u-v*v+d*d)/(2*d);
 V30 elbow=plus30(a,plus30(mul30(dir,along),mul30(pole,__builtin_sqrtf(cap(u*u-along*along,0,1)))));
 rotateBone30(3,a,a,sub30(b,a),sub30(elbow,a));
 for(int j=4;j<=8;j++)rotateBone30(j,b,elbow,sub30(c,b),sub30(target,elbow));
 V30 shift=sub30(target,c);
 for(int j=18;j<=43;j++){skin17[j][3]+=shift.x;skin17[j][7]+=shift.y;skin17[j][11]+=shift.z;}
}
