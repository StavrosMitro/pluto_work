#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][32][1158],W[32][32][3][3],bias[32],O[32][32][1088],R[32][32][1088];
float D[32][32][32][32];
void forward_relu_compact(void) {
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7, prior_prior_t8, prior_prior_t9, prior_prior_t10, prior_prior_t11, prior_prior_t12, prior_prior_t13, prior_prior_t14, prior_prior_t15, prior_prior_t16, prior_prior_t17, prior_prior_t18, prior_prior_t19, prior_prior_t20, prior_prior_t21, prior_prior_t22, prior_prior_t23, prior_prior_t24;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24;
 register int lbv, ubv;
for (t13=0;t13<=31;t13++) {
  for (t15=0;t15<=31;t15++) {
    lbv=0;
    ubv=1085;
#pragma ivdep
#pragma vector always
    for (t23=lbv;t23<=ubv;t23++) {
      O[t13][t15][t23] = bias[t15];;
    }
    for (t18=0;t18<=31;t18++) {
      for (t20=2*t18;t20<=2*t18+2;t20++) {
        for (t22=2*t18+2*t20;t22<=2*t18+2*t20+2;t22++) {
          lbv=0;
          ubv=1085;
#pragma ivdep
#pragma vector always
          for (t23=lbv;t23<=ubv;t23++) {
            O[t13][t15][t23] += (I[t13][t18][t23 - 70 * t18 + 32 * t20 + t22] * W[t15][t18][-2 * t18 + t20][-2 * t18 - 2 * t20 + t22]);;
          }
        }
      }
    }
    lbv=0;
    ubv=1085;
#pragma ivdep
#pragma vector always
    for (t23=lbv;t23<=ubv;t23++) {
      R[t13][t15][t23] = ((O[t13][t15][t23] > 0.0f) ? O[t13][t15][t23] : 0.0f);;
    }
    lbv=0;
    ubv=1085;
#pragma ivdep
#pragma vector always
    for (t23=lbv;t23<=ubv;t23++) {
      D[t13][t15][t23 / 34][t23 % 34] = R[t13][t15][t23];;
    }
    for (t17=1086;t17<=1087;t17++) {
      O[t13][t15][t17] = bias[t15];;
      for (t19=0;t19<=31;t19++) {
        for (t21=2*t19;t21<=2*t19+2;t21++) {
          for (t23=2*t19+2*t21;t23<=2*t19+2*t21+2;t23++) {
            O[t13][t15][t17] += (I[t13][t19][t17 - 70 * t19 + 32 * t21 + t23] * W[t15][t19][-2 * t19 + t21][-2 * t19 - 2 * t21 + t23]);;
          }
        }
      }
      R[t13][t15][t17] = ((O[t13][t15][t17] > 0.0f) ? O[t13][t15][t17] : 0.0f);;
    }
  }
}
}
