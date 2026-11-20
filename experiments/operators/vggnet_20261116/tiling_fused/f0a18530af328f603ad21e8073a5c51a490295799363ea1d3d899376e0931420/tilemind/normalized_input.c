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
bn_sum[c]=0.0f;
for(int n=0;n<32;n++){
bn_sum[c]+=I[n][0][0][c];
}
bn_mean[c]=bn_sum[c]*(1.0f/32);
bn_sqsum[c]=0.0f;
for(int n=0;n<32;n++){
bn_sqsum[c]+=(I[n][0][0][c]-bn_mean[c])*(I[n][0][0][c]-bn_mean[c]);
}
bn_var[c]=bn_sqsum[c]*(1.0f/32);
running_mean[c]=(1.0f-0.1f)*running_mean[c]+0.1f*bn_mean[c];
running_var[c]=(1.0f-0.1f)*running_var[c]+0.1f*(bn_var[c]*((float)32/((float)32-1.0f)));
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
for(int n=0;n<32;n++){
Xnorm[n][0][0][c]=(I[n][0][0][c]-bn_mean[c])*invstd[c];Y[n][0][0][c]=bn_gamma[c]*Xnorm[n][0][0][c]+bn_beta[c];
}
}

#pragma endscop
}
