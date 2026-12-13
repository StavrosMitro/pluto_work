#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[1024][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t6=0;t6<=15;t6++) {
    for (t7=32*t1;t7<=32*t1+31;t7++) {
      for (t8=0;t8<=2;t8++) {
        for (t9=max(0,ceild(127*t6-62,62));t9<=min(31,floord(127*t6+126,62));t9++) {
          for (t10=max(ceild(2032*t6-31*t9-31,31),31*t9);t10<=min(floord(2032*t6-31*t9+2031,31),31*t9+31);t10++) {
            for (t11=max(2032*t6,31*t9+31*t10);t11<=min(2032*t6+2031,31*t9+31*t10+31);t11++) {
              lbv=0;
              ubv=2;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                dW[t7][t8][t12] += (I[t9][t7 % 32][t8 + (-31*t9+t10)][t12 + (-31*t9-31*t10+t11)] * dO[t9][t7 / 32][(-31*t9+t10)][(-31*t9-31*t10+t11)]);;
              }
            }
          }
        }
      }
    }
  }
}
}
