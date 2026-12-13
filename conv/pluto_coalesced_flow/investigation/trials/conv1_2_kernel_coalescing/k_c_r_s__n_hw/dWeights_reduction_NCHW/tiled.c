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
  for (t6=0;t6<=372;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=24*t2;t8<=min(31,24*t2+23);t8++) {
        for (t9=0;t9<=2;t9++) {
          for (t10=max(0,ceild(8*t6-93,93));t10<=min(31,floord(8*t6+7,93));t10++) {
            for (t11=max(1023*t10,88*t6);t11<=min(1023*t10+1023,88*t6+87);t11++) {
              lbv=0;
              ubv=2;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                dW[t7][t8][t9][t12] += (I[t10][t8][t9 + (-1023*t10+t11) / 32][((-1023*t10+t11) % 32) + t12] * dO[t10][t7][(-1023*t10+t11) / 32][(-1023*t10+t11) % 32]);;
              }
            }
          }
        }
      }
    }
  }
}
}
