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
float dI[1048576];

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
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=32767;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    dI[t3] = 0;;
  }
}
for (t2=0;t2<=32767;t2++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=8*t5;t6<=8*t5+8;t6++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dI[t7] += (dO[t7 / 32768][t5][t7 / 32 - 32 * (t7 / 1024) + (-8*t5+t6) / 3][(t7 % 32) + ((-8*t5+t6) % 3)] * W[t5][t7 / 1024 - 32 * (t7 / 32768)][-((-8*t5+t6) / 3) + 2][-((-8*t5+t6) % 3) + 2]);;
      }
    }
  }
}
}
