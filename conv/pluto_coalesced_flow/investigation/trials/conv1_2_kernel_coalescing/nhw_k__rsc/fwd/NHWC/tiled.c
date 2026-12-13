#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32768][32];
float R[32768][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=1023;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      O[t4][t5] = bias[t5];;
    }
  }
}
for (t2=0;t2<=1023;t2++) {
  for (t4=0;t4<=35;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t6=8*t4;t6<=8*t4+7;t6++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          O[t5][t7] += (I[t5 / 1024][t5 / 32 - 32 * (t5 / 1024) + t6 / 96][(t5 % 32) + t6 / 32 - 3 * (t6 / 96)][t6 % 32] * W[t6 / 96][t6 / 32 - 3 * (t6 / 96)][t6 % 32][t7]);;
        }
      }
    }
  }
}
}
