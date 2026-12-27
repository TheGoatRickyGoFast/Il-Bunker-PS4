#include "game.h"
uint32_t fb[W*H];
static const char*MAP[]={"###############","#...#.....#...#","#...#.....#...#","#...#..#..#...#","##.##..#..##D##","#......#......#","#.####...####.#","#.#..#...#....#","#.#..#...#.##.#","#.#.##.#.#.##.#","#......#...#..#","#####.###..####","#............E#","###############"};
#include "ui.h"
static float px,py,yaw,pitch,idle,flash,sens=1,lum=1.4f;
static int scr,back,sel,torch,key,door,fuse,power,slot,inv[3],code[4],dig[4];
static int reading,showfps=1;static float rd,walk;int fps,res=1,nth=1;
static void reset(void){px=1.5f;py=1.5f;yaw=1.5708f;pitch=-60;torch=key=door=fuse=power=slot=0;reading=0;rd=0;flash=0;played=0;idle=0;memset(inv,0,sizeof inv);memset(dig,0,sizeof dig);for(int i=0;i<4;i++)code[i]=rand()%10;}
static const float BOXES[10][4]={{3.65,1.1,3.95,1.5},{3.68,1.52,3.95,1.85},{3.7,1.15,3.92,1.42},{9.05,1.05,9.55,1.3},{5.05,5.05,5.35,5.35},{13.7,5.1,13.95,5.9},{1.05,8.1,1.25,8.7},{10.1,6.05,10.45,6.35},{7.7,12.05,8.3,12.25},{1.4,2.4,1.6,2.6}};
static char cell(float x,float y){int c=x,r=y;if(r<0||r>13||c<0||c>14)return'#';char m=MAP[r][c];if(m=='D'&&door)return'.';if(m=='.')for(int i=0;i<10;i++)if(x>BOXES[i][0]&&x<BOXES[i][2]&&y>BOXES[i][1]&&y<BOXES[i][3])return'#';return m;}
static void bill(int id,float x,float y,float h,float size,float sq,int on){float a=x-px,b=y-py,z=a*cosf(yaw)+b*sinf(yaw),q=-a*sinf(yaw)+b*cosf(yaw);if(z<.2f)return;float P=(TW*.5f/FK),d=sqrtf(a*a+b*b);float s=size*P/z;if(s>TW)return;TZ=z-.1f;float sx=q/z/FK,l=lit&&fabsf(sx)<.75f?(1-sx*sx*1.7f)*1.3f/(1+d*d*.3f):0;if(id==1&&!torch&&l<.3f)l=.3f;
 icon(id,TW/2+q/z*P,TH/2+pitch*TH/360+(.5f-h)*P/z,s,l,sq,on);TZ=-1;}
#include "render.h"
#include "extra.h"
static int near_(float x,float y){float a=x-px,b=y-py,d=sqrtf(a*a+b*b);return d<1.15f&&(a*cosf(yaw)+b*sinf(yaw))/(d+.001f)>.6f;}
static void give(int it){for(int i=0;i<3;i++)if(!inv[i]){inv[i]=it;return;}}
static void drop(void){inv[slot]=0;}
static const char*act(int use){
if(!torch&&near_(1.5f,2.5f)){if(use){torch=1;give(1);idle=0;}return"PER PRENDERE LA TORCIA";}
if(torch&&!key&&near_(3.5f,7.5f)){if(use){key=1;give(2);idle=0;}return"PER PRENDERE LA CHIAVE";}
if(!door&&near_(12.5f,4.5f)){if(inv[slot]!=2)return"PORTA CHIUSA: SELEZIONA LA CHIAVE";if(use){door=1;drop();idle=0;snd(2);}return"PER APRIRE LA PORTA";}
if(door&&!fuse&&near_(12.5f,2.5f)){if(use){fuse=1;give(3);idle=0;}return"PER PRENDERE IL FUSIBILE";}
if(!power&&near_(1.2f,12.5f)){if(inv[slot]!=3)return"QUADRO SPENTO: SELEZIONA IL FUSIBILE";if(use){power=1;drop();idle=0;}return"PER INSERIRE IL FUSIBILE";}
if(near_(12.5f,10.1f)){if(use)reading=1;return"PER LEGGERE IL FOGLIO";}
if(near_(13,12.5f)){if(!power)return"TASTIERINO SENZA CORRENTE";if(use)scr=4;return"PER USARE IL TASTIERINO";}
return 0;}
static const char*hint(void){return!torch?"LA TORCIA E DAVANTI ALLA PARTENZA":!key?"LA CHIAVE E NEL CORRIDOIO A OVEST":!door?"APRI LA PORTA DI LEGNO A EST":!fuse?"IL FUSIBILE E OLTRE LA PORTA DI LEGNO":!power?"IL QUADRO E A OVEST NEL CORRIDOIO SUD":"LEGGI IL FOGLIO A EST E APRI LA PORTA ROSSA";}
static void menu(const char*title,const char**it,int n,In in){rect(0,0,W,H,0xff08080a);text(title,320,50,6,0xffd8d3c4);if(in.hit&UP)sel=(sel+n-1)%n;if(in.hit&DOWN)sel=(sel+1)%n;for(int i=0;i<n;i++)text(it[i],320,150+i*40,3,i==sel?0xffe8c56a:0xff777777);}
#include "options.h"
int frame(In in,float dt){
{static int first=1;if(first){first=0;defaults();}}
{float dz=val[O_DZ]*.06f;if(fabsf(in.lx)<dz)in.lx=0;if(fabsf(in.ly)<dz)in.ly=0;if(fabsf(in.rx)<dz)in.rx=0;if(fabsf(in.ry)<dz)in.ry=0;}
if(scr==0){backdrop(1,dt);title("IL BUNKER");const char*it[]={"NUOVA STORIA","IMPOSTAZIONI","ESCI"};list(it,3,140,in);text("X: SELEZIONA",128,330,1,0x9a948a);text("VERSIONE 7.01",580,340,1,0x9a948a);if(in.hit&CROSS){if(sel==0){reset();scr=1;}else if(sel==1){back=0;scr=2;sel=0;tab=0;}else return 0;}}
else if(scr==2){backdrop(back==0,dt);settings(in);}
else if(scr==3){backdrop(0,dt);title("PAUSA");const char*it[]={"RIPRENDI","IMPOSTAZIONI","MENU PRINCIPALE"};list(it,3,140,in);if(in.hit&CIRCLE)scr=1;else if(in.hit&CROSS){if(sel==0)scr=1;else if(sel==1){back=3;scr=2;tab=0;}else scr=0;sel=0;}}
else if(scr==4){if(in.hit&LEFT)sel=(sel+3)%4;if(in.hit&RIGHT)sel=(sel+1)%4;if(in.hit&UP)dig[sel]=(dig[sel]+1)%10;if(in.hit&DOWN)dig[sel]=(dig[sel]+9)%10;rect(0,0,W,H,0xff0a0a0c);text("CODICE PORTA",320,60,4,0xffd8d3c4);
for(int i=0;i<4;i++){char s[2]={'0'+dig[i],0};text(s,230+i*60,150,8,i==sel?0xffe8c56a:0xff888888);}text(flash>0?"CODICE ERRATO":"X CONFERMA  O CHIUDI",320,280,2,0xffaaaaaa);flash-=dt;
if(in.hit&CIRCLE){scr=1;sel=0;}else if(in.hit&CROSS){if(!memcmp(dig,code,sizeof dig)){scr=5;sel=0;endt=0;snd(2);}else flash=2;}}
else if(scr==5){endt+=dt;ending(endt);if(endt>3.5f&&(in.hit&CROSS)){scr=0;sel=0;}}
else{if(in.hit&OPT){scr=3;sel=0;}if(in.hit&L1)slot=(slot+2)%3;if(in.hit&R1)slot=(slot+1)%3;
if(reading){if(in.hit&(CROSS|CIRCLE))reading=0;in.lx=in.ly=in.rx=in.ry=0;in.hit&=OPT;}rd=fminf(1,fmaxf(0,rd+(reading?dt:-dt)*2.5f));if(in.hit&TRI)showfps=!showfps;walk+=(fabsf(in.lx)+fabsf(in.ly))*dt*7;if(val[O_SWAP]){float a_=in.lx,b_=in.ly;in.lx=in.rx;in.ly=in.ry;in.rx=a_;in.ry=b_;}{static int run_;if(in.hit&L3)run_=!run_;if(val[O_RUN])in.held=run_?in.held|L3:in.held&~L3;}{static int last_;int k=walk/3.14f;if(k!=last_){last_=k;snd(0);}}played+=dt;yaw+=in.rx*2.6f*val[O_SX]*.1f*dt;pitch=fmaxf(-150,fminf(150,pitch-in.ry*(val[O_INV]?-1:1)*320*val[O_SY]*.1f*dt));float v=(in.held&L3?1.5f:1)*1.1f*dt,mx=(-cosf(yaw)*in.ly-sinf(yaw)*in.lx)*v,my=(-sinf(yaw)*in.ly+cosf(yaw)*in.lx)*v,r=.18f;
if(cell(px+mx+(mx>0?r:-r),py-r)=='.'&&cell(px+mx+(mx>0?r:-r),py+r)=='.')px+=mx;if(cell(px-r,py+my+(my>0?r:-r))=='.'&&cell(px+r,py+my+(my>0?r:-r))=='.')py+=my;
const char*a=act(in.hit&SQUARE);if(scr==4){flash=0;sel=0;}idle+=dt;{int o=lit;lit=torch&&inv[slot]==1;if(o!=lit)snd(1);}float bob=sinf(walk*2)*val[O_BOB]*.8f*(fabsf(in.lx)+fabsf(in.ly)>0);pitch+=bob;world();pitch-=bob;
if(lit&&val[O_DUST])dust(dt);if(val[O_CROSS])rect(320-1,180-1,2,2,0xcccccc);if(val[O_FPS]){char f_[24];sprintf(f_,"%d FPS",fps);text(f_,40,8,1,0x80ff80);}
if(inv[slot]&&rd<=0){float bx=1040+sinf(walk)*14,by=610+fabsf(cosf(walk))*12;seg(bx+90,780,bx+20,by+50,52,0x9a6a50);if(inv[slot]==1)held(bx,by);else icon(inv[slot],bx,by,150,1,1,0);if(inv[slot]!=1)seg(bx+5,by+60,bx-25,by+25,22,0xa8765a);}
for(int i=0;i<3;i++){rect(197+i*84,306,78,44,i==slot?0xe8c56a:0x555555);rect(199+i*84,308,74,40,0x141416);if(inv[i])icon(inv[i],(236+i*84)*2,656,34,1,1,0);}
if(a&&val[O_MSG]){if(a[0]=='P'&&a[1]=='E')text("PREMI QUADRATO",320,252,2,0xffe8c56a);text(a,320,274,2,0xffffffff);}
if(rd>0){float e=rd*rd*(3-2*rd),cy=1150-790*e;TZ=-1;box_(390,cy-290,500,580,0xd9d0b4);char c[24];sprintf(c,"%d  %d  %d  %d",code[0],code[1],code[2],code[3]);int y=cy/2;text("CODICE USCITA",320,y-100,3,0x3a2a18);text(c,320,y-30,6,0x6b0d0a);text("NON DIMENTICARLO",320,y+60,2,0x3a2a18);text("X O CERCHIO: RIPONI",320,y+112,1,0x55483a);
 seg(300,cy+420,395,cy+180,50,0x9a6a50);seg(980,cy+420,885,cy+180,50,0x9a6a50);seg(375,cy+185,430,cy+160,24,0xa8765a);seg(905,cy+185,850,cy+160,24,0xa8765a);}
if(val[O_HINT]<3&&idle>(val[O_HINT]==0?60:val[O_HINT]==1?180:300)){text("INDIZIO",320,16,2,0xffe8c56a);text(hint(),320,36,2,0xffe8c56a);}}
return 1;}
