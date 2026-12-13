#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][576];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t3=0;t3<=63;t3++) {
      for (t4=15*t3;t4<=15*t3+15;t4++) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          for (t6=max(ceild(8*t4-15,15),8*t3);t6<=min(floord(8*t4+7,15),8*t3+7);t6++) {
            for (t7=max(8*t4,15*t6);t7<=min(8*t4+7,15*t6+15);t7++) {
              lbv=512*t2;
              ubv=min(575,512*t2+511);
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                dW[t5][t8] += (I[t6 / 16][t8 / 9][(t6 % 16) + t8 / 3 - 3 * (t8 / 9)][(t8 % 3) + (-15*t6+t7)] * dO[t6 / 16][t5][t6 % 16][(-15*t6+t7)]);;
              }
            }
          }
        }
      }
    }
  }
}
}
