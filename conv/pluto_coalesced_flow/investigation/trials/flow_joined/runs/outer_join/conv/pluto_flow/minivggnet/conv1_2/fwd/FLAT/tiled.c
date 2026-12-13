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

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t3=0;t3<=3;t3++) {
  for (t4=0;t4<=2;t4++) {
    for (t5=0;t5<=31;t5++) {
      for (t6=8*t3;t6<=8*t3+7;t6++) {
        lbv=512*t4;
        ubv=min(1087,512*t4+511);
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          O[t5][t6][t7] = bias[t6];;
        }
      }
    }
  }
}
for (t4=0;t4<=2;t4++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=31;t8++) {
      for (t9=0;t9<=95;t9++) {
        for (t10=2*t9;t10<=2*t9+2;t10++) {
          lbv=512*t4;
          ubv=min(1087,512*t4+511);
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            O[t7][t8][t11] += (I[t7][t9 / 3][34 * (t9 % 3) + t11 + (-2*t9+t10)] * W[t8][t9 / 3][t9 % 3][(-2*t9+t10)]);;
          }
        }
      }
    }
  }
}
}
