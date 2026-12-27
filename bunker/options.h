typedef struct{const char*n,*o;int tab,min,max,def;}Opt; /* o: scelte separate da | */
static const Opt O[]={
{"LUMINOSITA",0,0,1,10,5},{"POTENZA TORCIA",0,0,1,10,6},{"AMPIEZZA TORCIA",0,0,1,10,5},{"RISOLUZIONE","AUTO|BASSA|MEDIA|ALTA|MASSIMA",0,0,4,0},{"CAMPO VISIVO",0,0,60,90,68},{"TONALITA","CALDA|NEUTRA|FREDDA|BIANCO E NERO",0,0,3,0},{"GRANA PELLICOLA","NO|LEGGERA|FORTE",0,0,2,0},{"VIGNETTATURA",0,0,0,10,5},{"POLVERE","NO|SI",0,0,1,1},{"CONTATORE FPS","NO|SI",0,0,1,0},
{"VOLUME GENERALE",0,1,0,10,7},{"EFFETTI",0,1,0,10,10},{"AMBIENTE",0,1,0,10,8},
{"SENSIBILITA ORIZZONTALE",0,2,1,20,10},{"SENSIBILITA VERTICALE",0,2,1,20,10},{"INVERTI ASSE Y","NO|SI",2,0,1,0},{"LEVETTE","NORMALI|INVERTITE",2,0,1,0},{"ZONA MORTA",0,2,1,8,3},{"CORSA CON L3","TIENI PREMUTO|ALTERNA",2,0,1,0},
{"OSCILLAZIONE VISUALE",0,3,0,10,4},{"INDIZI","DOPO 1 MIN|DOPO 3 MIN|DOPO 5 MIN|MAI",3,0,3,2},{"MIRINO","NO|SI",3,0,1,1},{"MESSAGGI COMANDI","NO|SI",3,0,1,1},{"RIPRISTINA PREDEFINITE",0,3,0,0,0}};
#define NO (int)(sizeof O/sizeof*O)
enum{O_BR,O_TP,O_TW,O_RES,O_FOV,O_TINT,O_GRAIN,O_VIG,O_DUST,O_FPS,O_VOL,O_SFX,O_AMB,O_SX,O_SY,O_INV,O_SWAP,O_DZ,O_RUN,O_BOB,O_HINT,O_CROSS,O_MSG,O_RESET};
static int val[32],tab;static float mt;
static void apply(void){lum=.5f+val[O_TP]*.15f;wide=.5f+val[O_TW]*.1f;rfix=val[O_RES];FK=tanf(val[O_FOV]*.008727f);grain=val[O_GRAIN]*7;bw=val[O_TINT]==3;vol=val[O_VOL]/10.f;sfx=val[O_SFX]/10.f;ambv=val[O_AMB]/8.f;
 static const float T_[4][3]={{1.08f,.97f,.89f},{1,1,1},{.9f,.98f,1.12f},{1,1,1}};float br=.5f+val[O_BR]*.1f,vk=val[O_VIG]*.16f;const float*t=T_[val[O_TINT]];
 for(int i=0;i<256;i++){float a=i*t[0]*br,b=i*t[1]*br,c=i*t[2]*br;LR[i]=a>255?255:a;LG[i]=b>255?255:b;LB[i]=c>255?255:c;}
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){float a=(x-W/2)/(float)W,b=(y-H/2)/(float)H,v=1-vk*(a*a+b*b);vg[y*W+x]=255*(v<0?0:v);}}
static void defaults(void){for(int i=0;i<NO;i++)val[i]=O[i].def;apply();}
/* sfondo: il bunker illuminato dalla torcia, scurito a sinistra */
static void backdrop(int menu_,float dt){mt+=dt;if(menu_){px=1.5f;py=5.5f;yaw=sinf(mt*.23f)*.32f;pitch=sinf(mt*.31f)*12-8;door=0;}lit=1;float l_=lum;lum*=1.6f;world();lum=l_;dust(dt);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){int k=x<360?90:x<900?90+(x-360)*166/540:256;uint32_t c=fb[y*W+x];fb[y*W+x]=0xff000000|((((c&0xff00ff)*k)>>8)&0xff00ff)|((((c&0xff00)*k)>>8)&0xff00);}}
static void list(const char**it,int n,int y,In in){if(in.hit&UP){sel=(sel+n-1)%n;snd(1);}if(in.hit&DOWN){sel=(sel+1)%n;snd(1);}
 for(int i=0;i<n;i++){if(i==sel){rect(30,y+i*34-4,196,28,0x5a1512);rect(30,y+i*34-4,4,28,0xe03a28);}text(it[i],128,y+i*34,i==sel?3:2,i==sel?0xfff2dc:0x9a948a);}}
static void title(const char*s){int f=((int)(mt*11)%37)==0;text(s,161,61,5,0x500806);text(s,159,59,5,f?0x8a8478:0xeee6d2);rect(60,108,200,2,0xb02a1c);}
static void settings(In in){static const char*TAB[]={"VIDEO","AUDIO","COMANDI","GIOCO"};int id[12],n=0;
 if(in.hit&(L1|R1)){tab=(tab+((in.hit&R1)?1:3))%4;sel=0;snd(1);}for(int i=0;i<NO;i++)if(O[i].tab==tab)id[n++]=i;
 if(in.hit&UP){sel=(sel+n-1)%n;snd(1);}if(in.hit&DOWN){sel=(sel+1)%n;snd(1);}
 int k=id[sel],d=(in.hit&RIGHT?1:0)-(in.hit&LEFT?1:0);if(k==O_RESET){if(in.hit&CROSS){defaults();snd(1);}}else if(d){int step=k==O_FOV?2:1,v=val[k]+d*step;val[k]=v<O[k].min?O[k].min:v>O[k].max?O[k].max:v;apply();snd(1);}
 text("IMPOSTAZIONI",320,14,4,0xeee6d2);for(int i=0;i<4;i++){if(i==tab)rect(122+i*100,66,96,3,0xe03a28);text(TAB[i],170+i*100,52,2,i==tab?0xfff2dc:0x77726a);}
 for(int i=0;i<n;i++){int j=id[i],y=80+i*24;const Opt*o=&O[j];uint32_t c=i==sel?0xfff2dc:0x9a948a;if(i==sel)rect(60,y-5,520,21,0x3c100e);text(o->n,190,y,2,c);
  if(j==O_RESET)continue;char s[40];if(o->o){const char*p=o->o;for(int q=0;q<val[j];q++)p=strchr(p,'|')+1;int L=strcspn(p,"|");memcpy(s,p,L);s[L]=0;text(s,450,y,2,c);}
  else{rect(380,y+3,120,4,0x3a3632);rect(380,y+3,120*(val[j]-o->min)/(o->max-o->min),4,i==sel?0xe03a28:0x8a8478);sprintf(s,"%d",val[j]);text(s,535,y,2,c);}}
 text("L1 / R1: SCHEDA     SINISTRA / DESTRA: MODIFICA     O: INDIETRO",320,338,1,0xb0a99c);
 if(in.hit&CIRCLE){scr=back;sel=0;}}
