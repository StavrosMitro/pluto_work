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
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=2;t2++) {
    for (t5=0;t5<=10;t5++) {
      for (t6=15*t5;t6<=min(160,15*t5+15);t6++) {
        for (t7=32*t1;t7<=32*t1+31;t7++) {
          for (t8=24*t2;t8<=min(63,24*t2+23);t8++) {
            for (t9=0;t9<=2;t9++) {
              for (t10=max(ceild(16*t6-5,5),48*t5);t10<=min(min(511,floord(16*t6+15,5)),48*t5+47);t10++) {
                for (t11=max(15*t10,48*t6);t11<=min(15*t10+15,48*t6+47);t11++) {
                  lbv=0;
                  ubv=2;
#pragma ivdep
#pragma vector always
                  for (t12=lbv;t12<=ubv;t12++) {
                    dW[t7][t8][t9][t12] += (I[t10 / 16][t8][(t10 % 16) + t9][t12 + (-15*t10+t11)] * dO[t10 / 16][t7][t10 % 16][(-15*t10+t11)]);;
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
}
