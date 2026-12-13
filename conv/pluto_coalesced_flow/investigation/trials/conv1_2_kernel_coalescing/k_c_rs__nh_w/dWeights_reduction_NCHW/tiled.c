#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][32][9];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t5=0;t5<=10;t5++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=max(0,ceild(3072*t5-31,31));t8<=min(1023,floord(3072*t5+3071,31));t8++) {
        for (t9=max(3072*t5,31*t8);t9<=min(3072*t5+3071,31*t8+31);t9++) {
          lbv=0;
          ubv=8;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            dW[t6][t7][t10] += (I[t8 / 32][t7][(t8 % 32) + t10 / 3][(t10 % 3) + (-31*t8+t9)] * dO[t8 / 32][t6][t8 % 32][(-31*t8+t9)]);;
          }
        }
      }
    }
  }
}
}
