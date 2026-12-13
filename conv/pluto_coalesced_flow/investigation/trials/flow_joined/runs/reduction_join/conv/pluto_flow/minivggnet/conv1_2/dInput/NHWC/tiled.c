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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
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
for (t7=0;t7<=31;t7++) {
  for (t8=0;t8<=31;t8++) {
    for (t9=0;t9<=31;t9++) {
      for (t10=0;t10<=31;t10++) {
        for (t11=0;t11<=287;t11++) {
          dI[t7][t8][t9][t10] += (dO[t7][t8 + t11 / 96][t9 + t11 / 32 - 3 * (t11 / 96)][t11 % 32] * W[-(t11 / 96) + 2][-(t11 / 32) + 3 * (t11 / 96) + 2][t10][t11 % 32]);;
        }
      }
    }
  }
}
}
