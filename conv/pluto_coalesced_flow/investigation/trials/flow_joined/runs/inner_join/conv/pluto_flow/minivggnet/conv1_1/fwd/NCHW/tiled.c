#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][3][34][34];
float W[32][3][3][3];
float bias[32];
float O[32][32][32][32];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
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
  for (t8=0;t8<=31;t8++) {
    for (t9=24*t3;t9<=min(31,24*t3+23);t9++) {
      for (t10=0;t10<=31;t10++) {
        for (t11=0;t11<=2;t11++) {
          for (t12=8*t11;t12<=8*t11+8;t12++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t13=lbv;t13<=ubv;t13++) {
              O[t8][t9][t10][t13] += (I[t8][t11][t10 + (-8*t11+t12) / 3][((-8*t11+t12) % 3) + t13] * W[t9][t11][(-8*t11+t12) / 3][(-8*t11+t12) % 3]);;
            }
          }
        }
      }
    }
  }
}
}
