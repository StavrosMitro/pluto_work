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
void forward_relu_bn_direct(void) {
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11, prior_t12, prior_t13, prior_t14, prior_t15, prior_t16, prior_t17, prior_t18, prior_t19, prior_t20, prior_t21, prior_t22;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_sqsum[t2] = 0.0f;;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_sum[t2] = 0.0f;;
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=63;t3++) {
    lbv=0;
    ubv=287;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      O[t2][t3][t4] = bias[t3];;
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=63;t3++) {
    for (t4=0;t4<=63;t4++) {
      for (t5=2*t4;t5<=2*t4+2;t5++) {
        for (t6=2*t4+2*t5;t6<=2*t4+2*t5+2;t6++) {
          lbv=0;
          ubv=287;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            O[t2][t3][t7] += (I[t2][t4][-36 * t4 + 18 * t5 + (-2*t4-2*t5+t6) + t7] * W[t3][t4][-2 * t4 + t5][(-2*t4-2*t5+t6)]);;
          }
        }
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=63;t3++) {
    lbv=0;
    ubv=287;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      R[t2][t3][t4] = ((O[t2][t3][t4] > 0.0f) ? O[t2][t3][t4] : 0.0f);;
    }
  }
}
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=31;t3++) {
    for (t4=15*t3;t4<=15*t3+15;t4++) {
      for (t5=15*t3+15*t4;t5<=15*t3+15*t4+15;t5++) {
        bn_sum[t2] += R[t3][t2][18 * (-15*t3+t4) + (-15*t3-15*t4+t5)];;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_mean[t2] = (bn_sum[t2] * (1.0f / 8192));;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_running_mean[t2] = (((1.0f - 0.1f) * bn_running_mean[t2]) + (0.1f * bn_mean[t2]));;
}
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=31;t3++) {
    for (t4=15*t3;t4<=15*t3+15;t4++) {
      for (t5=15*t3+15*t4;t5<=15*t3+15*t4+15;t5++) {
        bn_sqsum[t2] += ((R[t3][t2][18 * (-15*t3+t4) + (-15*t3-15*t4+t5)] - bn_mean[t2]) * (R[t3][t2][18 * (-15*t3+t4) + (-15*t3-15*t4+t5)] - bn_mean[t2]));;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_var[t2] = (bn_sqsum[t2] * (1.0f / 8192));;
}
for (t2=0;t2<=31;t2++) {
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    bn_invstd[t2][t3] = (1.0f / sqrtf(bn_var[t3] + 0.00001));;
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=63;t3++) {
    for (t4=0;t4<=15;t4++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        Xnorm[t2][t3][t4][t5] = ((R[t2][t3][18 * t4 + t5] - bn_mean[t3]) * bn_invstd[t2][t3]);;
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=63;t3++) {
    for (t4=0;t4<=15;t4++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        Y[t2][t3][t4][t5] = ((bn_gamma[t3] * Xnorm[t2][t3][t4][t5]) + bn_beta[t3]);;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_running_var[t2] = (((1.0f - 0.1f) * bn_running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
}
}
