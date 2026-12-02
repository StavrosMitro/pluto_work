#include <math.h>
float I[32][64][16][16];
float Y[32][64][16][16];
float Xnorm[32][64][16][16];
float DY[32][64][16][16];
float DX[32][64][16][16];
float DXnorm[32][64][16][16];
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
DG[c]+=Xnorm[n][c][y][x]*DY[n][c][y][x];DB[c]+=DY[n][c][y][x];DXnorm[n][c][y][x]=DY[n][c][y][x]*bn_gamma[c];
S1[c]+=DXnorm[n][c][y][x];
S2[c]+=DXnorm[n][c][y][x]*Xnorm[n][c][y][x];
}}}
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
for(int n=0;n<32;n++){
for(int y=0;y<16;y++){
for(int x=0;x<16;x++){
DX[n][c][y][x]=invstd[c]*(DXnorm[n][c][y][x]-(S1[c]+Xnorm[n][c][y][x]*S2[c])/(float)8192);
}}}
}

#pragma endscop
}
