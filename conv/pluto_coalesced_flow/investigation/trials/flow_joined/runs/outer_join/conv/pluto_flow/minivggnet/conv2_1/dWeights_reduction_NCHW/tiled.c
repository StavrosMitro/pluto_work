#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[64][32][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t5=0;t5<=3;t5++) {
    for (t6=15*t5;t6<=15*t5+15;t6++) {
      for (t7=32*t1;t7<=32*t1+31;t7++) {
        for (t8=0;t8<=31;t8++) {
          for (t9=0;t9<=2;t9++) {
            for (t10=0;t10<=2;t10++) {
              for (t11=max(ceild(128*t6-15,15),128*t5);t11<=min(floord(128*t6+127,15),128*t5+127);t11++) {
                for (t12=max(15*t11,128*t6);t12<=min(15*t11+15,128*t6+127);t12++) {
                  dW[t7][t8][t9][t10] += (I[t11 / 16][t8][(t11 % 16) + t9][t10 + (-15*t11+t12)] * dO[t11 / 16][t7][t11 % 16][(-15*t11+t12)]);;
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
