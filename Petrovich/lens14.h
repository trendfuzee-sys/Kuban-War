typedef struct {float curvature,scanline_intensity,aberration,vignette,glow;} Lens14;
static const Lens14 glass={-.014f,.009f,.20f,.062f,.020f};
static U glassProgram,panelFBO;
static int uGlass,uTexel,flatUI;
static void (*bindPanel)(U,U),(*attachPanel)(U,U,U,U,int),(*blendPanel)(U,U,U,U);
static U (*checkPanel)(U);
static void mapPointer(int *x,int *y){
 if(!glassProgram||flatUI)return;
 float u=(*x-640)/640.f,v=(*y-360)/360.f;
 float k=(1+glass.curvature*(u*u+v*v))/(1+2*glass.curvature);
 *x=640.5f+640*u*k;*y=360.5f+360*v*k;
}
static const char *glassFragment=
 "#version 120\nvarying vec2 t;uniform sampler2D pane;uniform vec4 lens;uniform vec4 pixel;"
 "void main(){vec2 p=t*2.-1.;float r2=dot(p,p);vec2 uv=.5+.5*p*(1.+lens.x*r2)/(1.+2.*lens.x);"
 "vec4 a=texture2D(pane,uv);vec2 shift=p*pixel.xy*lens.z*r2;"
 "a.r=mix(a.r,texture2D(pane,uv+shift).r,.56);a.b=mix(a.b,texture2D(pane,uv-shift).b,.56);"
 "vec2 d=pixel.xy*1.6;vec3 glow=texture2D(pane,uv+d).rgb+texture2D(pane,uv-d).rgb;"
 "glow+=texture2D(pane,uv+vec2(d.x,-d.y)).rgb+texture2D(pane,uv+vec2(-d.x,d.y)).rgb;"
 "a.rgb*=1.-lens.w*r2*.5-lens.y*(.5+.5*cos(gl_FragCoord.y*2.0944));"
 "gl_FragColor=vec4(a.rgb+glow*pixel.z*.25,a.a);}";
