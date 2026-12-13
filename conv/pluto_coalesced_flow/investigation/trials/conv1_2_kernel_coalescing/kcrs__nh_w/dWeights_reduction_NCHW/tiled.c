#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[9216];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=287;t1++) {
  for (t2=0;t2<=127;t2++) {
    for (t3=31*t2;t3<=31*t2+31;t3++) {
      for (t4=max(ceild(8*t3-31,31),8*t2);t4<=min(floord(8*t3+7,31),8*t2+7);t4++) {
        for (t5=max(8*t3,31*t4);t5<=min(8*t3+7,31*t4+31);t5++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            dW[t6] += (I[t4 / 32][t6 / 9 - 32 * (t6 / 288)][(t4 % 32) + t6 / 3 - 3 * (t6 / 9)][(t6 % 3) + (-31*t4+t5)] * dO[t4 / 32][t6 / 288][t4 % 32][(-31*t4+t5)]);;
          }
        }
      }
    }
  }
}
}
