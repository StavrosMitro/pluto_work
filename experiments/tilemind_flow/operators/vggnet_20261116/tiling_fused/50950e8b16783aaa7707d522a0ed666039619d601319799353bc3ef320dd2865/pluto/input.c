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
invstd[c]=1.0f/sqrtf(running_var[c]+0.00001);
for(int n=0;n<32;n++){
for(int y=0;y<16;y++){
for(int x=0;x<16;x++){
Y[n][y][x][c]=(bn_gamma[c]*(I[n][y][x][c]-running_mean[c]))*invstd[c]+bn_beta[c];
}}}
}

#pragma endscop
}
