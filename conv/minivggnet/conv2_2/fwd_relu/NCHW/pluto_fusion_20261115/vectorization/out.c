#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
void forward_relu(void) {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24, t25, t26, t27, t28;
 register int lbv, ubv;
for (t15=0;t15<=31;t15++) {
  for (t17=0;t17<=63;t17++) {
    for (t19=0;t19<=15;t19++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t27=lbv;t27<=ubv;t27++) {
        O[t15][t17][t19][t27] = bias[t17];;
      }
      for (t22=0;t22<=63;t22++) {
        for (t24=2*t22;t24<=2*t22+2;t24++) {
          for (t26=2*t22+2*t24;t26<=2*t22+2*t24+2;t26++) {
            lbv=0;
            ubv=15;
#pragma ivdep
#pragma vector always
            for (t27=lbv;t27<=ubv;t27++) {
              O[t15][t17][t19][t27] += (I[t15][t22][t19 - 2 * t22 + t24][t27 - 2 * t22 - 2 * t24 + t26] * W[t17][t22][-2 * t22 + t24][-2 * t22 - 2 * t24 + t26]);;
            }
          }
        }
      }
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t27=lbv;t27<=ubv;t27++) {
        R[t15][t17][t19][t27] = ((O[t15][t17][t19][t27] > 0.0f) ? O[t15][t17][t19][t27] : 0.0f);;
      }
    }
  }
}
}
