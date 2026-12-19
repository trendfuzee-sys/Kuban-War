// Compatibility GLSL, with fixed-function fallback when the driver declines it.
#ifdef _WIN32
extern H wglGetProcAddress(const char*);
#define resolve wglGetProcAddress
#else
extern H eglGetProcAddress(const char*);
#define resolve eglGetProcAddress
#endif
static U shader;
static int uLight,uProps;
static void (*activate)(U),(*set4)(int,float,float,float,float);
static void setupSurface(){
 U (*create)(U),(*make)(void);void (*source)(U,int,const char**,int*),(*compile)(U),(*attach)(U,U),(*link)(U),(*check)(U,U,int*);int (*uniform)(U,const char*);
#define RES(var,name) var=(void*)resolve("gl" #name);if((L)var<=3)return
 RES(create,CreateShader);RES(make,CreateProgram);RES(source,ShaderSource);RES(compile,CompileShader);
 RES(attach,AttachShader);RES(link,LinkProgram);RES(check,GetProgramiv);RES(uniform,GetUniformLocation);
 RES(activate,UseProgram);RES(set4,Uniform4f);
#undef RES
 const char *vert="#version 120\nvarying vec3 p;varying vec3 local;varying vec2 uv;varying vec4 tint;"
 "void main(){p=(gl_ModelViewMatrix*gl_Vertex).xyz;local=gl_Vertex.xyz;uv=gl_MultiTexCoord0.xy;tint=gl_Color;gl_Position=ftransform();}";
 const char *frag="#version 120\nuniform sampler2D albedo;uniform vec4 light;uniform vec4 prop;"
 "varying vec3 p;varying vec3 local;varying vec2 uv;varying vec4 tint;"
 "void main(){vec3 sampleC=texture2D(albedo,uv).rgb;vec3 base=sampleC*tint.rgb;"
 "vec3 V=normalize(-p),N=normalize(cross(dFdx(p),dFdy(p)));"
 "float bump=sampleC.g;vec3 dp=vec3(dFdx(bump),dFdy(bump),0.);N=normalize(N-dp*prop.w);"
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
 "vec3 c=base*sky*(.88+.08*N.y)*shade*(1.-.19*moisture);"
 "c+=(base*.38+min(vec3(.84),spec*F))*nl*vec3(1.,.79,.59)*light.w;"
 "c+=vec3(.28,.42,.49)*pow(1.-nv,3.)*moisture;"
 "float fog=prop.x>1.5?1.:clamp(exp(-gl_Fog.density*max(0.,-p.z)),0.,1.);"
 "gl_FragColor=vec4(mix(gl_Fog.color.rgb,c,fog),tint.a);}";
 U v=create(35633),f=create(35632),program=make();int ok=0;
 if(!v||!f||!program)return;
 source(v,1,&vert,0);source(f,1,&frag,0);compile(v);compile(f);attach(program,v);attach(program,f);link(program);check(program,35714,&ok);
 if(!ok)return;
 shader=program;uLight=uniform(shader,"light");uProps=uniform(shader,"prop");
}
static void surface(int kind){
 if(!shader||!opt[10])return;
 if(kind<0){activate(0);return;}
 activate(shader);
 float a=page?s.yaw-.24f:0;
 set4(uLight,sn(a),.4,-cs(a),(s.chapter==5||s.chapter==9?.27f:s.chapter>=10?.46f:1)+bolt*.6);
 set4(uProps,kind,wet,s.clock,opt[10]*.49f);
}
