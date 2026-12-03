#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv1_2 dInput, batch 32, NCHW layout, KCRS weights. */
float dO_raw[32][32][32][32];
float dO[32][32][34][34];
float W[32][32][3][3];
float dI[32][32][32][32];

void pad_dO_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&dO[n][k][h + 1][1], dO_raw[n][k][h], 32);
}

void dInput_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=31;t8++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        dI[t6][t7][t8][t9] = 0;;
      }
    }
  }
}
for (t3=0;t3<=1;t3++) {
  for (t4=0;t4<=1;t4++) {
    for (t6=0;t6<=1;t6++) {
      for (t7=2*t6;t7<=2;t7++) {
        for (t8=max(6*t6,3*t7-1);t8<=min(6*t6+6,3*t7+2);t8++) {
          for (t9=0;t9<=31;t9++) {
            for (t10=16*t3;t10<=16*t3+15;t10++) {
              for (t11=16*t4;t11<=16*t4+15;t11++) {
                for (t12=max(max(24*t6,12*t7-1),4*t8-1);t12<=min(min(31,24*t6+23),4*t8+3);t12++) {
                  for (t13=max(max(2*t12,24*t7),12*t8-t12-1);t13<=min(2*t12+2,24*t7+23);t13++) {
                    for (t14=max(24*t8,2*t12+2*t13);t14<=min(24*t8+23,2*t12+2*t13+2);t14++) {
                      lbv=0;
                      ubv=31;
#pragma ivdep
#pragma vector always
                      for (t15=lbv;t15<=ubv;t15++) {
                        dI[t9][t10][t11][t15] += (dO[t9][t12][t11 + (-2*t12+t13)][t15 + (-2*t12-2*t13+t14)] * W[t12][t10][-(-2*t12+t13) + 2][-(-2*t12-2*t13+t14) + 2]);;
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
