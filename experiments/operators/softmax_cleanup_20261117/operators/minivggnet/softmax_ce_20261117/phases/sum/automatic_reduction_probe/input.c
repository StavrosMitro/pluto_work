#include <math.h>
float I[32][100];
float Y[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float inverse[32];
int labels[32];
float loss[1];
void kernel(void){
for(int n=0;n<32;n++)total[n]=0.0f;
#pragma scop
for(int n=0;n<32;n++)for(int i=0;i<100;i++)total[n]+=Y[n][i];
#pragma endscop
}
