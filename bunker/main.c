#include "game.h"
#include <orbis/libkernel.h>
#include <orbis/VideoOut.h>
#include <orbis/AudioOut.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <orbis/SystemService.h>
void nap(void){sceKernelUsleep(100);}
static void*entry(void*p){worker((int)(intptr_t)p);return 0;}
static void*sound_(void*p){static short b[2][512];int h=(int)(intptr_t)p,c=0;for(;;){audio_fill(b[c],256);sceAudioOutOutput(h,b[c]);c^=1;}return 0;}
static float axis(int v){float f=(v-128)/127.f;return fabsf(f)<.05f?0:f;}
int main(void){
 int video=sceVideoOutOpen(ORBIS_VIDEO_USER_MAIN,ORBIS_VIDEO_OUT_BUS_MAIN,0,0);
 size_t one=(1280*720*4+0x1fffff)&~0x1fffff,size=one*2;off_t off=0;void*mem=0,*buf[2];
 sceKernelAllocateDirectMemory(0,sceKernelGetDirectMemorySize(),size,0x200000,3,&off);
 sceKernelMapDirectMemory(&mem,size,0x33,0,off,0x200000);
 buf[0]=mem;buf[1]=(char*)mem+one;
 OrbisVideoOutBufferAttribute at;sceVideoOutSetBufferAttribute(&at,0x80000000,1,0,1280,720,1280);
 sceVideoOutRegisterBuffers(video,0,buf,2,&at);sceVideoOutSetFlipRate(video,0);
 int user=0;sceUserServiceInitialize(0);sceUserServiceGetInitialUser(&user);scePadInit();int pad=scePadOpen(user,0,0,0);
 init();sceAudioOutInit();{int h=sceAudioOutOpen(0xff,0,0,256,48000,1);static OrbisPthread at_;if(h>0)scePthreadCreate(&at_,0,sound_,(void*)(intptr_t)h,"audio");}{int n=1;static OrbisPthread th[6];for(int i=1;i<6;i++){if(scePthreadCreate(&th[i],0,entry,(void*)(intptr_t)i,"render")!=0)break;scePthreadSetaffinity(th[i],1u<<i);n++;}threads(n);nth=n;}int cur=0,prev=0;long n=0;uint64_t t0=sceKernelGetProcessTime();
 for(;;){
  OrbisPadData d;memset(&d,0,sizeof d);In in={0};
  if(scePadReadState(pad,&d)==0&&d.connected){unsigned b=d.buttons;
   #define K(o,m) if(b&(o))in.held|=(m);
   K(ORBIS_PAD_BUTTON_UP,UP)K(ORBIS_PAD_BUTTON_DOWN,DOWN)K(ORBIS_PAD_BUTTON_LEFT,LEFT)K(ORBIS_PAD_BUTTON_RIGHT,RIGHT)K(ORBIS_PAD_BUTTON_CROSS,CROSS)K(ORBIS_PAD_BUTTON_CIRCLE,CIRCLE)K(ORBIS_PAD_BUTTON_SQUARE,SQUARE)K(ORBIS_PAD_BUTTON_L1,L1)K(ORBIS_PAD_BUTTON_R1,R1)K(ORBIS_PAD_BUTTON_OPTIONS,OPT)K(ORBIS_PAD_BUTTON_L3,L3)K(ORBIS_PAD_BUTTON_TRIANGLE,TRI)
   in.lx=axis(d.leftStick.x);in.ly=axis(d.leftStick.y);in.rx=axis(d.rightStick.x);in.ry=axis(d.rightStick.y);}
  in.hit=in.held&~prev;prev=in.held;static int seeded;if(!seeded&&in.hit){srand((unsigned)sceKernelGetProcessTime());seeded=1;}
  uint64_t t=sceKernelGetProcessTime();float dt=(t-t0)/1e6f;t0=t;if(dt>.1f)dt=.1f;
  uint64_t w0=sceKernelGetProcessTime();if(!frame(in,dt))break;
  {static int slow,fast,cnt;static float acc;float ms=(sceKernelGetProcessTime()-w0)/1000.f;if(ms>14.5f){slow++;fast=0;}else if(ms<8){fast++;slow=0;}else slow=fast=0;if(slow>5&&res>0){res--;slow=0;}if(fast>120&&res<3){res++;fast=0;}acc+=dt;if(++cnt>=30){fps=cnt/acc+.5f;cnt=0;acc=0;}}
  uint32_t*o=buf[cur];memcpy(o,fb,sizeof fb);
  sceVideoOutSubmitFlip(video,cur,ORBIS_VIDEO_OUT_FLIP_VSYNC,n++);
  while(sceVideoOutIsFlipPending(video)>0)sceKernelUsleep(1000);
  cur^=1;
 }
 sceSystemServiceLoadExec("exit",0);return 0;}
