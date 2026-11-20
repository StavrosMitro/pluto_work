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
S1[c]=0.0f;S2[c]=0.0f;DG[c]=0.0f;DB[c]=0.0f;
for(int n=0;n<32;n++){
DG[c]+=Xnorm[n][0][0][c]*DY[n][0][0][c];DB[c]+=DY[n][0][0][c];DXnorm[n][0][0][c]=DY[n][0][0][c]*bn_gamma[c];
S1[c]+=DXnorm[n][0][0][c];
S2[c]+=DXnorm[n][0][0][c]*Xnorm[n][0][0][c];
}
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
for(int n=0;n<32;n++){
DX[n][0][0][c]=invstd[c]*(DXnorm[n][0][0][c]-(S1[c]+Xnorm[n][0][0][c]*S2[c])/(float)32);
}
}

#pragma endscop
}
