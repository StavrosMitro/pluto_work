#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][1024][32];
float R[32][1024][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=1023;t6++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t7=lbv;t7<=ubv;t7++) {
      O[t5][t6][t7] = bias[t7];;
    }
  }
}
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=1023;t7++) {
    for (t8=0;t8<=287;t8++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        O[t6][t7][t9] += (I[t6][t7 / 32 + t8 / 96][(t7 % 32) + t8 / 32 - 3 * (t8 / 96)][t8 % 32] * W[t8 / 96][t8 / 32 - 3 * (t8 / 96)][t8 % 32][t9]);;
      }
    }
  }
}
}
