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
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11, prior_t12, prior_t13, prior_t14, prior_t15, prior_t16, prior_t17, prior_t18, prior_t19, prior_t20, prior_t21, prior_t22, prior_t23, prior_t24;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=31;t2++) {
    for (t3=0;t3<=1085;t3++) {
      O[t1][t2][t3] = bias[t2];;
      for (t4=0;t4<=31;t4++) {
        for (t5=2*t4;t5<=2*t4+2;t5++) {
          for (t6=2*t4+2*t5;t6<=2*t4+2*t5+2;t6++) {
            O[t1][t2][t3] += (I[t1][t4][-70 * t4 + 32 * t5 + t6 + t3] * W[t2][t4][-2 * t4 + t5][-2 * t4 - 2 * t5 + t6]);;
          }
        }
      }
      R[t1][t2][t3] = ((O[t1][t2][t3] > 0.0f) ? O[t1][t2][t3] : 0.0f);;
      if (t3%34 <= 31) {
        t4 = floord(t3+1054,34);
        D[t1][t2][(t4-31)][(t3-34*t4+1054)] = R[t1][t2][34 * (t4-31) + (t3-34*t4+1054)];;
      }
    }
    for (t3=1086;t3<=1087;t3++) {
      O[t1][t2][t3] = bias[t2];;
      for (t4=0;t4<=31;t4++) {
        for (t5=2*t4;t5<=2*t4+2;t5++) {
          for (t6=2*t4+2*t5;t6<=2*t4+2*t5+2;t6++) {
            O[t1][t2][t3] += (I[t1][t4][-70 * t4 + 32 * t5 + t6 + t3] * W[t2][t4][-2 * t4 + t5][-2 * t4 - 2 * t5 + t6]);;
          }
        }
      }
      R[t1][t2][t3] = ((O[t1][t2][t3] > 0.0f) ? O[t1][t2][t3] : 0.0f);;
    }
  }
}
}
