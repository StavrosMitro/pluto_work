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
float dI[1114112];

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
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=34815;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    dI[t3] = 0;;
  }
}
for (t2=0;t2<=34815;t2++) {
  for (t3=0;t3<=11;t3++) {
    for (t4=2*t3;t4<=2*t3+2;t4++) {
      for (t5=max(8*t3,4*t4-1);t5<=min(8*t3+7,4*t4+3);t5++) {
        for (t6=max(8*t4,2*t5);t6<=min(8*t4+7,2*t5+2);t6++) {
          lbv=32*t2;
          ubv=32*t2+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            dI[t7] += (dO[t7 / 34816][t5 / 3][(t7 % 1088) + 34 * (t5 % 3) + (-2*t5+t6)] * W[t5 / 3][t7 / 1088 - 32 * (t7 / 34816)][-(t5 % 3) + 2][-(-2*t5+t6) + 2]);;
          }
        }
      }
    }
  }
}
}
