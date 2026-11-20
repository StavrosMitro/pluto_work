#include <math.h>
float I[32][16][16][64];
float Y[32][16][16][64];
float Xnorm[32][16][16][64];
float DY[32][16][16][64];
float DX[32][16][16][64];
float DXnorm[32][16][16][64];
float bn_gamma[64];
float bn_beta[64];
float bn_mean[64];
float bn_var[64];
float running_mean[64];
float running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float invstd[64];
float DG[64];
float DB[64];
float S1[64];
float S2[64];
void kernel(void){

#pragma scop

for(int c=0;c<64;c++){
bn_sum[c]=0.0f;
for(int n=0;n<32;n++){
for(int y=0;y<16;y++){
for(int x=0;x<16;x++){
bn_sum[c]+=I[n][y][x][c];
}}}
bn_mean[c]=bn_sum[c]*(1.0f/8192);
bn_sqsum[c]=0.0f;
for(int n=0;n<32;n++){
for(int y=0;y<16;y++){
for(int x=0;x<16;x++){
bn_sqsum[c]+=(I[n][y][x][c]-bn_mean[c])*(I[n][y][x][c]-bn_mean[c]);
}}}
bn_var[c]=bn_sqsum[c]*(1.0f/8192);
running_mean[c]=(1.0f-0.1f)*running_mean[c]+0.1f*bn_mean[c];
running_var[c]=(1.0f-0.1f)*running_var[c]+0.1f*(bn_var[c]*((float)8192/((float)8192-1.0f)));
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
for(int n=0;n<32;n++){
for(int y=0;y<16;y++){
for(int x=0;x<16;x++){
Xnorm[n][y][x][c]=(I[n][y][x][c]-bn_mean[c])*invstd[c];Y[n][y][x][c]=bn_gamma[c]*Xnorm[n][y][x][c]+bn_beta[c];
}}}
}

#pragma endscop
}
