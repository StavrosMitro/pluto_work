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
  for (t2=0;t2<=3;t2++) {
    for (t5=0;t5<=3;t5++) {
      for (t6=15*t5;t6<=15*t5+15;t6++) {
        for (t7=max(15*t5+15*t6,16*t6-2);t7<=min(min(240*t5+240,16*t6+15),15*t5+15*t6+28);t7++) {
          for (t8=32*t1;t8<=32*t1+31;t8++) {
            for (t9=8*t2;t9<=8*t2+7;t9++) {
              for (t10=0;t10<=2;t10++) {
                for (t11=max(max(max(ceild(8*t6-15,15),ceild(-120*t6+8*t7-120,15)),ceild(t7-30,30)),8*t5);t11<=min(min(floord(-120*t6+8*t7+7,15),floord(t7,30)),8*t5+7);t11++) {
                  for (t12=max(max(ceild(8*t7-15*t11-15,15),15*t11),8*t6);t12<=min(min(floord(8*t7-15*t11+7,15),15*t11+15),8*t6+7);t12++) {
                    for (t13=max(8*t7,15*t11+15*t12);t13<=min(8*t7+7,15*t11+15*t12+15);t13++) {
                      lbv=0;
                      ubv=2;
#pragma ivdep
#pragma vector always
                      for (t14=lbv;t14<=ubv;t14++) {
                        dW[t8][t9][t10][t14] += (I[t11][t9][t10 + (-15*t11+t12)][t14 + (-15*t11-15*t12+t13)] * dO[t11][t8][(-15*t11+t12)][(-15*t11-15*t12+t13)]);;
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
