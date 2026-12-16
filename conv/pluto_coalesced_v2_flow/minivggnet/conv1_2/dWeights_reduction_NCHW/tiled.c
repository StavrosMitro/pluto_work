#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[3072][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=95;t1++) {
  for (t6=32*t1;t6<=32*t1+31;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=31*t7;t8<=31*t7+31;t8++) {
        for (t9=31*t7+31*t8;t9<=31*t7+31*t8+31;t9++) {
          lbv=0;
          ubv=2;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            dW[t6][t10] += (I[t7][t6 / 3 - 32 * (t6 / 96)][(t6 % 3) + (-31*t7+t8)][t10 + (-31*t7-31*t8+t9)] * dO[t7][t6 / 96][(-31*t7+t8)][(-31*t7-31*t8+t9)]);;
          }
        }
      }
    }
  }
}
}
