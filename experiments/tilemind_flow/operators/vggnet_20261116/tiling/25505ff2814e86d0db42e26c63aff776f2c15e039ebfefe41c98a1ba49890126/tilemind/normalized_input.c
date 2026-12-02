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
maximum[n]=I[n][0];
for(int i=1;i<100;i++) maximum[n]=I[n][i]>maximum[n]?I[n][i]:maximum[n];
for(int i=0;i<100;i++) E[n][i]=expf(I[n][i]-maximum[n]);
total[n]=0.0f;
for(int i=0;i<100;i++) total[n]+=E[n][i];
for(int i=0;i<100;i++) Y[n][i]=E[n][i]/total[n];
}

#pragma endscop
}
