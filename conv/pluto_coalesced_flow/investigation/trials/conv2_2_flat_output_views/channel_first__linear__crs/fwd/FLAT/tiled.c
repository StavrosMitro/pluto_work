#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[2048][288];

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=35;t3++) {
    for (t4=8*t3;t4<=8*t3+7;t4++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[64 * t5 - 2047 * (t5 / 32)][t4] = bias[t5 / 32];;
      }
    }
  }
}
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=35;t3++) {
    for (t4=0;t4<=71;t4++) {
      for (t5=8*t3;t5<=8*t3+7;t5++) {
        for (t6=8*t4;t6<=8*t4+7;t6++) {
          lbv=32*t2;
          ubv=32*t2+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            O[64 * t7 - 2047 * (t7 / 32)][t5] += (I[t7 % 32][t6 / 9][6 * (t6 % 9) - 5 * (t6 % 3) + t5] * W[t7 / 32][t6 / 9][t6 / 3 - 3 * (t6 / 9)][t6 % 3]);;
          }
        }
      }
    }
  }
}
}
