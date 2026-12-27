__asm__(".section .rodata\n.global SKY\nSKY:\n.incbin \"bunker/sky.bin\"\n.text\n");
extern const uint8_t SKY[];
static volatile int req[3];
static void snd(int i){req[i]=1;}
static float nz(void){static uint32_t s=1;s=s*1103515245u+12345u;return(int)(s>>16&0xffff)/32768.f-1;}
/* audio sintetizzato: passi, clic, porta, ronzio */
void audio_fill(short*o,int n){static int p[3]={1<<30,1<<30,1<<30};static float a1,a2,a3,lp,lp2,cr,w;
 for(int i=0;i<3;i++)if(req[i]){req[i]=0;p[i]=0;}
 for(int k=0;k<n;k++){float v=0;a1+=55/48000.f;a2+=82.7f/48000.f;a3+=.13f/48000.f;a1-=(int)a1;a2-=(int)a2;a3-=(int)a3;w=nz();lp+=(w-lp)*.02f;
  if(scr==5)v=lp*(.25f+.1f*sinf(a3*6.283f));else v=(sinf(a1*6.283f)*.07f+sinf(a2*6.283f)*.04f)*(.7f+.3f*sinf(a3*6.283f))+lp*.06f;v*=ambv;float fx=v;
  if(p[0]<9000){float e=1-p[0]/9000.f;lp2+=(w-lp2)*.07f;v+=lp2*e*e*e*1.4f;p[0]++;}
  if(p[1]<2400){int q=p[1]%1600;if(q<300)v+=nz()*.35f*(1-q/300.f);p[1]++;}
  if(p[2]<90000){float t=p[2]/48000.f,e=fminf(1,t*5)*fminf(1,(1.87f-t)*3);cr+=(95+60*sinf(t*3.3f)+25*sinf(t*23))/48000.f;cr-=(int)cr;float s=(cr*2-1)*(sinf(t*41)>-.2f?1:.25f);v+=s*e*.16f+lp*e*.3f;p[2]++;}
  v=fx+(v-fx)*sfx;v*=vol;v=v>1?1:v<-1?-1:v;o[2*k]=o[2*k+1]=v*30000;}}
static void dust(float dt){static float d[140][3];static int on;if(!on){on=1;for(int i=0;i<140;i++){d[i][0]=rand()%W;d[i][1]=rand()%H;d[i][2]=.4f+(rand()%100)/100.f;}}
 static float t;t+=dt;for(int i=0;i<140;i++){d[i][0]+=sinf(t*.7f+i)*6*dt*d[i][2];d[i][1]+=(5+cosf(t*.5f+i*3)*7)*dt;if(d[i][1]>H)d[i][1]=0;
  float x=fmodf(d[i][0]-yaw*500*d[i][2]+W*64,W),a=(x-W/2)/(W*.3f),b=(d[i][1]-H/2)/(H*.45f),q=1-a*a-b*b;if(q>0)seg(x,d[i][1],x,d[i][1],d[i][2]*1.6f,q*.3f>0?((int)(120+120*q)<<16|(int)(110+100*q)<<8|(int)(90+70*q)):0);}}
static uint32_t sky(int u,int v){const uint8_t*s=SKY+((size_t)v*2048+(u&2047))*3;return s[0]<<16|s[1]<<8|s[2];}
static void ending(float t){static int cu[W],fu[W];float az=1.9f+t*.035f;for(int x=0;x<W;x++){float u=(az+atanf((x-W/2)/900.f))/6.2832f*2048;cu[x]=(int)u;fu[x]=(u-(int)u)*256;}
 float tilt=fminf(1,fmaxf(0,(t-3)/5));tilt=tilt*tilt*(3-2*tilt);int hz=470+tilt*230;float gap=fminf(1,t/3);gap=gap*gap*(3-2*gap)*700+4;
 for(int y=0;y<H;y++){float v=(1.5708f-atanf((hz-y)/900.f))/3.1416f*1024;v=fminf(538,fmaxf(0,v));int j=v,fy=(v-j)*256;
  for(int x=0;x<W;x++){uint32_t c;float out=fabsf(x-W/2)-gap;
   if(out>0){int k=60-out/3;k=k<6?6:k;c=(x/90%2?k:k*3/4)<<16|(k/5)<<8|k/6;}
   else if(y>hz){int g=60-(y-hz)/5;g=g<8?8:g;c=g<<16|(g*9/10)<<8|g*3/4;}
   else c=mix_(mix_(sky(cu[x],j),sky(cu[x]+1,j),fu[x]),mix_(sky(cu[x],j+1),sky(cu[x]+1,j+1),fu[x]),fy);
   if(out<=0&&t<3){int l=(3-t)*60;int r=(c>>16&255)+l,g=(c>>8&255)+l,b=(c&255)+l;c=(r>255?255:r)<<16|(g>255?255:g)<<8|(b>255?255:b);}
   fb[y*W+x]=0xff000000|c;}}
 if(t>3.5f){char m[32];sprintf(m,"TEMPO: %d:%02d",(int)played/60,(int)played%60);text("SEI FUORI",320,60,6,0xffffff);text(m,320,130,3,0xffffff);text("X PER CONTINUARE",320,320,2,0xffffff);}}
