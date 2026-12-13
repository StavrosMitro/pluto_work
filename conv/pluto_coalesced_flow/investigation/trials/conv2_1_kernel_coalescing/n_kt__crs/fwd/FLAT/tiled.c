#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_1, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][326];
float W[64][32][3][3];
float bias[64];
float O[32][18432];

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t3=0;t3<=35;t3++) {
  for (t4=0;t4<=31;t4++) {
    lbv=512*t3;
    ubv=512*t3+511;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      O[t4][t5] = bias[t5 / 288];;
    }
  }
}
for (t3=0;t3<=35;t3++) {
  for (t4=0;t4<=35;t4++) {
    for (t5=0;t5<=31;t5++) {
      for (t6=8*t4;t6<=8*t4+7;t6++) {
        lbv=512*t3;
        ubv=512*t3+511;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          O[t5][t7] += (I[t5][t6 / 9][(t7 % 288) + 6 * (t6 % 9) - 5 * (t6 % 3)] * W[t7 / 288][t6 / 9][t6 / 3 - 3 * (t6 / 9)][t6 % 3]);;
        }
      }
    }
  }
}
}
