#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][3][1158];
float W[32][3][3][3];
float bias[32];
float O[1024][1088];

void fwd_FLAT(void)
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
        O[t4][t5] = bias[t4 % 32];;
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=2;t3++) {
    for (t4=0;t4<=3;t4++) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t6=8*t4;t6<=min(26,8*t4+7);t6++) {
          lbv=512*t3;
          ubv=min(1087,512*t3+511);
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            O[t5][t7] += (I[t5 / 32][t6 / 9][t7 + t6 + 31 * (t6 / 3) - 102 * (t6 / 9)] * W[t5 % 32][t6 / 9][t6 / 3 - 3 * (t6 / 9)][t6 % 3]);;
          }
        }
      }
    }
  }
}
}
