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
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=7;t2++) {
    for (t3=0;t3<=7;t3++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        P[t1][t2][t3][t4] = ((((Y[t1][2 * t2][2 * t3][t4] >= Y[t1][2 * t2 + 1][2 * t3][t4]) ? Y[t1][2 * t2][2 * t3][t4] : Y[t1][2 * t2 + 1][2 * t3][t4]) >= ((Y[t1][2 * t2][2 * t3 + 1][t4] >= Y[t1][2 * t2 + 1][2 * t3 + 1][t4]) ? Y[t1][2 * t2][2 * t3 + 1][t4] : Y[t1][2 * t2 + 1][2 * t3 + 1][t4])) ? ((Y[t1][2 * t2][2 * t3][t4] >= Y[t1][2 * t2 + 1][2 * t3][t4]) ? Y[t1][2 * t2][2 * t3][t4] : Y[t1][2 * t2 + 1][2 * t3][t4]) : ((Y[t1][2 * t2][2 * t3 + 1][t4] >= Y[t1][2 * t2 + 1][2 * t3 + 1][t4]) ? Y[t1][2 * t2][2 * t3 + 1][t4] : Y[t1][2 * t2 + 1][2 * t3 + 1][t4]));;
        PoolIdx[t1][t2][t3][t4] = ((((Y[t1][2 * t2][2 * t3][t4] >= Y[t1][2 * t2 + 1][2 * t3][t4]) && (Y[t1][2 * t2][2 * t3][t4] >= Y[t1][2 * t2][2 * t3 + 1][t4])) && (Y[t1][2 * t2][2 * t3][t4] >= Y[t1][2 * t2 + 1][2 * t3 + 1][t4])) ? 0 : (((Y[t1][2 * t2 + 1][2 * t3][t4] >= Y[t1][2 * t2][2 * t3 + 1][t4]) && (Y[t1][2 * t2 + 1][2 * t3][t4] >= Y[t1][2 * t2 + 1][2 * t3 + 1][t4])) ? 2 : ((Y[t1][2 * t2][2 * t3 + 1][t4] >= Y[t1][2 * t2 + 1][2 * t3 + 1][t4]) ? 1 : 3)));;
      }
    }
  }
}
}
