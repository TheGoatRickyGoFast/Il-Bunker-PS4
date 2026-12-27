#include "font.h"
static int lit,grain,bw,rfix;static float FK=.667f,wide=1,sfx=1,ambv=1;static float played,endt,vol=.7f;static uint32_t*TG=fb;static int TW=W,TH=H;static float TZ=-1,zb[W];static int zs=1;
static void px_(int x,int y,uint32_t c,float a){if(x<0||y<0||x>=TW||y>=TH||a<=0||(TZ>0&&zb[x]<TZ))return;if(a>1)a=1;uint32_t o=TG[y*TW+x];int k=a*256;
 TG[y*TW+x]=0xff000000|((((c&0xff00ff)*k+(o&0xff00ff)*(256-k))>>8)&0xff00ff)|((((c&0xff00)*k+(o&0xff00)*(256-k))>>8)&0xff00);}
static uint32_t mul_(uint32_t c,float l){if(l<0)l=0;int r=((c>>16)&255)*l,g=((c>>8)&255)*l,b=(c&255)*l;return (r>255?255:r)<<16|(g>255?255:g)<<8|(b>255?255:b);}
static void rect(int x,int y,int w,int h,uint32_t c){x*=2;y*=2;w*=2;h*=2;for(int j=y<0?0:y;j<y+h&&j<H;j++)for(int i=x<0?0:x;i<x+w&&i<W;i++)fb[j*W+i]=c|0xff000000;}
static void text(const char*s,int cx,int y,int k,uint32_t c){char t[64];int n=0,w=0;for(;s[n]&&n<63;n++){char q=s[n];if(n&&q>='A'&&q<='Z'&&k<5)q+=32;t[n]=q;w+=ADV[q-32];}
 float sc=k*19/48.f;float x=cx*2-w*sc/2,y0=y*2-4*k;
 for(int i=0;i<n;i++){const unsigned char*g=GL+(t[i]-32)*48*60;for(int pass=0;pass<2;pass++)for(int j=0;j<60*sc;j++)for(int u=0;u<48*sc;u++){int a=g[(int)(j/sc)*48+(int)(u/sc)];if(a)px_((int)x+u+(pass?0:2),(int)y0+j+(pass?0:2),pass?c:0,a/255.f);}x+=ADV[t[i]-32]*sc;}}
/* forma arrotondata con volume */
static void seg(float ax,float ay,float bx,float by,float r,uint32_t c){float dx=bx-ax,dy=by-ay,L=dx*dx+dy*dy+1e-4f;for(int y=fminf(ay,by)-r-1;y<=fmaxf(ay,by)+r+1;y++)for(int x=fminf(ax,bx)-r-1;x<=fmaxf(ax,bx)+r+1;x++){float t=((x-ax)*dx+(y-ay)*dy)/L;t=t<0?0:t>1?1:t;float ex=x-ax-dx*t,ey=y-ay-dy*t,d=sqrtf(ex*ex+ey*ey);if(d>r+.7f)continue;float n=d/r,h=(ex*.5f+ey)/r;px_(x,y,mul_(c,(1.15f-.45f*n*n)-.3f*h),r+.7f-d);}}
static void box_(float x0,float y0,float w,float h,uint32_t c){for(int y=y0;y<y0+h;y++)for(int x=x0;x<x0+w;x++){int edge=x<x0+w*.05f||y<y0+h*.05f?1:x>x0+w*.95f||y>y0+h*.95f?2:0;px_(x,y,mul_(c,(1.15f-.35f*(y-y0)/h)*(edge==1?1.35f:edge==2?.55f:1)),1);}}
/* 1 torcia, 2 chiave, 3 fusibile, 4 foglio, 5 quadro, 6 tastierino */
static void icon(int id,float cx,float cy,float s,float l,float sq,int on){
#define X(a) (cx+(a)*s)
#define Y(a) (cy+(a)*s*sq)
#define SG(a,b,c,d,r,col) seg(X(a),Y(b),X(c),Y(d),(r)*s,mul_(col,l))
#define BX(a,b,w,h,col) box_(X(a),Y(b),(w)*s,(h)*s*sq,mul_(col,l))
 if(id==1){SG(-.75f,.5f,.15f,-.1f,.17f,0x3a3d44);for(int i=0;i<4;i++)SG(-.6f+i*.13f,.4f-i*.087f,-.58f+i*.13f,.386f-i*.087f,.185f,0x1c1e22);SG(.2f,-.13f,.5f,-.33f,.27f,0xa8adb6);SG(.56f,-.37f,.6f,-.4f,.25f,0x55585f);SG(.62f,-.41f,.64f,-.42f,.18f,0xffefb0);SG(-.15f,-.08f,-.08f,-.12f,.07f,0xc0392b);}
 else if(id==2){SG(-.55f,0,-.55f,0,.34f,0xd9a930);SG(-.55f,0,-.55f,0,.15f,0x2a1d08);SG(-.25f,0,.75f,0,.09f,0xd9a930);SG(.5f,.05f,.5f,.32f,.07f,0xc4951f);SG(.7f,.05f,.7f,.38f,.07f,0xc4951f);SG(.6f,.05f,.6f,.2f,.06f,0xc4951f);}
 else if(id==3){SG(-.4f,.25f,.4f,-.25f,.23f,0xe6e0cf);SG(-.62f,.39f,-.42f,.262f,.26f,0xb9bec6);SG(.42f,-.262f,.62f,-.39f,.26f,0xb9bec6);SG(-.2f,.12f,.2f,-.12f,.05f,0xc0392b);}
 else if(id==4){BX(-.6f,-.8f,1.2f,1.6f,0xd9d0b4);for(int i=0;i<6;i++)BX(-.45f,-.55f+i*.2f,i%3==2?.55f:.9f,.05f,0x5a5348);SG(.25f,.5f,.35f,.55f,.12f,0x7a1510);}
 else if(id==5){BX(-.75f,-1,1.5f,2,0x66706a);BX(-.55f,-.7f,1.1f,1.1f,0x262a28);BX(-.3f,-.4f,.12f,.5f,0xb9bec6);BX(.2f,-.4f,.12f,.5f,0xb9bec6);if(on){BX(-.18f,-.28f,.38f,.26f,0xe6e0cf);}SG(0,.62f,0,.62f,.13f,on?0x35e060:0xe03020);for(int i=0;i<6;i++)BX(-.7f+i*.24f,-.95f,.12f,.14f,0xd9a930);}
 else{BX(-.65f,-1,1.3f,2,0x4a4f57);BX(-.45f,-.82f,.9f,.4f,on?0x58e090:0x1a201c);for(int i=0;i<12;i++)SG(-.33f+i%3*.33f,-.15f+i/3*.3f,-.33f+i%3*.33f,-.15f+i/3*.3f,.11f,0xc9ced6);}
}
static void held(float x,float y){seg(x+130,y+200,x+45,y+80,62,0x9a6a50);
 for(int i=0;i<=20;i++){float t=i/20.f;seg(x+75-190*t,y+110-190*t,x+65-190*t,y+100-190*t,48-16*t,i>5&&i<12&&i%2?0x17181b:0x34373e);}
 seg(x-115,y-80,x-160,y-125,46,0x9298a2);seg(x-160,y-125,x-168,y-133,49,0x55585f);
 if(lit)seg(x-198,y-124,x-148,y-180,9,0xffe9b0);
 seg(x+75,y+90,x+5,y+75,23,0xa8765a);seg(x+55,y+55,x,y+25,20,0xa8765a);}
