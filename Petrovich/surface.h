// Compatibility GLSL, with fixed-function fallback when the driver declines it.
#ifdef _WIN32
extern H wglGetProcAddress(const char*);
#define resolve wglGetProcAddress
#else
extern H eglGetProcAddress(const char*);
#define resolve eglGetProcAddress
#endif
static int uAsset18,uRain31;
static U shader,finishProgram;static int uPixel,uTorch;
static int uLight,uProps,uPose;static float stride11,step11,flinch11;
static void (*activate)(U),(*set4)(int,float,float,float,float);
#include "sunlight.h"
#include "shaders17.h"
#include "light30.h"
static void setupSurface(){
 U (*create)(U),(*make)(void);void (*source)(U,int,const char**,int*),(*compile)(U),(*attach)(U,U),(*link)(U),(*check)(U,U,int*);int (*uniform)(U,const char*);
#define RES(var,name) var=(void*)resolve("gl" #name);if((L)var<=3)return
 RES(create,CreateShader);RES(make,CreateProgram);RES(source,ShaderSource);RES(compile,CompileShader);
 RES(attach,AttachShader);RES(link,LinkProgram);RES(check,GetProgramiv);RES(uniform,GetUniformLocation);
 RES(activate,UseProgram);RES(set4,Uniform4f);

 const char *vert="#version 120\nvarying vec3 p;varying vec3 local;varying vec2 uv;varying vec4 tint;"
 "attribute vec4 placement;uniform vec4 rowX,rowY,rowZ,shadow;varying vec3 sunCoord;"
 "uniform vec4 asset,prop;uniform vec4 pose;varying vec3 smoothN;"
 "void main(){vec4 v=gl_Vertex;float j=gl_MultiTexCoord0.z;vec3 n=gl_Normal;"
 "if(abs(asset.x)>.5&&asset.z>.5){float gust=sin(1.8*prop.z+placement.x*.22+placement.y*.35);v.y+=min(.18,.075*v.z)*gust;"
 "if(asset.z>1.5){float a=placement.w;mat2 R=mat2(cos(a),sin(a),-sin(a),cos(a));v.xy=R*v.xy;n.xy=R*n.xy;v.xyz+=placement.xyz;}}"
 "if(pose.x>0.5){float ph=pose.y;float st=pose.z;float phase=sin(ph)*sign(j);"
 "float idle=sin(ph*.37+1.3);"
 "if(abs(j)==1.){float q=max(.0,.91-v.z);v.x+=phase*st*q*.37;v.z+=max(0.,cos(ph)*sign(j))*st*q*.17;v.x+=sin(3.43*q)*st*.062;}"
 "if(abs(j)==2.){float q=max(0.,1.36-v.z);v.x-=q*(phase*st*.65+idle*.056);v.z+=q*st*.082;}"
 "if(j>2.5||abs(j)==2.){v.z+=.008*idle+.025*st*abs(cos(ph));v.x+=(v.z-.94)*(.026*idle+.12*st-pose.w*.26);}"
 "if(j==4.){float a=.19*sin(ph*.44);mat2 turn=mat2(cos(a),sin(a),-sin(a),cos(a));v.xy=turn*v.xy;n.xy=turn*n.xy;}}"
 "smoothN=pose.x>.5?gl_NormalMatrix*n:vec3(0.);p=(gl_ModelViewMatrix*v).xyz;"
 "vec4 eye=vec4(p,1.);float height=dot(rowZ,eye);"
 "sunCoord=vec3(.5+(vec2(dot(rowX,eye),dot(rowY,eye))-shadow.xy*height)*shadow.z,.5-height/160.);local=v.xyz;uv=gl_MultiTexCoord0.xy;tint=gl_Color;gl_Position=gl_ModelViewProjectionMatrix*v;}";
 const char *frag="#version 120\nvarying vec3 smoothN;uniform vec4 lamp;uniform sampler2D albedo;uniform vec4 light;uniform vec4 prop;"
 "uniform vec4 asset;uniform sampler2D detail18,other18,normal18,tile18,relief29;"
 "uniform vec4 localLight,look30;uniform vec4 skyAxis;uniform sampler2D skyEnv;uniform vec4 shadow;uniform sampler2D depthMap;varying vec3 sunCoord;"
 "varying vec3 p;varying vec3 local;varying vec2 uv;varying vec4 tint;"
 "uniform vec4 fixtureA,fixtureB,fixtureC,air35;"
 "vec3 street35(vec4 source,vec3 norm,vec3 eyeDir,vec3 al,float gloss,vec3 up){"
 "vec3 delta=source.xyz-p;float r=dot(delta,delta);if(source.w<.001||r>238.)return vec3(0.);"
 "vec3 L=delta*inversesqrt(max(.01,r));float cone=smoothstep(.08,.72,dot(up,L));"
 "float att=source.w*cone*(1.-smoothstep(80.,238.,r))/(1.+.037*r);"
 "float spec=pow(max(0.,dot(norm,normalize(L+eyeDir))),32.)*gloss;"
 "vec3 hue=mix(vec3(1.,.55,.21),vec3(.39,.75,.93),air35.x);"
 "return hue*att*((al+.05)*(.21+1.49*max(0.,dot(norm,L)))+spec*.68);}"
 "void main(){if(asset.x<-.5){if(texture2D(albedo,uv).a<.45)discard;gl_FragColor=vec4(1.);return;}"
 "vec3 worldUp=vec3(0.,cos(skyAxis.y),-sin(skyAxis.y));"
 "if(prop.x>5.5){"
 "vec2 xy=local.xy;float t=prop.z,d=length(p);vec2 st=xy*vec2(.031,.064);"
 "vec2 a=texture2D(albedo,st+vec2(.015,.044)*t,2.4).rg-.5;"
 "vec2 b=texture2D(albedo,st.yx*2.35+vec2(.07,-.018)*t+a*.14,2.).rg-.5;"
 "vec2 n=a+b*.54;float crest=sin(xy.y*1.9+xy.x*.24+t*1.9+n.x*5.);"
 "float r=smoothstep(-.31,.45,n.y+crest*.065);"
 "vec3 sea=mix(vec3(.026,.111,.14),vec3(.21,.36,.41),r);"
 "vec2 rip=texture2D(albedo,st*4.8+n*.13+vec2(-.036,.12)*t,1.).rg-.5;"
 "float glint=clamp(.53+n.y*.79+rip.x*.26+crest*.07,0.,1.);"
 "sea+=vec3(.56,.74,.83)*pow(glint,18.)*.84+vec3(.08,.14,.17)*smoothstep(8.,95.,d);"
 "float edge=abs(xy.y-31.7+n.x*.77+.23*sin(t*1.6+xy.x*.38)+rip.x*.32);float boat=abs(length((xy-vec2(51.95,44.))*vec2(.81,.34))-1.+.2*n.x);"
 "vec3 eyeDir=normalize(-p);vec3 wave=normalize(worldUp+vec3(n.x*.38+rip.x*.13,0.,n.y*.32+rip.y*.16));"
 "vec3 reflected=reflect(-eyeDir,wave);float alt=dot(reflected,worldUp);"
 "float az=atan(-reflected.x,-reflected.z*cos(skyAxis.y)-reflected.y*sin(skyAxis.y))+skyAxis.x;"
 "vec3 refl=texture2D(skyEnv,vec2(.5+az*.159155,.5-asin(clamp(alt,-1.,1.))*.31831),2.2).rgb;"
 "float fresnel=pow(1.-clamp(abs(dot(wave,eyeDir)),0.,1.),3.);sea=mix(sea,min(vec3(1.),refl)*vec3(.82,.93,1.),.09+.38*fresnel);"
 "float sun=max(0.,dot(normalize(light.xyz),reflected));"
 "sea+=vec3(1.,.79,.53)*light.w*(.22*pow(sun,28.)+1.23*pow(sun,236.));"
 "sea*=mix(vec3(.67,.84,.96),vec3(1.),smoothstep(-.4,.51,crest+n.y));"
 "float shore=1.-smoothstep(.2,4.6,edge);sea+=vec3(.04,.137,.116)*shore;"
 "float foam=sin(edge*8.-t*3.+4.*rip.x)+n.x*2.;sea+=vec3(.62,.75,.73)*shore*smoothstep(.74,1.42,foam);"
 "float line=abs(fract(edge*.27+t*.16+.19*n.y)-.5);"
 "sea+=vec3(.51,.68,.71)*shore*(1.-smoothstep(.015,.104,line))*smoothstep(-.26,.28,rip.x+2.*rip.y);"
 "sea+=vec3(.24,.36,.38)*r*(1.-smoothstep(.0,.54,min(edge,boat*3.)));"
 "gl_FragColor=vec4(mix(gl_Fog.color.rgb,sea,exp(-.009*d)),1.);return;}"
 "vec4 raw=texture2D(albedo,uv);vec3 sampleC=raw.rgb;vec3 base=sampleC*tint.rgb;"
 "vec4 packed18=vec4(.5,.5,.75,0.);vec2 st=uv;"
 "if(asset.x>.5){packed18=texture2D(detail18,uv);if(asset.z>.5&&raw.a<.42)discard;"
 "if(asset.x>2.5){float y=dot(raw.rgb,vec3(.29,.55,.16));base=mix(raw.rgb,vec3(1.,.92,.78)*y,.78)*tint.rgb;}"
 "if(asset.w>.5)base*=mix(vec3(.69,.58,.46),vec3(1.),smoothstep(.0,.72,local.z));if(asset.y>.5)base=mix(base,vec3(.17,.24,.28),.54);}"
 "else if(prop.x==1.||lamp.w>.5){vec2 p0=local.xy;"
 "vec2 warp=texture2D(albedo,p0*.0134).rg-.5;float patch35=texture2D(other18,p0*.039+warp*.18).r;"
 "float mask=smoothstep(.15,.80,patch35*.86+warp.g*.84+.16*sin(.36*p0.x+.8*warp.x)+.12*cos(.41*p0.y));"
 "st=p0*(lamp.w>.5?.27:.235)+.075*warp;vec2 st2=mat2(.72,.69,-.69,.72)*st*.73;"
 "vec3 diff=mix(texture2D(albedo,st).rgb,texture2D(other18,st2).rgb,mask);"
 "vec4 layerB=texture2D(normal18,st2);layerB.xy=.5+mat2(.72,-.69,.69,.72)*(layerB.xy-.5);"
 "packed18=mix(texture2D(detail18,st),layerB,mask);"
 "if(lamp.w>.5&&asset.z>.5){vec3 nr=texture2D(relief29,uv).rgb;packed18.xy+=(nr.xy-.5)*.81;packed18.z=mix(packed18.z,nr.z,.44);}if(lamp.w>.5)diff*=.83+.33*texture2D(tile18,uv).rgb;else diff=mix(diff,vec3(dot(diff,vec3(.299,.587,.114))),.55);base=diff*(lamp.w>.5?1.1:1.27)*min(vec3(1.05),tint.rgb*1.78);sampleC=diff;}"
 "if(skyAxis.w>1.5&&(lamp.w>.5||prop.x==1.)){float snowLayer=.58+.16*sin(.26*local.x+.3*sin(local.y))+.18*cos(local.y*.41)+.29*sampleC.r;"
 "base=mix(base,vec3(.78,.87,.96)*(.84+.23*sampleC.g),smoothstep(.23,.82,snowLayer));}"
 "vec3 V=normalize(-p),N=normalize(cross(dFdx(p),dFdy(p)));"
 "if(dot(smoothN,smoothN)>.001){N=normalize(smoothN);if(dot(N,V)<0.)N=-N;}"
 "vec3 sx=dFdx(p),sy=dFdy(p);vec3 rx=cross(sy,N),ry=cross(N,sx);float det=dot(sx,rx);"
 "vec3 grad=(rx*dFdx(sampleC.g)+ry*dFdy(sampleC.g))*sign(det)/max(abs(det),.0000001);"
 "float fade=1.-smoothstep(8.,45.,-p.z);N=normalize(N-grad*(.019*prop.w*fade)/(1.+.055*length(grad)));"
 "if(asset.x>.5||prop.x==1.||lamp.w>.5){vec2 dd=dFdx(st),ee=dFdy(st);vec3 T=rx*dd.x+ry*ee.x,B=rx*dd.y+ry*ee.y;"
 "vec2 xy=packed18.xy*2.-1.;N=normalize(N+(xy.x*T+xy.y*B)*inversesqrt(max(1.e-14,max(dot(T,T),dot(B,B))))*.82*mix(.34,1.,fade));}"
 "vec3 L=normalize(light.xyz);float nl=max(0.,dot(N,L)),nv=max(.04,dot(N,V));"
 "vec3 H=normalize(V+L);float nh=max(dot(N,H),0.);"
 "float road=step(.5,prop.x)*(1.-step(1.5,prop.x)),metal=step(1.5,prop.x);"
 "float moisture=0.;if(road>.5){vec2 b=local.xy*.081;"
 "float pool=texture2D(other18,b).r*.74+texture2D(albedo,b*.34).g*.46+.17*sampleC.r;"
 "moisture=prop.y*(.24+.76*smoothstep(.4,.69,pool+.17*prop.y));}"
 "float r=clamp(.83-.41*moisture-.34*metal+(sampleC.r-.9)*.3,.28,.96);"
 "if(asset.x>.5||road>.5||lamp.w>.5){metal=packed18.a;r=clamp(packed18.b-.49*moisture,.21,.97);}"
 "vec3 f0=mix(vec3(.045),base,.55*metal);vec3 F=f0+(1.-f0)*pow(1.-clamp(dot(V,H),0.,1.),5.);"
 "float a=r*r*r*r,d=nh*nh*(a-1.)+1.,k=(r+1.)*(r+1.)*.125;"
 "float spec=a/(12.56637*d*d*(nv*(1.-k)+k)*(nl*(1.-k)+k));"
 "if(air35.x>.5)nl*=.09;"
 "float shade=1.-road*.14*smoothstep(-.4,.6,sin(local.x*.047+prop.z*.09)+sin(local.y*.078+prop.z*.13));"
 "vec3 sky=mix(vec3(.49,.65,.88),vec3(.86,.95,1.),light.w);"
 "float top=dot(N,worldUp);float bounce=clamp(.5+.5*top,0.,1.);"
 "vec3 hemi=mix(vec3(.63,.525,.43),vec3(.87,.98,1.08),bounce);"
 "vec3 c=base*sky*hemi*shade*(1.-.21*moisture);"
 "if(air35.x>.5)c*=.74;"
 "if(asset.x>.5&&asset.z>.5){float through=pow(max(0.,dot(-V,L)),3.);"
 "c+=base*vec3(.72,.86,.29)*light.w*through*(1.-nl)*.72;}"
 "c+=(base*.49+min(vec3(.84),spec*F))*nl*vec3(1.,.79,.59)*light.w;"
 "if(skyAxis.w>0.&&(moisture>.01||lamp.z>.5)){vec3 R=reflect(-V,N);"
 "float alt=R.y*cos(skyAxis.y)-R.z*sin(skyAxis.y);"
 "float az=atan(-R.x,-R.z*cos(skyAxis.y)-R.y*sin(skyAxis.y))+skyAxis.x;"
 "vec3 refl=texture2D(skyEnv,vec2(.5+az*.159155,.5-asin(clamp(alt,-1.,1.))*.31831),3.7).rgb;"
 "c+=min(vec3(1.6),refl)*(.04+.36*pow(1.-nv,3.))*max(moisture,lamp.z*.44)*skyAxis.z;}"
 "if(asset.x>1.5)c+=tint.rgb*(.035+.14*pow(1.-clamp(nv,0.,1.),3.))*light.w;"
 "if(lamp.y>.5&&asset.x<.5){float rim=pow(1.-clamp(nv,0.,1.),3.);float broad=.74+.32*max(0.,dot(N,normalize(vec3(.65,.55,.41))));"
 "c=c*(.55+.45*broad)+vec3(.102,.083,.061)*rim*(.44+nl)*light.w;"
 "float grime=texture2D(albedo,uv*2.77).r;c*=clamp(.24+.87*grime,.69,1.09);"
 "if(lamp.z>.5){float reflection=smoothstep(.03,.31,reflect(-V,N).y);c+=vec3(.19,.235,.29)*reflection*(.15+.85*rim);}}"
 "if(shadow.z>0.){vec2 uvS=sunCoord.xy;vec2 edge=abs(uvS-.5);"
 "float fadeS=1.-smoothstep(.39,.49,max(edge.x,edge.y));"
 "float bias=.00016+min(.0017,1.08*(abs(dFdx(sunCoord.z))+abs(dFdy(sunCoord.z))));"
 "if(fadeS>0.){float shadeS=0.;vec2 f=fract(uvS/shadow.w)-.5;"
 "for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){vec2 off=vec2(float(i),float(j));"
 "vec2 dd=abs(off-f);vec2 weight=mix(.75-dd*dd,.5*(1.5-dd)*(1.5-dd),step(vec2(.5),dd));"
 "shadeS+=weight.x*weight.y*step(texture2D(depthMap,uvS+(off-f)*shadow.w).r,sunCoord.z-bias);}"
 "c*=1.-vec3(.58,.52,.40)*(shadeS*fadeS*min(1.,light.w));}}"
 "if(lamp.x>.5&&p.z<-.6&&abs(prop.x-2.)>.1){float q=length(p.xy)/(-p.z);"
 "float beam=.27*(1.-smoothstep(.12,.48,q))+.73*(1.-smoothstep(.04,.219,q));"
 "float s=dot(p,p);c+=(base+.033)*vec3(1.,.94,.83)*beam*(.24+nv)*2.48/(1.+s*.009);}"
 "if(asset.y>.5){vec3 R=reflect(-V,N);float h=dot(worldUp,R);"
 "float a=atan(-R.x,-R.z*cos(skyAxis.y)-R.y*sin(skyAxis.y))+skyAxis.x;"
 "vec3 env=texture2D(skyEnv,vec2(.5+a*.159155,.5-asin(clamp(h,-1.,1.))*.31831),1.6).rgb;"
 "c=mix(c,min(env,vec3(1.))*skyAxis.z,.28+.6*pow(1.-clamp(nv,0.,1.),4.));}"
 "if(asset.w<-.5){float q=local.x;float side=local.y*(tint.r>tint.b?1.:-1.);"
 "float pool=exp(-.13*q*q-.083*(side-4.)*(side-4.)-.24*(local.z-2.7)*(local.z-2.7));"
 "c+=base*(.32+pool*(2.5+.12*sin(prop.z*8.)))*tint.rgb;}"
 "if(fixtureA.w>.001){float gloss=clamp(1.13-r+moisture*.35,0.,1.);"
 "c+=street35(fixtureA,N,V,base,gloss,worldUp)+street35(fixtureB,N,V,base,gloss,worldUp)+street35(fixtureC,N,V,base,gloss,worldUp);}"
 "if(localLight.w>.001){vec3 l=localLight.xyz-p;float q=dot(l,l);"
 "c+=(base+.09)*vec3(1.,.51,.205)*(.19+.81*max(.0,dot(N,normalize(l))))*localLight.w/(.75+.13*q);}"
 "if(look30.x>.01)c+=vec3(.99,.52,.15)*look30.x*(base+.11)*2.1/(1.+.21*dot(p,p));"
 "if(asset.x>.5&&look30.w>.5&&asset.y<.5&&asset.x<1.5){float snow=smoothstep(.61,.91,top+(.5-raw.r)*.15);c=mix(c,vec3(.65,.73,.81)*(.72+.28*nl),snow*.64);}"
 "if(asset.x>.5&&asset.x<1.5&&asset.y<.5&&prop.w>.14){"
 "float dust=1.-smoothstep(.0,.32,local.z);float grain=clamp(.65+2.*(raw.g-.42),.2,1.);"
 "c=mix(c,c*vec3(.69,.58,.45),dust*grain*.65);"
 "float film=look30.z*smoothstep(.15,.83,top)*(.58+.42*grain);"
 "c=c*(1.-.19*film)+vec3(.24,.29,.34)*film*(.09+.78*pow(1.-clamp(nv,0.,1.),4.));}"
 "float fog=abs(prop.x-2.)<.1?1.:clamp(exp(-gl_Fog.density*max(0.,-p.z)),0.,1.);"
 "float alpha=asset.y>.5?.42+.45*pow(1.-clamp(nv,0.,1.),3.):tint.a;"
 "if(lamp.y>.5&&abs(prop.x-2.)>.1)c*=.77+.23*smoothstep(-.05,.43,local.z);"
 "if(lamp.w>.5)alpha*=.84*(1.-smoothstep(12.,32.,length(p)));"
 "if(road>.5){float grit=texture2D(albedo,local.xy*.82).g;"
 "c*=mix(.88,1.08,grit);c+=vec3(.17,.18,.21)*moisture*pow(1.-nv,2.);}"
 "gl_FragColor=vec4(mix(gl_Fog.color.rgb,c,fog),alpha);}";
 U v=create(35633),f=create(35632),program=make();int ok=0;
 if(!v||!f||!program)return;
 void (*assign30)(U,U,const char*)=(void*)resolve("glBindAttribLocation");if((L)assign30>3)assign30(program,6,"placement");
 source(v,1,&vert,0);source(f,1,&frag,0);compile(v);compile(f);attach(program,v);attach(program,f);link(program);check(program,35714,&ok);
 if(!ok)return;
 shader=program;
 uFixture35[0]=uniform(shader,"fixtureA");uFixture35[1]=uniform(shader,"fixtureB");
 uFixture35[2]=uniform(shader,"fixtureC");uAir35=uniform(shader,"air35");uLocal30=uniform(shader,"localLight");uLook30=uniform(shader,"look30");uTorch=uniform(shader,"lamp");uPose=uniform(shader,"pose");uLight=uniform(shader,"light");uProps=uniform(shader,"prop");
 const char *vs="#version 120\nvarying vec2 t;void main(){gl_Position=ftransform();t=gl_MultiTexCoord0.xy;}";
 const char *fs="#version 120\nvarying vec2 t;uniform vec4 pixel,grade30,history30;uniform sampler2D scene,lastScene;"
 "float l(vec3 a){return dot(a,vec3(.299,.587,.114));}"
 "vec3 sampleAt(vec2 offset){return texture2D(scene,t+offset*pixel.xy).rgb;}"
 "void main(){vec3 c=sampleAt(vec2(0.)),a=sampleAt(vec2(-1.,0.)),b=sampleAt(vec2(1.,0.)),d=sampleAt(vec2(0.,1.)),e=sampleAt(vec2(0.,-1.));"
 "vec2 g=vec2(l(a-b),l(e-d));float contrast=length(g);vec2 dir=vec2(g.y,-g.x)/max(.001,contrast);"
 "vec3 mean=(a+b+d+e)*.25;vec3 edge=(sampleAt(.65*dir)+sampleAt(-.65*dir))*.5;"
 "c=mix(c,edge*.76+mean*.24,.73*smoothstep(.04,.31,contrast));"
 "if(history30.z>0.){vec3 prev=texture2D(lastScene,t+history30.xy).rgb;"
 "vec3 low=min(c,min(min(a,b),min(d,e))),high=max(c,max(max(a,b),max(d,e)));"
 "float trust=history30.z*(1.-smoothstep(.055,.28,abs(l(prev)-l(c))));"
 "c=mix(c,clamp(prev,low-.012,high+.012),trust);}"
 "float sharp=.24*(1.-smoothstep(.1,.41,contrast));c=clamp(c+clamp((c-mean)*sharp,vec3(-.036),vec3(.036)),0.,1.);"
 "vec3 glow=vec3(0.);for(int i=0;i<8;i++){float q=float(i)*2.39996;vec2 v=vec2(cos(q),sin(q));"
 "glow+=max(vec3(0.),sampleAt(v*(3.+float(i)*1.85))-.69);}"
 "vec3 x=pow(max(c,vec3(0.)),vec3(2.2))*.79+.034*glow;"
 "vec3 film=x*(2.51*x+.03)/(x*(2.43*x+.59)+.14);"
 "c=mix(c,pow(clamp(film,0.,1.),vec3(.4545)),.67);"
 "c*=grade30.rgb*grade30.w;float value=l(c);"
 "c=mix(vec3(value),c,1.055-.11*smoothstep(.62,1.,value));"
 "c+=vec3(-.011,.004,.018)*(1.-smoothstep(.08,.51,value));"
 "c+=.061*(smoothstep(.0,1.,c)-c);"
 "vec2 q=t-.5;c*=1.-.28*dot(q,q);"
 "c+=vec3(.018,.006,-.013)*smoothstep(.35,.8,l(c));"
 "c+=(fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711,.00583))))-.5)*.007;gl_FragColor=vec4(c,1.);}";
 v=create(35633);f=create(35632);program=make();ok=0;
 source(v,1,&vs,0);source(f,1,&fs,0);compile(v);compile(f);attach(program,v);attach(program,f);link(program);check(program,35714,&ok);
 if(ok){uHistory30=uniform(program,"history30");uGrade30=uniform(program,"grade30");finishProgram=program;uPixel=uniform(program,"pixel");}
 void (*allocate)(int,U*);
 RES(allocate,GenFramebuffers);RES(bindPanel,BindFramebuffer);RES(attachPanel,FramebufferTexture2D);
 RES(checkPanel,CheckFramebufferStatus);RES(blendPanel,BlendFuncSeparate);
#undef RES
 setupSun(allocate,uniform);
 if(sunPanel){
  if(finishProgram){activate(finishProgram);sampler16(uniform(finishProgram,"lastScene"),1);activate(0);}
  const char *fx[]={gunFS17,skyFS17,depthFS17};U *targets[]={&hands17,&sky17,&depth17};
  U g=create(35633);source(g,1,&vertex17,0);compile(g);
  for(int i=0;i<3;i++){
   U fragment=create(35632),pg=make();int success=0;
   source(fragment,1,&fx[i],0);compile(fragment);attach(pg,g);attach(pg,fragment);link(pg);check(pg,35714,&success);
   if(success)*targets[i]=pg;
  }
  if(hands17){
   activate(hands17);sampler16(uniform(hands17,"specTex"),1);sampler16(uniform(hands17,"normTex"),2);
   sampler16(uniform(hands17,"env"),3);uScene17=uniform(hands17,"scene");uView17=uniform(hands17,"view");activate(0);
  }
  if(sky17)uSky17=uniform(sky17,"light");
  activate(shader);uAsset18=uniform(shader,"asset");sampler16(uniform(shader,"detail18"),2);
  sampler16(uniform(shader,"relief29"),7);sampler16(uniform(shader,"tile18"),6);sampler16(uniform(shader,"other18"),4);sampler16(uniform(shader,"normal18"),5);sampler16(uniform(shader,"skyEnv"),3);uWorld17=uniform(shader,"skyAxis");activate(0);
  if(depth17){
   activate(depth17);uRain31=uniform(depth17,"weather31");sampler16(uniform(depth17,"scene31"),2);sampler16(uniform(depth17,"sunMap"),1);activate(0);
   uLightSpace17=uniform(depth17,"lightSpace");uOrigin17=uniform(depth17,"origin");uAxes17=uniform(depth17,"axes");
   uAO17=uniform(depth17,"pixel");uAir17=uniform(depth17,"air");}
 }
 allocate(1,&panelFBO);if(!panelFBO)return;
 f=create(35632);program=make();ok=0;
 source(f,1,&glassFragment,0);compile(f);attach(program,v);attach(program,f);link(program);check(program,35714,&ok);
 if(ok){glassProgram=program;uGlass=uniform(program,"lens");uTexel=uniform(program,"pixel");}
}
static void surface(int kind){
 if(!shader||!opt[10])return;
 if(kind<0){activate(0);return;}
 activate(shader);set4(uTorch,torch&&page==1,kind==3||kind==4,kind==4,kind==5);
 float a=page?s.yaw-.24f-(s.chapter-4)*.076f:0;
 if(sunPanel)set4(uWorld17,a,s.pitch,(s.chapter==5||s.chapter==9?.16:1),page?(s.chapter==7?2:1):0);
 float elev=elevation16(),up=sn(elev)/cs(elev),front=cs(a);
 set4(uLight,sn(a),up*cs(s.pitch)-front*sn(s.pitch),-front*cs(s.pitch)-up*sn(s.pitch),(s.chapter==5||s.chapter==9?.27f:s.chapter>=10?.46f:1)+bolt*.6);
 set4(uPose,kind==3||kind==4,step11,stride11,flinch11);
 set4(uProps,kind==3||kind==5?0:kind,wet,s.clock,opt[10]*(kind>=3?.15f:.42f));
}
