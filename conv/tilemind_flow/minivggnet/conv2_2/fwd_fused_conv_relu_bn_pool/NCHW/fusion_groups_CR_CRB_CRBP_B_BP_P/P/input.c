
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))


float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void) {
#pragma scop
for(int n=0;n<32;n++) for(int k=0;k<64;k++) for(int py=0;py<8;py++) for(int px=0;px<8;px++) {
P[n][k][py][px]=((((Y[n][k][2*py+0][2*px+0])>=(Y[n][k][2*py+1][2*px+0])?(Y[n][k][2*py+0][2*px+0]):(Y[n][k][2*py+1][2*px+0])))>=(((Y[n][k][2*py+0][2*px+1])>=(Y[n][k][2*py+1][2*px+1])?(Y[n][k][2*py+0][2*px+1]):(Y[n][k][2*py+1][2*px+1])))?(((Y[n][k][2*py+0][2*px+0])>=(Y[n][k][2*py+1][2*px+0])?(Y[n][k][2*py+0][2*px+0]):(Y[n][k][2*py+1][2*px+0]))):(((Y[n][k][2*py+0][2*px+1])>=(Y[n][k][2*py+1][2*px+1])?(Y[n][k][2*py+0][2*px+1]):(Y[n][k][2*py+1][2*px+1]))));
PoolIdx[n][k][py][px]=((Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+1][2*px+0] && Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+0][2*px+1] && Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+1][2*px+1])?0:((Y[n][k][2*py+1][2*px+0]>=Y[n][k][2*py+0][2*px+1] && Y[n][k][2*py+1][2*px+0]>=Y[n][k][2*py+1][2*px+1])?2:(Y[n][k][2*py+0][2*px+1]>=Y[n][k][2*py+1][2*px+1]?1:3)));
}
#pragma endscop
}
