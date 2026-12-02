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
S1[c]=0.0f;S2[c]=0.0f;DG[c]=0.0f;DB[c]=0.0f;
for(int n=0;n<32;n++){
for(int y=0;y<16;y++){
for(int x=0;x<16;x++){
DG[c]+=Xnorm[n][y][x][c]*DY[n][y][x][c];DB[c]+=DY[n][y][x][c];DXnorm[n][y][x][c]=DY[n][y][x][c]*bn_gamma[c];
S1[c]+=DXnorm[n][y][x][c];
S2[c]+=DXnorm[n][y][x][c]*Xnorm[n][y][x][c];
}}}
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
for(int n=0;n<32;n++){
for(int y=0;y<16;y++){
for(int x=0;x<16;x++){
DX[n][y][x][c]=invstd[c]*(DXnorm[n][y][x][c]-(S1[c]+Xnorm[n][y][x][c]*S2[c])/(float)8192);
}}}
}

#pragma endscop
}
