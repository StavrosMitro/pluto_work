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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t5=0;t5<=21;t5++) {
    for (t6=31*t5;t6<=min(661,31*t5+31);t6++) {
      for (t7=0;t7<=31;t7++) {
        for (t8=24*t2;t8<=min(31,24*t2+23);t8++) {
          for (t9=0;t9<=2;t9++) {
            for (t10=max(ceild(48*t6-31,31),48*t5);t10<=min(min(1023,floord(48*t6+47,31)),48*t5+47);t10++) {
              for (t11=max(31*t10,48*t6);t11<=min(31*t10+31,48*t6+47);t11++) {
                lbv=0;
                ubv=2;
#pragma ivdep
#pragma vector always
                for (t12=lbv;t12<=ubv;t12++) {
                  dW[t7][t8][t9][t12] += (I[t10 / 32][t8][(t10 % 32) + t9][t12 + (-31*t10+t11)] * dO[t10 / 32][t7][t10 % 32][(-31*t10+t11)]);;
                }
              }
            }
          }
        }
      }
    }
  }
}
}
