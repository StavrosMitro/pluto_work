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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=1085;t6++) {
      O[t2][t4][t6] = bias[t4];;
      for (t8=0;t8<=31;t8++) {
        for (t10=2*t8;t10<=2*t8+2;t10++) {
          for (t12=2*t8+2*t10;t12<=2*t8+2*t10+2;t12++) {
            O[t2][t4][t6] += (I[t2][t8][t6 - 70 * t8 + 32 * t10 + t12] * W[t4][t8][-2 * t8 + t10][-2 * t8 - 2 * t10 + t12]);;
          }
        }
      }
      R[t2][t4][t6] = ((O[t2][t4][t6] > 0.0f) ? O[t2][t4][t6] : 0.0f);;
      D[t2][t4][t6 / 34][t6 % 34] = R[t2][t4][t6];;
    }
    for (t6=1086;t6<=1087;t6++) {
      O[t2][t4][t6] = bias[t4];;
      for (t8=0;t8<=31;t8++) {
        for (t10=2*t8;t10<=2*t8+2;t10++) {
          for (t12=2*t8+2*t10;t12<=2*t8+2*t10+2;t12++) {
            O[t2][t4][t6] += (I[t2][t8][t6 - 70 * t8 + 32 * t10 + t12] * W[t4][t8][-2 * t8 + t10][-2 * t8 - 2 * t10 + t12]);;
          }
        }
      }
      R[t2][t4][t6] = ((O[t2][t4][t6] > 0.0f) ? O[t2][t4][t6] : 0.0f);;
    }
  }
}
}
