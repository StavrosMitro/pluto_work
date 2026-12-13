#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][1158];
float W[32][32][3][3];
float bias[32];
float O[32][34816];

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t3=0;t3<=67;t3++) {
  for (t4=0;t4<=31;t4++) {
    lbv=512*t3;
    ubv=512*t3+511;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      O[t4][t5] = bias[t5 / 1088];;
    }
  }
}
for (t3=0;t3<=67;t3++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=31;t8++) {
      for (t9=2*t8;t9<=2*t8+2;t9++) {
        for (t10=2*t8+2*t9;t10<=2*t8+2*t9+2;t10++) {
          lbv=512*t3;
          ubv=512*t3+511;
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            O[t7][t11] += (I[t7][t8][(t11 % 1088) + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[t11 / 1088][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
          }
        }
      }
    }
  }
}
}
