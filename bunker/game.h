#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define W 1280
#define H 720
enum{UP=1,DOWN=2,LEFT=4,RIGHT=8,CROSS=16,CIRCLE=32,SQUARE=64,L1=128,R1=256,OPT=512,L3=1024,TRI=2048};
typedef struct{float lx,ly,rx,ry;int held,hit;}In;
extern uint32_t fb[W*H];
void init(void);int frame(In in,float dt);
void worker(int);void audio_fill(short*,int);void threads(int);void nap(void);extern int fps,res,nth;
