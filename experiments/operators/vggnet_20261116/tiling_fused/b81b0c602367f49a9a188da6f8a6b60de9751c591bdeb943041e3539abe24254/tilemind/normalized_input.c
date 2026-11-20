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
bn_sum[c]=0.0f;
for(int n=0;n<32;n++){
for(int y=0;y<32;y++){
for(int x=0;x<32;x++){
bn_sum[c]+=I[n][c][y][x];
}}}
bn_mean[c]=bn_sum[c]*(1.0f/32768);
bn_sqsum[c]=0.0f;
for(int n=0;n<32;n++){
for(int y=0;y<32;y++){
for(int x=0;x<32;x++){
bn_sqsum[c]+=(I[n][c][y][x]-bn_mean[c])*(I[n][c][y][x]-bn_mean[c]);
}}}
bn_var[c]=bn_sqsum[c]*(1.0f/32768);
running_mean[c]=(1.0f-0.1f)*running_mean[c]+0.1f*bn_mean[c];
running_var[c]=(1.0f-0.1f)*running_var[c]+0.1f*(bn_var[c]*((float)32768/((float)32768-1.0f)));
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
for(int n=0;n<32;n++){
for(int y=0;y<32;y++){
for(int x=0;x<32;x++){
Xnorm[n][c][y][x]=(I[n][c][y][x]-bn_mean[c])*invstd[c];Y[n][c][y][x]=bn_gamma[c]*Xnorm[n][c][y][x]+bn_beta[c];
}}}
}

#pragma endscop
}
