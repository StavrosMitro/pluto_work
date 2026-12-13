#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv1_2 dInput, batch 32, TileMind's padded spatial stream and KCRS weights. */
float dO_raw[32][32][32][32];
float dO[32][32][1158];
float W[32][32][3][3];
float dI[32][32][1088];

void pad_dO_FLAT(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&dO[n][k][34 * (h + 1) + 1], dO_raw[n][k][h], 32);
}

void dInput_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t4=0;t4<=2;t4++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=0;t6<=31;t6++) {
      lbv=512*t4;
      ubv=min(1087,512*t4+511);
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dI[t5][t6][t7] = 0;;
      }
    }
  }
}
for (t4=0;t4<=2;t4++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=31;t8++) {
      for (t9=0;t9<=31;t9++) {
        for (t10=8*t9;t10<=8*t9+8;t10++) {
          lbv=512*t4;
          ubv=min(1087,512*t4+511);
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            dI[t7][t8][t11] += (dO[t7][t9][t11 + (-8*t9+t10) + 31 * ((-8*t9+t10) / 3)] * W[t9][t8][-((-8*t9+t10) / 3) + 2][-((-8*t9+t10) % 3) + 2]);;
          }
        }
      }
    }
  }
}
}
