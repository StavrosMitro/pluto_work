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
void forward_relu(void) {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24;
 register int lbv, ubv;
for (t13=0;t13<=31;t13++) {
  for (t15=0;t15<=31;t15++) {
    lbv=0;
    ubv=1087;
#pragma ivdep
#pragma vector always
    for (t23=lbv;t23<=ubv;t23++) {
      O[t13][t15][t23] = bias[t15];;
    }
    for (t18=0;t18<=31;t18++) {
      for (t20=2*t18;t20<=2*t18+2;t20++) {
        for (t22=2*t18+2*t20;t22<=2*t18+2*t20+2;t22++) {
          lbv=0;
          ubv=1087;
#pragma ivdep
#pragma vector always
          for (t23=lbv;t23<=ubv;t23++) {
            O[t13][t15][t23] += (I[t13][t18][t23 - 70 * t18 + 32 * t20 + t22] * W[t15][t18][-2 * t18 + t20][-2 * t18 - 2 * t20 + t22]);;
          }
        }
      }
    }
    lbv=0;
    ubv=1087;
#pragma ivdep
#pragma vector always
    for (t23=lbv;t23<=ubv;t23++) {
      R[t13][t15][t23] = ((O[t13][t15][t23] > 0.0f) ? O[t13][t15][t23] : 0.0f);;
    }
  }
}
}
