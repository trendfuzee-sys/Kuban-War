#define main originalmain
#include "jass.c"
#undef main
static uint32_t report(jass_t *j){
 printf("%d\n",jass_checkinteger(j,1));
 return 0;
}
int main(int argc,char **argv){
 static const jassModule_t api[]={{"Report",report},{NULL,NULL}};
 jassHost_t host=make_host();host.natives=api;jass_sethost(&host);
 jass_t *j=jass_newstate();
 if(argc!=2||do_file(j,argv[1]))return 1;
 jass_callbyname(j,"Check",false);
 jass_close(j);return 0;
}
