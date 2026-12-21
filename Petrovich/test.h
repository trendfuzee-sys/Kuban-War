#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
extern H eglGetDisplay(H),eglCreateContext(H,H,H,H),eglCreatePbufferSurface(H,H,H);
extern int eglInitialize(H,H,H),eglBindAPI(int),eglChooseConfig(H,int*,H*,int,int*),eglMakeCurrent(H,H,H,H);
extern void glReadPixels(int,int,int,int,int,int,H);
extern U glGetError(void);
static void frame(const char *name){
 syncUI();age=1;slide=sel;draw(1280,720);static B img[1280*720*3];glReadPixels(0,0,1280,720,6407,5121,img);assert(glGetError()==0);FILE *f=fopen(name,"wb");fprintf(f,"P6\n1280 720\n255\n");for(int i=719;i>=0;i--)fwrite(img+3840*i,1,3840,f);fclose(f);}
static void press(int code){tap[code]=1;update(.016);tap[code]=0;}
static void hitguards(){for(int i=0;i<16;i++)UTS[i].hp=0;}
#include "teststory.h"
#include "testopen.h"
#include "testui.h"
#include "test09.h"
#include "test10.h"
#include "test11.h"
#include "test12.h"
#include "test13.h"
#include "test14.h"
#include "test15.h"
#include "test16.h"
#include "proof17.h"
#include "test18.h"
#include "test19.h"
#include "test20.h"
#include "test21.h"
#include "test23.h"
#include "test24.h"
#include "test25.h"
#include "test32.h"
#include "test33.h"
#include "test34.h"
int main(){
 int fd=open("data",O_RDONLY);struct stat dataFile;assert(fd>=0&&!fstat(fd,&dataFile));
 assets=mmap(0,dataFile.st_size,PROT_READ,MAP_PRIVATE,fd,0);assert(assets!=MAP_FAILED);
 int city=open("district30.bin",O_RDONLY);struct stat cityData;assert(city>=0&&!fstat(city,&cityData));
 districtPack30=mmap(0,cityData.st_size,PROT_READ,MAP_PRIVATE,city,0);assert(districtPack30!=MAP_FAILED);
 H d=eglGetDisplay(0),config;int count;
 if(!eglInitialize(d,0,0)||!eglBindAPI(0x30a2))return 1;
 int attr[]={0x3033,1,0x3040,8,0x3025,24,0x3024,8,0x3023,8,0x3022,8,0x3038};
 if(!eglChooseConfig(d,attr,&config,1,&count)||!count)return 2;
 int size[]={0x3057,1280,0x3056,720,0x3038};H surf=eglCreatePbufferSurface(d,config,size),ctx=eglCreateContext(d,config,0,0);
 if(!eglMakeCurrent(d,surf,surf,ctx))return 3;
 init();frame("menu.ppm");assert(shader&&depth17);testUI();walkTest();
 for(int mode=0;mode<5;mode++)for(int k=0;k<4;k++){opt[0]=mode;storyTest(k,mode==1&&k==3);assert(diff==mode);}
 for(int j=4;j<=11;j++){char file[40];sprintf(file,"part%d.ppm",j);departure(j,0);press(j==5||j==10?'1':13);frame(file);save(1);load(1);assert(s.chapter==j);}
 navigation10();regression09();fieldTest();combatTest();skyTest();regression14();immersion15();fleetTest();preview17();roadTest18();chapterTest19();test20();musicTest21();paths23();campaign24();arsenalTest25();guardTest32();motionTest33();cuts34();puts("PASS");return 0;
}
