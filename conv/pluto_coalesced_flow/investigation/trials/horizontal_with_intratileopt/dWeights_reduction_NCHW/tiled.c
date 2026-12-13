#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][64][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=2;t2++) {
    for (t5=0;t5<=93;t5++) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        for (t7=24*t2;t7<=min(63,24*t2+23);t7++) {
          for (t8=0;t8<=2;t8++) {
            for (t9=88*t5;t9<=min(8191,88*t5+87);t9++) {
              lbv=0;
              ubv=2;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                dW[t6][t7][t8][t10] += (I[t9 / 256][t7][t8 + t9 / 16 - 16 * (t9 / 256)][(t9 % 16) + t10] * dO[t9 / 256][t6][t9 / 16 - 16 * (t9 / 256)][t9 % 16]);;
              }
            }
          }
        }
      }
    }
  }
}
}
