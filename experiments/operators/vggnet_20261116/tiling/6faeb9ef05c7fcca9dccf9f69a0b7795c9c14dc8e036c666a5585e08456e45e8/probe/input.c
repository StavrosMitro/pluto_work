#include <math.h>
float I[32][1][1][512];
float Y[32][1][1][512];
float Xnorm[32][1][1][512];
float DY[32][1][1][512];
float DX[32][1][1][512];
float DXnorm[32][1][1][512];
float bn_gamma[512];
float bn_beta[512];
float bn_mean[512];
float bn_var[512];
float running_mean[512];
float running_var[512];
float bn_sum[512];
float bn_sqsum[512];
float invstd[512];
float DG[512];
float DB[512];
float S1[512];
float S2[512];
void kernel(void){

#pragma scop

for(int c=0;c<512;c++){
invstd[c]=1.0f/sqrtf(running_var[c]+0.00001);
for(int n=0;n<32;n++){
Y[n][0][0][c]=(bn_gamma[c]*(I[n][0][0][c]-running_mean[c]))*invstd[c]+bn_beta[c];
}
}

#pragma endscop
}
