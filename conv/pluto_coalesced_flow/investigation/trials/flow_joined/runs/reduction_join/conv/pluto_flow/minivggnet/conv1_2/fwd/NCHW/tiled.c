#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[32][32][32][32];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t3=0;t3<=3;t3++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=8*t3;t7<=8*t3+7;t7++) {
      for (t8=0;t8<=31;t8++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          O[t6][t7][t8][t9] = bias[t7];;
        }
      }
    }
  }
}
for (t3=0;t3<=1;t3++) {
  for (t6=0;t6<=3;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=24*t3;t8<=min(31,24*t3+23);t8++) {
        for (t9=0;t9<=31;t9++) {
          for (t10=88*t6;t10<=min(287,88*t6+87);t10++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              O[t7][t8][t9][t11] += (I[t7][t10 / 9][t9 + t10 / 3 - 3 * (t10 / 9)][(t10 % 3) + t11] * W[t8][t10 / 9][t10 / 3 - 3 * (t10 / 9)][t10 % 3]);;
            }
          }
        }
      }
    }
  }
}
}
