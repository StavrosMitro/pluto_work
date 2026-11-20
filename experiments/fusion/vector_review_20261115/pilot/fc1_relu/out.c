#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* FC1 forward + ReLU: bias seed, complete reduction, then SELECT.
 * Separate O (preactivation) and R (ReLU result), no tiling/unrolling.
 */
float I[32][4096], W[4096][512], bias[512], O[32][512], R[32][512];
void forward_relu(void) {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t7=0;t7<=31;t7++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    O[t7][t11] = bias[t11];;
  }
  for (t10=0;t10<=4095;t10++) {
    lbv=0;
    ubv=511;
#pragma ivdep
#pragma vector always
    for (t11=lbv;t11<=ubv;t11++) {
      O[t7][t11] += (I[t7][t10] * W[t10][t11]);;
    }
  }
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    R[t7][t11] = ((O[t7][t11] > 0.0f) ? O[t7][t11] : 0.0f);;
  }
}
}
