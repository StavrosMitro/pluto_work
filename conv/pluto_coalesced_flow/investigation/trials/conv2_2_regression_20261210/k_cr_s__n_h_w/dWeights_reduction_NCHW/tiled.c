#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][192][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=7;t2++) {
    for (t4=0;t4<=1;t4++) {
      for (t5=15*t4;t5<=min(20,15*t4+15);t5++) {
        for (t6=max(240*t4,16*t5-1);t6<=min(min(320,240*t4+240),16*t5+15);t6++) {
          for (t7=32*t1;t7<=32*t1+31;t7++) {
            for (t8=24*t2;t8<=24*t2+23;t8++) {
              for (t9=max(ceild(t6-10,10),24*t4);t9<=min(min(31,floord(t6,10)),24*t4+23);t9++) {
                for (t10=max(max(ceild(8*t6-5*t9-5,5),24*t5),15*t9);t10<=min(min(floord(8*t6-5*t9+7,5),24*t5+23),15*t9+15);t10++) {
                  for (t11=max(24*t6,15*t9+15*t10);t11<=min(24*t6+23,15*t9+15*t10+15);t11++) {
                    lbv=0;
                    ubv=2;
#pragma ivdep
#pragma vector always
                    for (t12=lbv;t12<=ubv;t12++) {
                      dW[t7][t8][t12] += (I[t9][t8 / 3][(t8 % 3) + (-15*t9+t10)][t12 + (-15*t9-15*t10+t11)] * dO[t9][t7][(-15*t9+t10)][(-15*t9-15*t10+t11)]);;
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
}
