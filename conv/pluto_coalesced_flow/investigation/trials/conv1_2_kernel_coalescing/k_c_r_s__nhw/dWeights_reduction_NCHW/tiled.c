#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][32][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t5=0;t5<=372;t5++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=24*t2;t7<=min(31,24*t2+23);t7++) {
        for (t8=0;t8<=2;t8++) {
          for (t9=88*t5;t9<=min(32767,88*t5+87);t9++) {
            lbv=0;
            ubv=2;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              dW[t6][t7][t8][t10] += (I[t9 / 1024][t7][t8 + t9 / 32 - 32 * (t9 / 1024)][(t9 % 32) + t10] * dO[t9 / 1024][t6][t9 / 32 - 32 * (t9 / 1024)][t9 % 32]);;
            }
          }
        }
      }
    }
  }
}
}
