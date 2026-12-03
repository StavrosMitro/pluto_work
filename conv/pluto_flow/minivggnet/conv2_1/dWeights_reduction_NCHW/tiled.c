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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t5=0;t5<=1;t5++) {
      for (t6=15*t5;t6<=min(20,15*t5+15);t6++) {
        for (t7=max(240*t5,16*t6-1);t7<=min(min(320,240*t5+240),16*t6+15);t7++) {
          for (t8=32*t1;t8<=32*t1+31;t8++) {
            for (t9=16*t2;t9<=16*t2+15;t9++) {
              for (t10=0;t10<=2;t10++) {
                for (t11=0;t11<=2;t11++) {
                  for (t12=max(ceild(t7-10,10),24*t5);t12<=min(min(31,floord(t7,10)),24*t5+23);t12++) {
                    for (t13=max(max(ceild(8*t7-5*t12-5,5),15*t12),24*t6);t13<=min(min(floord(8*t7-5*t12+7,5),15*t12+15),24*t6+23);t13++) {
                      for (t14=max(24*t7,15*t12+15*t13);t14<=min(24*t7+23,15*t12+15*t13+15);t14++) {
                        dW[t8][t9][t10][t11] += (I[t12][t9][t10 + (-15*t12+t13)][t11 + (-15*t12-15*t13+t14)] * dO[t12][t8][(-15*t12+t13)][(-15*t12-15*t13+t14)]);;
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
}
