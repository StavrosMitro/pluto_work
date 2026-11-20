/* Actual prior fused forward+ReLU output, then training BN in one SCoP.
 * FC1 uses BN5 over batch only, S=1; convolutions use spatial BN.
 * No tiling, unrolling or RVV generation. All intermediate outputs retained.
 */
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][18][18][64],W[3][3][64][64],bias[64],O[32][16][16][64],R[32][16][16][64];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][16][16][64],Y[32][16][16][64];
float P[32][8][8][64];
int PoolIdx[32][8][8][64];
void forward_relu_bn_pool(void) {
#pragma scop
for(int n=0;n<32;n++) for(int py=0;py<8;py++) for(int px=0;px<8;px++) for(int k=0;k<64;k++) {
P[n][py][px][k]=((((Y[n][2*py+0][2*px+0][k])>=(Y[n][2*py+1][2*px+0][k])?(Y[n][2*py+0][2*px+0][k]):(Y[n][2*py+1][2*px+0][k])))>=(((Y[n][2*py+0][2*px+1][k])>=(Y[n][2*py+1][2*px+1][k])?(Y[n][2*py+0][2*px+1][k]):(Y[n][2*py+1][2*px+1][k])))?(((Y[n][2*py+0][2*px+0][k])>=(Y[n][2*py+1][2*px+0][k])?(Y[n][2*py+0][2*px+0][k]):(Y[n][2*py+1][2*px+0][k]))):(((Y[n][2*py+0][2*px+1][k])>=(Y[n][2*py+1][2*px+1][k])?(Y[n][2*py+0][2*px+1][k]):(Y[n][2*py+1][2*px+1][k]))));
PoolIdx[n][py][px][k]=((Y[n][2*py+0][2*px+0][k]>=Y[n][2*py+1][2*px+0][k] && Y[n][2*py+0][2*px+0][k]>=Y[n][2*py+0][2*px+1][k] && Y[n][2*py+0][2*px+0][k]>=Y[n][2*py+1][2*px+1][k])?0:((Y[n][2*py+1][2*px+0][k]>=Y[n][2*py+0][2*px+1][k] && Y[n][2*py+1][2*px+0][k]>=Y[n][2*py+1][2*px+1][k])?2:(Y[n][2*py+0][2*px+1][k]>=Y[n][2*py+1][2*px+1][k]?1:3)));
}
#pragma endscop
}
