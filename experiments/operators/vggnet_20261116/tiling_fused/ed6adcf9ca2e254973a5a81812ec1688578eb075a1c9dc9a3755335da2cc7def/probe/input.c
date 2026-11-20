#include <math.h>
float I[32][32][32][32];
float Y[32][32][32][32];
float Xnorm[32][32][32][32];
float DY[32][32][32][32];
float DX[32][32][32][32];
float DXnorm[32][32][32][32];
float bn_gamma[32];
float bn_beta[32];
float bn_mean[32];
float bn_var[32];
float running_mean[32];
float running_var[32];
float bn_sum[32];
float bn_sqsum[32];
float invstd[32];
float DG[32];
float DB[32];
float S1[32];
float S2[32];
void kernel(void){

#pragma scop

for(int c=0;c<32;c++){
S1[c]=0.0f;S2[c]=0.0f;DG[c]=0.0f;DB[c]=0.0f;
for(int n=0;n<32;n++){
for(int y=0;y<32;y++){
for(int x=0;x<32;x++){
DG[c]+=Xnorm[n][c][y][x]*DY[n][c][y][x];DB[c]+=DY[n][c][y][x];DXnorm[n][c][y][x]=DY[n][c][y][x]*bn_gamma[c];
S1[c]+=DXnorm[n][c][y][x];
S2[c]+=DXnorm[n][c][y][x]*Xnorm[n][c][y][x];
}}}
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
for(int n=0;n<32;n++){
for(int y=0;y<32;y++){
for(int x=0;x<32;x++){
DX[n][c][y][x]=invstd[c]*(DXnorm[n][c][y][x]-(S1[c]+Xnorm[n][c][y][x]*S2[c])/(float)32768);
}}}
}

#pragma endscop
}
