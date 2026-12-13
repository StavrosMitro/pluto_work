#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][3][1158];
float W[32][3][3][3];
float bias[32];
float O[1114112];

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=34815;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    O[t3] = bias[t3 / 1088 - 32 * (t3 / 34816)];;
  }
}
for (t2=0;t2<=34815;t2++) {
  for (t3=0;t3<=3;t3++) {
    for (t4=8*t3;t4<=min(26,8*t3+7);t4++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[t5] += (I[t5 / 34816][t4 / 9][(t5 % 1088) + t4 + 31 * (t4 / 3) - 102 * (t4 / 9)] * W[t5 / 1088 - 32 * (t5 / 34816)][t4 / 9][t4 / 3 - 3 * (t4 / 9)][t4 % 3]);;
      }
    }
  }
}
}
