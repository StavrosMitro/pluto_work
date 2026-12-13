#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[12288][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=383;t1++) {
  for (t6=32*t1;t6<=32*t1+31;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=15*t7;t8<=15*t7+15;t8++) {
        for (t9=15*t7+15*t8;t9<=15*t7+15*t8+15;t9++) {
          lbv=0;
          ubv=2;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            dW[t6][t10] += (I[t7][t6 / 3 - 64 * (t6 / 192)][(t6 % 3) + (-15*t7+t8)][t10 + (-15*t7-15*t8+t9)] * dO[t7][t6 / 192][(-15*t7+t8)][(-15*t7-15*t8+t9)]);;
          }
        }
      }
    }
  }
}
}
