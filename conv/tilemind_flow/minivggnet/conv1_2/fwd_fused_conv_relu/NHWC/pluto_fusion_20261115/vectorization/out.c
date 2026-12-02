#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][34][34][32],W[3][3][32][32],bias[32],O[32][32][32][32],R[32][32][32][32];
void forward_relu(void) {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24, t25, t26;
 register int lbv, ubv;
for (t13=0;t13<=31;t13++) {
  for (t15=0;t15<=31;t15++) {
    for (t17=0;t17<=31;t17++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t25=lbv;t25<=ubv;t25++) {
        O[t13][t15][t17][t25] = bias[t25];;
      }
      for (t20=0;t20<=2;t20++) {
        for (t22=2*t20;t22<=2*t20+2;t22++) {
          for (t24=0;t24<=31;t24++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t25=lbv;t25<=ubv;t25++) {
              O[t13][t15][t17][t25] += (I[t13][t15 + t20][t17 - 2 * t20 + t22][t24] * W[t20][-2 * t20 + t22][t24][t25]);;
            }
          }
        }
      }
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t25=lbv;t25<=ubv;t25++) {
        R[t13][t15][t17][t25] = ((O[t13][t15][t17][t25] > 0.0f) ? O[t13][t15][t17][t25] : 0.0f);;
      }
    }
  }
}
}
