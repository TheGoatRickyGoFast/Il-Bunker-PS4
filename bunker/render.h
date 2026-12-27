#define S 256
static uint32_t tx[8][S*S],low[320*180],tmp[320*180],rw[W*H],mip[8][4][S*S];static uint8_t vg[W*H],LR[256],LG[256],LB[256];
static float lm[224][240][3];
static float noise(float x,float y){int i=x,j=y;float u=x-i,v=y-j;
#define R_(a,b) ((float)(((((a)&1023)*374761393u+((b)&1023)*668265263u)^0x5bf03635u)*1274126177u>>24)/255)
return (R_(i,j)*(1-u)+R_(i+1,j)*u)*(1-v)+(R_(i,j+1)*(1-u)+R_(i+1,j+1)*u)*v;}
static uint32_t rgb(float r,float g,float b,int a){r=r<0?0:r>255?255:r;g=g<0?0:g>255?255:g;b=b<0?0:b>255?255:b;return (uint32_t)a<<24|(int)r<<16|(int)g<<8|(int)b;}
static inline uint32_t mix_(uint32_t a,uint32_t b,uint32_t f){return((((a&0xff00ff)*(256-f)+(b&0xff00ff)*f)>>8)&0xff00ff)|((((a>>8)&0xff00ff)*(256-f)+((b>>8)&0xff00ff)*f)&0xff00ff00);}
static const float LAMP[9][2]={{2.5,2},{9,2},{12.5,5.5},{3.5,5.5},{11,5.5},{3.5,10.5},{6.5,12.5},{13.5,9},{10.5,12.5}};
static const float BOX[][7]={/*x0,y0,x1,y1,z0,z1,tex*/{3.65,1.1,3.95,1.5,0,.28,5},{3.68,1.52,3.95,1.85,0,.2,5},{3.7,1.15,3.92,1.42,.28,.45,5},{9.05,1.05,9.55,1.3,0,.75,6},{5.05,5.05,5.35,5.35,0,.3,5},{13.7,5.1,13.95,5.9,0,.8,6},{1.05,8.1,1.25,8.7,0,.7,6},{10.1,6.05,10.45,6.35,0,.25,5},{7.7,12.05,8.3,12.25,0,.6,6},{1.4,2.4,1.6,2.6,0,.2,5}};
#define NB 10
static int open_(float x,float y){int c=x,r=y;return r>=0&&r<14&&c>=0&&c<15&&MAP[r][c]=='.';}
void init(void){for(int i=0;i<256;i++){float a=i*1.08f+3,b=i*.97f,c=i*.89f+2;LR[i]=a>255?255:a;LG[i]=b;LB[i]=c;}for(int y=0;y<H;y++)for(int x=0;x<W;x++){float a=(x-W/2)/(float)W,b=(y-H/2)/(float)H;vg[y*W+x]=255*(1-.8f*(a*a+b*b));}for(int t=0;t<8;t++)for(int y=0;y<S;y++)for(int x=0;x<S;x++){float n=noise(x/32.f,y/32.f+t*7),f=noise(x/6.f,y/6.f),gr=(rand()%7)-3;float r,g,b;int a=60;
 int ex=x%128,ey=y%(t==3?128:192),edge=ex<4||ey<4,hi=ex==4||ey==4,bolt=(ex-14)*(ex-14)+(ey-14)*(ey-14)<20||(ex-114)*(ex-114)+(ey-14)*(ey-14)<20;
 float v=62+n*34+f*14+gr;r=v*1.04;g=v*.94;b=v*.86;
 if(edge){r*=.35;g*=.35;b*=.35;a=0;}if(hi||bolt){r+=45;g+=38;b+=32;a=150;}
 float rust=noise(x/40.f+9,y/90.f+t)*.7+f*.3;if(rust>.58&&t!=4){float k=(rust-.58)*3;if(k>1)k=1;r+=(92-r)*k*.75f;g+=(46-g)*k*.75f;b+=(22-b)*k;a=20;}
 if(0){r+=18;g+=16;b+=14;a=170;}
 if(t==0&&y>200&&(x/10)%2){r*=.55;g*=.55;b*=.55;}
 if(t==1||t==2){if(x<14||x>241||(y>118&&y<134)){int s=((x+y)/16)%2;r=s?170:25;g=s?120:22;b=20;}else if(t==2){r*=1.5;g*=.5;b*=.45;}}
 if(t==3){a=noise(x/50.f,y/50.f)>.52?190:40;r*=.6;g*=.6;b*=.6;if((x>60&&x<68)||(x>188&&x<196)){r*=.4;g*=.4;b*=.4;}
  if(noise(x/28.f+3,y/28.f+8)>.72){r=60+f*20;g=8;b=6;a=170;}}
 if(t==4){int sx=x%128,sy=y%80;if(y>20&&y<180&&sx>10&&sx<118&&sy>24&&sy<76){int ln=(sy/7)%2&&noise(x/4.f,y/7*9.f)>.45;r=ln?255:175+f*30;g=ln?190:88+f*20;b=ln?140:55;if(y%3==0){r*=.8;g*=.8;b*=.8;}a=255;}}
 if(t==5){int br=x<22||x>233||y<22||y>233||abs(x-y)<10;r=(br?95:62)+gr+f*20;g=(br?82:66)+gr+f*18;b=(br?52:42)+gr+f*10;}
 if(t==6){r*=.42;g*=.62;b*=.68;if(y%64<5||ex<6){r*=.4;g*=.4;b*=.4;}if(x%128>50&&x%128<78&&y%64>28&&y%64<36){r=150;g=130;b=100;a=180;}}
 if(t==7){int p=(x%64)-32;if(abs(p)<12){float s=1.5f-abs(p)/12.f;r*=s;g*=s*.95;b*=s*.9;}else{r*=.45;g*=.45;b*=.45;}}
 tx[t][y*S+x]=rgb(r,g,b,a);}
 /* carte sul pavimento */
 for(int k=0;k<14;k++){int cx=rand()%200+20,cy=rand()%200+20;float an=(rand()%628)/100.f,c=cosf(an),s=sinf(an);for(int v=-13;v<=13;v++)for(int u=-10;u<=10;u++){int x=cx+u*c-v*s,y=cy+u*s+v*c;if(x>=0&&x<S&&y>=0&&y<S){int l=v%5==0&&abs(u)<7?70:130+(rand()%12);tx[3][y*S+x]=rgb(l,l*.92,l*.78,30);}}}
 for(int t=0;t<8;t++){memcpy(mip[t][0],tx[t],sizeof tx[t]);for(int l=1;l<4;l++){int n=S>>l;for(int y=0;y<n;y++)for(int x=0;x<n;x++){uint32_t*p=&mip[t][l-1][y*2*n*2+x*2];mip[t][l][y*n+x]=mix_(mix_(p[0],p[1],128),mix_(p[2*n],p[2*n+1],128),128);}}}
 for(int j=0;j<224;j++)for(int i=0;i<240;i++){float x=(i+.5f)/16,y=(j+.5f)/16,*o=lm[j][i];o[0]=o[1]=o[2]=0;
  for(int l=0;l<0;l++){float a=LAMP[l][0]-x,b=LAMP[l][1]-y,d=sqrtf(a*a+b*b);if(d>4)continue;int vis=1;for(float s=.12f;s<d;s+=.12f)if(!open_(x+a*s/d,y+b*s/d)&&open_(x,y)){vis=0;break;}if(!vis)continue;float k=(1-d/4);k=k*k*1.5f/(1+d*d*.5f);int red=l==2||l==6;o[0]+=k*1.1f;o[1]+=k*(red?.18f:.55f);o[2]+=k*(red?.12f:.27f);}}}
static float dx,dy,qx,qy;static int hz,RW=800,RH=450;
static inline uint32_t smp(int t,float u,float v,float texels){int l=texels>6?3:texels>3?2:texels>1.5f?1:0,n=S>>l,m=n-1;float x=u*n-.5f+n*64,y=v*n-.5f+n*64;int i=x,j=y,fx=(x-i)*256,fy=(y-j)*256;const uint32_t*p=mip[t][l],*a=p+(j&m)*n,*b=p+((j+1)&m)*n;return mix_(mix_(a[i&m],a[(i+1)&m],fx),mix_(b[i&m],b[(i+1)&m],fx),fy);}
static float vig(int x,int y){float a=(x-RW/2)/(RW*.33f*wide),b=(y-RH/2)/(RH*.5f),q=1-a*a-b*b;return q<0?0:q*(2-q);}
/* luce = lampade precalcolate + cono della torcia + riflesso lucido */
static uint32_t shade(uint32_t c,float wx,float wy,float d,int x,int y,float k){int a=c>>24;
 int i=wx*16,j=wy*16;i=i<0?0:i>239?239:i;j=j<0?0:j>223?223:j;const float*L=lm[j][i];float q=vig(x,y),t=(lit?lum*1.45f*q:0)/(1+d*d*.4f),sp=t*q*q*a*.45f;
 float r=((c>>16)&255)*(L[0]+t)*k+sp,g=((c>>8)&255)*(L[1]+t*.92f)*k+sp*.85f,b=(c&255)*(L[2]+t*.8f)*k+sp*.7f;
 float f=1/(1+d*d*.012f);return rgb(r*f,g*f,b*f,0);}
static void column(int x){float c=2.f*x/RW-1,rx=dx+qx*c,ry=dy+qy*c,P=(RW*.5f/FK),ddx=fabsf(1/rx),ddy=fabsf(1/ry);int mx=px,my=py,sx=rx<0?-1:1,sy=ry<0?-1:1,side=0;float ax=(rx<0?px-mx:mx+1-px)*ddx,ay=(ry<0?py-my:my+1-py)*ddy;char m='.';
 while(m=='.'){if(ax<ay){ax+=ddx;mx+=sx;side=0;}else{ay+=ddy;my+=sy;side=1;}m=mx<0||my<0||mx>14||my>13?'#':MAP[my][mx];if(m=='D'&&door)m='.';}
 float d=side?ay-ddy:ax-ddx;if(d<.05f)d=.05f;zb[x]=d;float hx=px+d*rx,hy=py+d*ry,u=side?hx:hy;u-=floorf(u);int hh=P/d,top=hz-hh/2,bot=top+hh,t=m=='D'?1:m=='E'?2:(mx*3+my)%7==0?4:0;
 float ex=hx-rx*.06f,ey=hy-ry*.06f;
 for(int y=top<0?0:top;y<bot&&y<RH;y++){float v=(float)(y-top)/hh,ao=(v>.82f?1-(v-.82f)*3:1)*(v<.18f?.55f+v*2.5f:1)*(side?.82f:1);rw[y*RW+x]=shade(smp(t,u,v,(float)S/(hh+1)),ex,ey,d,x,y,ao);}
 for(int y=bot<0?0:bot;y<RH;y++){float fd=.5f*P/(y-hz>0?y-hz:1),wx=px+fd*rx,wy=py+fd*ry;uint32_t tc=smp(3,wx,wy,fd*S*2/P),col=shade(tc,wx,wy,fd,x,y,1);
  int my_=2*bot-y-1,a=tc>>24;if(a>100&&my_>=0&&my_<RH){uint32_t s=rw[my_*RW+x];float k=(a-100)/260.f;col=rgb(((col>>16)&255)+((s>>16)&255)*k,((col>>8)&255)+((s>>8)&255)*k,(col&255)+(s&255)*k,0);}rw[y*RW+x]=col;}
 for(int y=0;y<top&&y<RH;y++){float fd=.5f*P/(hz-y),wx=px+fd*rx,wy=py+fd*ry;rw[y*RW+x]=shade(smp(7,wx,wy,fd*S*2/P),wx,wy,fd,x,y,.6f);}
 /* oggetti 3D, dal piu lontano */
 float ti[NB+4],to[NB+4],z0[NB+4],z1[NB+4];int tt[NB+4],sd[NB+4],n=0;
 for(int i=0;i<NB;i++){float b[7];if(i<NB)memcpy(b,BOX[i],sizeof b);float a=(b[0]-px)/rx,e=(b[2]-px)/rx,f=(b[1]-py)/ry,g=(b[3]-py)/ry,nx=a<e?a:e,ny=f<g?f:g,fx=a<e?e:a,fy=f<g?g:f,in=nx>ny?nx:ny,out=fx<fy?fx:fy;if(in>=out||in<.05f||in>d)continue;
  int p=n++;while(p&&ti[p-1]<in){ti[p]=ti[p-1];to[p]=to[p-1];z0[p]=z0[p-1];z1[p]=z1[p-1];tt[p]=tt[p-1];sd[p]=sd[p-1];p--;}ti[p]=in;to[p]=out;z0[p]=b[4];z1[p]=b[5];tt[p]=b[6];sd[p]=ny>nx;}
 for(int i=0;i<n;i++){float t0=ti[i],hx2=px+t0*rx,hy2=py+t0*ry,w=sd[i]?hx2:hy2;w=(w-floorf(w))*3;w-=floorf(w);int a=hz+(.5f-z1[i])*P/t0,b=hz+(.5f-z0[i])*P/t0;
  if(z1[i]<.5f){int c2=hz+(.5f-z1[i])*P/to[i];for(int y=c2<0?0:c2;y<a&&y<RH;y++){float fd=(.5f-z1[i])*P/(y-hz>0?y-hz:1);rw[y*RW+x]=tt[i]>7?0xffffd890:shade(smp(tt[i],w,y*3.f/S,1),px,py,fd,x,y,1.25f);}}
  for(int y=a<0?0:a;y<b&&y<RH;y++){float v=(float)(y-a)/(b-a);rw[y*RW+x]=tt[i]==8?0xffffc860:tt[i]==9?0xff40ff70:shade(smp(tt[i],w,v*.996f,(float)S/(b-a+1)),hx2-rx*.1f,hy2-ry*.1f,t0,x,y,(sd[i]?.8f:1)*(v>.85f?.6f:1));}}}
static void post(int y0,int y1){for(int y=y0;y<y1;y++){int v=y*(RH-1)*256/H,j=v>>8,fy=v&255,by=y/4<179?y/4:178;const uint32_t*p=rw+j*RW,*q=p+RW;for(int x=0;x<W;x++){int u=x*(RW-1)*256/W,i=u>>8,fx=u&255;uint32_t c=mix_(mix_(p[i],p[i+1],fx),mix_(q[i],q[i+1],fx),fy),g=low[by*320+x/4];int k=vg[y*W+x];if(bw){uint32_t m=(((c>>16)&255)+((c>>8)&255)*2+(c&255))>>2;c=m*0x10101;}if(grain){int z=(int)((x*1103u+y*2903u+(uint32_t)(played*997))*2654435761u>>24)%grain-grain/2;k+=z;k=k<0?0:k>255?255:k;}
 int rr=((c>>16)&255)+((g>>16)&255),gg=((c>>8)&255)+((g>>8)&255),bb=(c&255)+(g&255);rr=(rr>255?255:rr)*k>>8;gg=(gg>255?255:gg)*k>>8;bb=(bb>255?255:bb)*k>>8;fb[y*W+x]=0xff000000|LR[rr]<<16|LG[gg]<<8|LB[bb];}}}
static int job,par=1;static volatile int gen,done[8];
static void part(int id){if(job==0)for(int x=id;x<RW;x+=par)column(x);else post(H*id/par,H*(id+1)/par);}
void worker(int id){int seen=0;for(;;){while(__atomic_load_n(&gen,__ATOMIC_ACQUIRE)==seen)nap();seen=gen;part(id);__atomic_store_n(&done[id],seen,__ATOMIC_RELEASE);}}
void threads(int n){par=n;}
static void run(int j){job=j;int g=__atomic_add_fetch(&gen,1,__ATOMIC_RELEASE);part(0);for(int i=1;i<par;i++)while(__atomic_load_n(&done[i],__ATOMIC_ACQUIRE)!=g)nap();}
static void add(int x,int y,float r,float g,float b){uint32_t*p=&low[y*320+x],c=*p;*p=rgb(((c>>16)&255)+r,((c>>8)&255)+g,(c&255)+b,0);}
static void world(void){static const int RS[4][2]={{512,288},{640,360},{800,450},{960,540}};RW=RS[(rfix?rfix-1:res)&3][0];RH=RS[(rfix?rfix-1:res)&3][1];dx=cosf(yaw);dy=sinf(yaw);qx=-dy*FK;qy=dx*FK;hz=RH/2+pitch*RH/360;run(0);TG=rw;TW=RW;TH=RH;
 if(!torch)bill(1,1.5,2.5,.27,.09,1,0);if(torch&&!key)bill(2,3.5,7.5,.06,.09,.6,0);if(!fuse)bill(3,12.5,2.5,.14,.09,1,0);if(rd<=0)bill(4,12.5,10.15,.03,.13,.35,0);bill(5,1.08,12.5,.48,.17,1,power);bill(6,12.92,12.8,.46,.09,1,power);TG=fb;TW=W;TH=H;
 for(int y=0;y<180;y++)for(int x=0;x<320;x++){uint32_t c=rw[y*RH/180*RW+x*RW/320];int r=(c>>16)&255;low[y*320+x]=r>150?rgb((r-150)*.9f,(((c>>8)&255)-60)*.45f,((c&255)-50)*.35f,0):0;}
 /* lampade e fasci di luce nell'aria */
 for(int l=0;l<0;l++){float a=LAMP[l][0]-px,b=LAMP[l][1]-py,z=a*dx+b*dy,s=-a*dy+b*dx;if(z<.3f||z>7)continue;float P=(160/FK);int cx=160+s/z*P,cy=hz*180/RH-.42f*P/z,R=.55f*P/z;if(cx<0||cx>=320||z>zb[cx*RW/320]+.3f)continue;if(R>110)R=110;int red=l==2||l==6;
  for(int y=cy-4;y<cy+R*2;y++){if(y<0||y>=180)continue;float v=(y-cy)/(R*2.f),w=4+(v>0?v*R:0);for(int x=cx-w;x<=cx+w;x++){if(x<0||x>=320)continue;float e=1-fabsf(x-cx)/w,k=e*e*(1-(v>0?v:0))*55;if(abs(x-cx)<4&&abs(y-cy)<3)k=230;add(x,y,k,k*(red?.15f:.55f),k*(red?.1f:.25f));}}}
 for(int p=0;p<3;p++){for(int y=0;y<180;y++)for(int x=2;x<318;x++){uint32_t*s=&low[y*320+x-2];tmp[y*320+x]=((s[0]>>2)&0x3f3f3f)+((s[1]>>2)&0x3f3f3f)+((s[3]>>2)&0x3f3f3f)+((s[4]>>2)&0x3f3f3f);}
  for(int y=2;y<178;y++)for(int x=0;x<320;x++){uint32_t*s=&tmp[y*320+x];low[y*320+x]=((s[-640]>>2)&0x3f3f3f)+((s[-320]>>2)&0x3f3f3f)+((s[320]>>2)&0x3f3f3f)+((s[640]>>2)&0x3f3f3f);}}
 run(1);}
