#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][1158];
float W[32][32][3][3];
float bias[32];
float O[32][32][1088];

/* v2 change 5: one reduction pass over q = 9c + 3r + s; all 32 output channels in the scop, so the k tile is
 * Pluto's choice (the 2026-12-13 board test split k into blocks of 16 outside the scop). Bias pass separate. */
void fwd_FLAT(void)
{
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int t = 0; t < 1088; ++t)
                O[n][k][t] = bias[k];

  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t3=0;t3<=2;t3++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=287;t7++) {
        lbv=512*t3;
        ubv=min(1087,512*t3+511);
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          O[t5][t6][t8] += (I[t5][t7 / 9][t8 + t7 + 31 * (t7 / 3) - 102 * (t7 / 9)] * W[t6][t7 / 9][t7 / 3 - 3 * (t7 / 9)][t7 % 3]);;
        }
      }
    }
  }
}
}
