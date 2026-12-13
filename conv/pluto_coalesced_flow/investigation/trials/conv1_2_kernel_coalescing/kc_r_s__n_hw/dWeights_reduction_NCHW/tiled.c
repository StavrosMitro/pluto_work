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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t5=0;t5<=16;t5++) {
    for (t6=32*t1;t6<=32*t1+31;t6++) {
      for (t7=0;t7<=2;t7++) {
        for (t8=max(0,ceild(680*t5-341,341));t8<=min(31,floord(680*t5+679,341));t8++) {
          for (t9=max(2040*t5,1023*t8);t9<=min(2040*t5+2039,1023*t8+1023);t9++) {
            lbv=0;
            ubv=2;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              dW[t6][t7][t10] += (I[t8][t6 % 32][t7 + (-1023*t8+t9) / 32][((-1023*t8+t9) % 32) + t10] * dO[t8][t6 / 32][(-1023*t8+t9) / 32][(-1023*t8+t9) % 32]);;
            }
          }
        }
      }
    }
  }
}
}
