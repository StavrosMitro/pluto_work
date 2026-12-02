#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))


float I[32][64][326],W[64][64][3][3],bias[64],O[32][64][288],R[32][64][288];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void) {
#pragma scop

for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int t=0;t<288;t++) {
 O[n][k][t]=bias[k];
 for(int c=0;c<64;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
  O[n][k][t]+=I[n][c][t+r*18+s]*W[k][c][r][s];
 R[n][k][t]=O[n][k][t]>0.0f?O[n][k][t]:0.0f;
}
#pragma endscop
}
