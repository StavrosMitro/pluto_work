#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][32][3][3];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=2;t8++) {
      lbv=0;
      ubv=2;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        dW[t6][t7][t8][t9] = 0;;
      }
    }
  }
}
for (t3=0;t3<=3;t3++) {
  for (t6=0;t6<=3;t6++) {
    for (t7=31*t6;t7<=31*t6+31;t7++) {
      for (t8=max(31*t6+31*t7,32*t7-4);t8<=min(min(992*t6+992,32*t7+31),31*t6+31*t7+58);t8++) {
        for (t9=0;t9<=31;t9++) {
          for (t10=8*t3;t10<=8*t3+7;t10++) {
            for (t11=0;t11<=2;t11++) {
              for (t12=max(max(max(ceild(8*t7-31,31),ceild(-248*t7+8*t8-248,31)),ceild(t8-124,124)),8*t6);t12<=min(min(floord(-248*t7+8*t8+7,31),floord(t8,124)),8*t6+7);t12++) {
                for (t13=max(max(ceild(8*t8-31*t12-31,31),31*t12),8*t7);t13<=min(min(floord(8*t8-31*t12+7,31),31*t12+31),8*t7+7);t13++) {
                  for (t14=max(8*t8,31*t12+31*t13);t14<=min(8*t8+7,31*t12+31*t13+31);t14++) {
                    lbv=0;
                    ubv=2;
#pragma ivdep
#pragma vector always
                    for (t15=lbv;t15<=ubv;t15++) {
                      dW[t9][t10][t11][t15] += (I[t12][t10][t11 + (-31*t12+t13)][t15 + (-31*t12-31*t13+t14)] * dO[t12][t9][(-31*t12+t13)][(-31*t12-31*t13+t14)]);;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}
}
