// Compatibility GLSL, with fixed-function fallback when the driver declines it.
#ifdef _WIN32
extern H wglGetProcAddress(const char*);
#define resolve wglGetProcAddress
#else
extern H eglGetProcAddress(const char*);
#define resolve eglGetProcAddress
#endif
static U shader,finishProgram;static int uPixel,uTorch;
static int uLight,uProps,uPose;static float stride11,step11,flinch11;
static void (*activate)(U),(*set4)(int,float,float,float,float);
#include "sunlight.h"
static void setupSurface(){
 U (*create)(U),(*make)(void);void (*source)(U,int,const char**,int*),(*compile)(U),(*attach)(U,U),(*link)(U),(*check)(U,U,int*);int (*uniform)(U,const char*);
#define RES(var,name) var=(void*)resolve("gl" #name);if((L)var<=3)return
 RES(create,CreateShader);RES(make,CreateProgram);RES(source,ShaderSource);RES(compile,CompileShader);
 RES(attach,AttachShader);RES(link,LinkProgram);RES(check,GetProgramiv);RES(uniform,GetUniformLocation);
 RES(activate,UseProgram);RES(set4,Uniform4f);

 const char *vert="#version 120\nvarying vec3 p;varying vec3 local;varying vec2 uv;varying vec4 tint;"
 "uniform vec4 rowX,rowY,rowZ,shadow;varying vec3 sunCoord;"
 "uniform vec4 pose;varying vec3 smoothN;"
 "void main(){vec4 v=gl_Vertex;float j=gl_MultiTexCoord0.z;vec3 n=gl_Normal;"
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
 "uniform vec4 shadow;uniform sampler2D depthMap;varying vec3 sunCoord;"
 "varying vec3 p;varying vec3 local;varying vec2 uv;varying vec4 tint;"
 "void main(){vec3 sampleC=texture2D(albedo,uv).rgb;vec3 base=sampleC*tint.rgb;"
 "vec3 V=normalize(-p),N=normalize(cross(dFdx(p),dFdy(p)));"
 "if(dot(smoothN,smoothN)>.001){N=normalize(smoothN);if(dot(N,V)<0.)N=-N;}"
 "vec3 sx=dFdx(p),sy=dFdy(p);vec3 rx=cross(sy,N),ry=cross(N,sx);float det=dot(sx,rx);"
 "vec3 grad=(rx*dFdx(sampleC.g)+ry*dFdy(sampleC.g))*sign(det)/max(abs(det),.0000001);"
 "float fade=1.-smoothstep(8.,45.,-p.z);N=normalize(N-grad*(.019*prop.w*fade)/(1.+.055*length(grad)));"
 "vec3 L=normalize(light.xyz);float nl=max(0.,dot(N,L)),nv=max(.04,dot(N,V));"
 "vec3 H=normalize(V+L);float nh=max(dot(N,H),0.);"
 "float road=step(.5,prop.x)*(1.-step(1.5,prop.x)),metal=step(1.5,prop.x);"
 "float moisture=road*prop.y*smoothstep(-.4,.8,sin(local.x*.72+sin(local.y*2.))+cos(local.y*.83)+5.*(sampleC.r-.89));"
 "float r=clamp(.83-.41*moisture-.34*metal+(sampleC.r-.9)*.3,.28,.96);"
 "vec3 f0=mix(vec3(.045),base,.55*metal);vec3 F=f0+(1.-f0)*pow(1.-clamp(dot(V,H),0.,1.),5.);"
 "float a=r*r*r*r,d=nh*nh*(a-1.)+1.,k=(r+1.)*(r+1.)*.125;"
 "float spec=a/(12.56637*d*d*(nv*(1.-k)+k)*(nl*(1.-k)+k));"
 "float shade=1.-road*.14*smoothstep(-.4,.6,sin(local.x*.047+prop.z*.09)+sin(local.y*.078+prop.z*.13));"
 "vec3 sky=mix(vec3(.49,.65,.88),vec3(.86,.95,1.),light.w);"
 "vec3 c=base*sky*(.81+.13*N.y)*shade*(1.-.19*moisture);"
 "c+=(base*.49+min(vec3(.84),spec*F))*nl*vec3(1.,.79,.59)*light.w;"
 "c+=vec3(.28,.42,.49)*pow(1.-nv,3.)*moisture;"
 "if(lamp.y>.5){float rim=pow(1.-clamp(nv,0.,1.),3.);float broad=.74+.32*max(0.,dot(N,normalize(vec3(.65,.55,.41))));"
 "c=c*(.55+.45*broad)+vec3(.102,.083,.061)*rim*(.44+nl)*light.w;"
 "float grime=texture2D(albedo,uv*2.77).r;c*=clamp(.24+.87*grime,.69,1.09);"
 "if(lamp.z>.5){float reflection=smoothstep(.03,.31,reflect(-V,N).y);c+=vec3(.19,.235,.29)*reflection*(.15+.85*rim);}}"
 "if(shadow.z>0.){vec2 uvS=sunCoord.xy;vec2 edge=abs(uvS-.5);"
 "float fadeS=1.-smoothstep(.39,.49,max(edge.x,edge.y));"
 "float bias=.00026+min(.0025,1.45*(abs(dFdx(sunCoord.z))+abs(dFdy(sunCoord.z))));"
 "if(fadeS>0.){float shadeS=0.;vec2 f=fract(uvS/shadow.w-.5);"
 "for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){vec2 off=vec2(float(i),float(j));"
 "vec2 weight=1.5-abs(off-f+.5);weight=clamp(weight,0.,1.);"
 "shadeS+=weight.x*weight.y*step(texture2D(depthMap,uvS+(off-f)*shadow.w).r,sunCoord.z-bias);}"
 "c*=1.-vec3(.58,.52,.40)*(.25*shadeS*fadeS*min(1.,light.w));}}"
 "if(lamp.x>.5&&p.z<-.6&&abs(prop.x-2.)>.1){float q=length(p.xy)/(-p.z);"
 "float beam=1.-smoothstep(.10,.39,q);c+=base*vec3(1.,.92,.74)*beam*(.42+nv)*2.1/(1.+dot(p,p)*.011);}"
 "float fog=abs(prop.x-2.)<.1?1.:clamp(exp(-gl_Fog.density*max(0.,-p.z)),0.,1.);"
 "float alpha=tint.a;"
 "if(lamp.y>.5&&abs(prop.x-2.)>.1)c*=.77+.23*smoothstep(-.05,.43,local.z);"
 "if(lamp.w>.5)alpha*=.84*(1.-smoothstep(12.,32.,length(p)));"
 "if(road>.5){float grit=texture2D(albedo,uv*3.9).g;"
 "c*=mix(.88,1.08,grit);c+=vec3(.17,.18,.21)*moisture*pow(1.-nv,2.);}"
 "gl_FragColor=vec4(mix(gl_Fog.color.rgb,c,fog),alpha);}";
 U v=create(35633),f=create(35632),program=make();int ok=0;
 if(!v||!f||!program)return;
 source(v,1,&vert,0);source(f,1,&frag,0);compile(v);compile(f);attach(program,v);attach(program,f);link(program);check(program,35714,&ok);
 if(!ok)return;
 shader=program;uTorch=uniform(shader,"lamp");uPose=uniform(shader,"pose");uLight=uniform(shader,"light");uProps=uniform(shader,"prop");
 const char *vs="#version 120\nvarying vec2 t;void main(){gl_Position=ftransform();t=gl_MultiTexCoord0.xy;}";
 const char *fs="#version 120\nvarying vec2 t;uniform vec4 pixel;uniform sampler2D scene;"
 "float l(vec3 a){return dot(a,vec3(.299,.587,.114));}"
 "vec3 sampleAt(vec2 offset){return texture2D(scene,t+offset*pixel.xy).rgb;}"
 "void main(){vec3 c=sampleAt(vec2(0.)),a=sampleAt(vec2(-1.,0.)),b=sampleAt(vec2(1.,0.)),d=sampleAt(vec2(0.,1.)),e=sampleAt(vec2(0.,-1.));"
 "vec2 g=vec2(l(a-b),l(e-d));float contrast=length(g);vec2 dir=vec2(g.y,-g.x)/max(.001,contrast);"
 "vec3 mean=(a+b+d+e)*.25;vec3 edge=(sampleAt(.65*dir)+sampleAt(-.65*dir))*.5;"
 "c=mix(c,edge*.76+mean*.24,.73*smoothstep(.04,.31,contrast));"
 "c+=.08*max(vec3(0.),mean-.72);c+=.026*(1.-c);c=mix(c,c*c*(3.-2.*c),.19);"
 "c+=vec3(.018,.006,-.013)*smoothstep(.35,.8,l(c));"
 "c+=(fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711,.00583))))-.5)*.014;gl_FragColor=vec4(c,1.);}";
 v=create(35633);f=create(35632);program=make();ok=0;
 source(v,1,&vs,0);source(f,1,&fs,0);compile(v);compile(f);attach(program,v);attach(program,f);link(program);check(program,35714,&ok);
 if(ok){finishProgram=program;uPixel=uniform(program,"pixel");}
 void (*allocate)(int,U*);
 RES(allocate,GenFramebuffers);RES(bindPanel,BindFramebuffer);RES(attachPanel,FramebufferTexture2D);
 RES(checkPanel,CheckFramebufferStatus);RES(blendPanel,BlendFuncSeparate);
#undef RES
 setupSun(allocate,uniform);allocate(1,&panelFBO);if(!panelFBO)return;
 f=create(35632);program=make();ok=0;
 source(f,1,&glassFragment,0);compile(f);attach(program,v);attach(program,f);link(program);check(program,35714,&ok);
 if(ok){glassProgram=program;uGlass=uniform(program,"lens");uTexel=uniform(program,"pixel");}
}
static void surface(int kind){
 if(!shader||!opt[10])return;
 if(kind<0){activate(0);return;}
 activate(shader);set4(uTorch,torch&&page==1,kind==3||kind==4,kind==4,kind==5);
 float a=page?s.yaw-.24f-(s.chapter-4)*.076f:0;
 set4(uLight,sn(a),sn(elevation16())/cs(elevation16()),-cs(a),(s.chapter==5||s.chapter==9?.27f:s.chapter>=10?.46f:1)+bolt*.6);
 set4(uPose,kind==3||kind==4,step11,stride11,flinch11);
 set4(uProps,kind==3||kind==5?0:kind,wet,s.clock,opt[10]*(kind>=3?.15f:.42f));
}
