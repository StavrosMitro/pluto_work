#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][326],W[64][64][3][3],bias[64],O[32][64][288],R[32][64][288];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void) {
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7, prior_prior_t8, prior_prior_t9, prior_prior_t10, prior_prior_t11, prior_prior_t12, prior_prior_t13, prior_prior_t14, prior_prior_t15, prior_prior_t16, prior_prior_t17, prior_prior_t18, prior_prior_t19, prior_prior_t20, prior_prior_t21, prior_prior_t22;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9;
 register int prior_lbv, prior_ubv;
#pragma scop





for (prior_t1=0;prior_t1<=63;prior_t1++) {
  bn_sqsum[prior_t1] = 0.0f;;
  bn_sum[prior_t1] = 0.0f;;
  for (prior_t2=0;prior_t2<=31;prior_t2++) {
    prior_lbv=0;
    prior_ubv=287;


    for (prior_t4=prior_lbv;prior_t4<=prior_ubv;prior_t4++) {
      O[prior_t2][prior_t1][prior_t4] = bias[prior_t1];;
    }
    for (prior_t4=0;prior_t4<=63;prior_t4++) {
      for (prior_t5=2*prior_t4;prior_t5<=2*prior_t4+2;prior_t5++) {
        for (prior_t6=0;prior_t6<=287;prior_t6++) {
          for (prior_t7=2*prior_t4+2*prior_t5;prior_t7<=2*prior_t4+2*prior_t5+2;prior_t7++) {
            O[prior_t2][prior_t1][prior_t6] += (I[prior_t2][prior_t4][-36 * prior_t4 + 18 * prior_t5 + (-2*prior_t4-2*prior_t5+prior_t7) + prior_t6] * W[prior_t1][prior_t4][-2 * prior_t4 + prior_t5][(-2*prior_t4-2*prior_t5+prior_t7)]);;
          }
        }
      }
    }
    prior_lbv=0;
    prior_ubv=287;


    for (prior_t4=prior_lbv;prior_t4<=prior_ubv;prior_t4++) {
      R[prior_t2][prior_t1][prior_t4] = ((O[prior_t2][prior_t1][prior_t4] > 0.0f) ? O[prior_t2][prior_t1][prior_t4] : 0.0f);;
    }
    for (prior_t4=0;prior_t4<=15;prior_t4++) {
      for (prior_t5=15*prior_t4;prior_t5<=15*prior_t4+15;prior_t5++) {
        bn_sum[prior_t1] += R[prior_t2][prior_t1][18 * prior_t4 + (-15*prior_t4+prior_t5)];;
      }
    }
  }
  bn_mean[prior_t1] = (bn_sum[prior_t1] * (1.0f / 8192));;
  bn_running_mean[prior_t1] = (((1.0f - 0.1f) * bn_running_mean[prior_t1]) + (0.1f * bn_mean[prior_t1]));;
  for (prior_t2=31;prior_t2<=62;prior_t2++) {
    for (prior_t4=0;prior_t4<=15;prior_t4++) {
      for (prior_t5=15*prior_t4;prior_t5<=15*prior_t4+15;prior_t5++) {
        bn_sqsum[prior_t1] += ((R[(prior_t2-31)][prior_t1][18 * prior_t4 + (-15*prior_t4+prior_t5)] - bn_mean[prior_t1]) * (R[(prior_t2-31)][prior_t1][18 * prior_t4 + (-15*prior_t4+prior_t5)] - bn_mean[prior_t1]));;
      }
    }
  }
  bn_var[prior_t1] = (bn_sqsum[prior_t1] * (1.0f / 8192));;
  bn_invstd[0][prior_t1] = (1.0f / sqrtf(bn_var[prior_t1] + 0.00001));;
  for (prior_t4=0;prior_t4<=15;prior_t4++) {
    prior_lbv=0;
    prior_ubv=15;


    for (prior_t5=prior_lbv;prior_t5<=prior_ubv;prior_t5++) {
      Xnorm[0][prior_t1][prior_t4][prior_t5] = ((R[0][prior_t1][18 * prior_t4 + prior_t5] - bn_mean[prior_t1]) * bn_invstd[0][prior_t1]);;
      Y[0][prior_t1][prior_t4][prior_t5] = ((bn_gamma[prior_t1] * Xnorm[0][prior_t1][prior_t4][prior_t5]) + bn_beta[prior_t1]);;
    }
  }
  bn_running_var[prior_t1] = (((1.0f - 0.1f) * bn_running_var[prior_t1]) + (0.1f * (bn_var[prior_t1] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (prior_t2=63;prior_t2<=93;prior_t2++) {
    bn_invstd[(prior_t2-62)][prior_t1] = (1.0f / sqrtf(bn_var[prior_t1] + 0.00001));;
    for (prior_t4=0;prior_t4<=15;prior_t4++) {
      prior_lbv=0;
      prior_ubv=15;


      for (prior_t5=prior_lbv;prior_t5<=prior_ubv;prior_t5++) {
        Xnorm[(prior_t2-62)][prior_t1][prior_t4][prior_t5] = ((R[(prior_t2-62)][prior_t1][18 * prior_t4 + prior_t5] - bn_mean[prior_t1]) * bn_invstd[(prior_t2-62)][prior_t1]);;
        Y[(prior_t2-62)][prior_t1][prior_t4][prior_t5] = ((bn_gamma[prior_t1] * Xnorm[(prior_t2-62)][prior_t1][prior_t4][prior_t5]) + bn_beta[prior_t1]);;
      }
    }
  }
}

for(int n=0;n<32;n++) for(int k=0;k<64;k++) for(int py=0;py<8;py++) for(int px=0;px<8;px++) {
P[n][k][py][px]=((((Y[n][k][2*py+0][2*px+0])>=(Y[n][k][2*py+1][2*px+0])?(Y[n][k][2*py+0][2*px+0]):(Y[n][k][2*py+1][2*px+0])))>=(((Y[n][k][2*py+0][2*px+1])>=(Y[n][k][2*py+1][2*px+1])?(Y[n][k][2*py+0][2*px+1]):(Y[n][k][2*py+1][2*px+1])))?(((Y[n][k][2*py+0][2*px+0])>=(Y[n][k][2*py+1][2*px+0])?(Y[n][k][2*py+0][2*px+0]):(Y[n][k][2*py+1][2*px+0]))):(((Y[n][k][2*py+0][2*px+1])>=(Y[n][k][2*py+1][2*px+1])?(Y[n][k][2*py+0][2*px+1]):(Y[n][k][2*py+1][2*px+1]))));
PoolIdx[n][k][py][px]=((Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+1][2*px+0] && Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+0][2*px+1] && Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+1][2*px+1])?0:((Y[n][k][2*py+1][2*px+0]>=Y[n][k][2*py+0][2*px+1] && Y[n][k][2*py+1][2*px+0]>=Y[n][k][2*py+1][2*px+1])?2:(Y[n][k][2*py+0][2*px+1]>=Y[n][k][2*py+1][2*px+1]?1:3)));
}

#pragma endscop
}
