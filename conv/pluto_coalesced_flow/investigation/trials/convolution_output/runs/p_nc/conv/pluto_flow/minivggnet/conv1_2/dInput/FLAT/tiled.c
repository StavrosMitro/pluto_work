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
float dI[1024][1088];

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
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=2;t3++) {
    for (t4=32*t2;t4<=32*t2+31;t4++) {
      lbv=512*t3;
      ubv=min(1087,512*t3+511);
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        dI[t4][t5] = 0;;
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=2;t3++) {
    for (t4=0;t4<=35;t4++) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t6=8*t4;t6<=8*t4+7;t6++) {
          lbv=512*t3;
          ubv=min(1087,512*t3+511);
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            dI[t5][t7] += (dO[t5 / 32][t6 / 9][t7 + t6 + 31 * (t6 / 3) - 102 * (t6 / 9)] * W[t6 / 9][t5 % 32][-(t6 / 3) + 3 * (t6 / 9) + 2][-(t6 % 3) + 2]);;
          }
        }
      }
    }
  }
}
}
