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
for (t5=0;t5<=21;t5++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=max(0,ceild(1552*t5-1023,1023));t8<=min(31,floord(1552*t5+1551,1023));t8++) {
        for (t9=max(1552*t5,1023*t8);t9<=min(1552*t5+1551,1023*t8+1023);t9++) {
          lbv=0;
          ubv=8;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            dW[t6][t7][t10] += (I[t8][t7][t10 / 3 + (-1023*t8+t9) / 32][(t10 % 3) + ((-1023*t8+t9) % 32)] * dO[t8][t6][(-1023*t8+t9) / 32][(-1023*t8+t9) % 32]);;
          }
        }
      }
    }
  }
}
}
