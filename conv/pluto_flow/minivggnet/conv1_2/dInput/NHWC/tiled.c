#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv1_2 dInput, batch 32, NHWC layout, RSCK weights. */
float dO_raw[32][32][32][32];
float dO[32][34][34][32];
float W[3][3][32][32];
float dI[32][32][32][32];

void pad_dO_NHWC(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            memcpy_vectorized_f32(&dO[n][h + 1][1][0], &dO_raw[n][h][0][0], 32 * 32);
}

void dInput_NHWC(void)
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
for (t9=0;t9<=31;t9++) {
  for (t10=0;t10<=31;t10++) {
    for (t11=0;t11<=31;t11++) {
      for (t12=0;t12<=31;t12++) {
        for (t13=0;t13<=2;t13++) {
          for (t14=2*t13;t14<=2*t13+2;t14++) {
            for (t15=31*t13+31*t14;t15<=31*t13+31*t14+31;t15++) {
              dI[t9][t10][t11][t12] += (dO[t9][t10 + t13][t11 + (-2*t13+t14)][(-31*t13-31*t14+t15)] * W[-t13 + 2][-(-2*t13+t14) + 2][t12][(-31*t13-31*t14+t15)]);;
            }
          }
        }
      }
    }
  }
}
}
