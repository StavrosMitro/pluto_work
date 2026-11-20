#include <math.h>
float I[32][100];
float Y[32][100];
float E[32][100];
float DY[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float dot[32];
float loss[32];
int labels[32];
void kernel(void){

#pragma scop

for(int n=0;n<32;n++){
dot[n]=0.0f;
for(int i=0;i<100;i++) dot[n]+=DY[n][i]*Y[n][i];
for(int i=0;i<100;i++) DX[n][i]=Y[n][i]*(DY[n][i]-dot[n]);
}

#pragma endscop
}
