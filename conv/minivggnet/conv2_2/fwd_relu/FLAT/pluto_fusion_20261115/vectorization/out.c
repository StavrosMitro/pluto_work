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
void forward_relu(void) {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22;
 register int lbv, ubv;
for (t11=0;t11<=31;t11++) {
  for (t13=0;t13<=63;t13++) {
    lbv=0;
    ubv=287;
#pragma ivdep
#pragma vector always
    for (t21=lbv;t21<=ubv;t21++) {
      O[t11][t13][t21] = bias[t13];;
    }
    for (t16=0;t16<=63;t16++) {
      for (t18=2*t16;t18<=2*t16+2;t18++) {
        for (t20=0;t20<=2;t20++) {
          lbv=0;
          ubv=287;
#pragma ivdep
#pragma vector always
          for (t21=lbv;t21<=ubv;t21++) {
            O[t11][t13][t21] += (I[t11][t16][t21 - 36 * t16 + 18 * t18 + t20] * W[t13][t16][-2 * t16 + t18][t20]);;
          }
        }
      }
    }
    lbv=0;
    ubv=287;
#pragma ivdep
#pragma vector always
    for (t21=lbv;t21<=ubv;t21++) {
      R[t11][t13][t21] = ((O[t11][t13][t21] > 0.0f) ? O[t11][t13][t21] : 0.0f);;
    }
  }
}
}
