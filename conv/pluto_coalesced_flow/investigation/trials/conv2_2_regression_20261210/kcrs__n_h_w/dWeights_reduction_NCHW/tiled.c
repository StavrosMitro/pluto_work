#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[36864];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=1151;t1++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=15*t5;t6<=15*t5+15;t6++) {
      for (t7=15*t5+15*t6;t7<=15*t5+15*t6+15;t7++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          dW[t8] += (I[t5][t8 / 9 - 64 * (t8 / 576)][(-15*t5+t6) + t8 / 3 - 3 * (t8 / 9)][(t8 % 3) + (-15*t5-15*t6+t7)] * dO[t5][t8 / 576][(-15*t5+t6)][(-15*t5-15*t6+t7)]);;
        }
      }
    }
  }
}
}
