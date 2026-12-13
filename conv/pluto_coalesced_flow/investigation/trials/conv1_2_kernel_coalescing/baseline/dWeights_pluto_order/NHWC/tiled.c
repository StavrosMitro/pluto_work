#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float dW[3][3][32][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t6=0;t6<=2;t6++) {
  for (t7=0;t7<=2;t7++) {
    for (t8=0;t8<=31;t8++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        dW[t6][t7][t8][t9] = 0;;
      }
    }
  }
}
for (t4=0;t4<=3;t4++) {
  for (t6=0;t6<=1;t6++) {
    for (t7=31*t6;t7<=31*t6+31;t7++) {
      for (t8=max(31*t6+31*t7,32*t7-2);t8<=min(min(992*t6+992,32*t7+31),31*t6+31*t7+60);t8++) {
        for (t9=0;t9<=2;t9++) {
          for (t10=0;t10<=2;t10++) {
            for (t11=8*t4;t11<=8*t4+7;t11++) {
              for (t12=max(max(max(ceild(16*t7-31,31),ceild(-496*t7+16*t8-496,31)),ceild(t8-62,62)),16*t6);t12<=min(min(floord(-496*t7+16*t8+15,31),floord(t8,62)),16*t6+15);t12++) {
                for (t13=max(max(ceild(16*t8-31*t12-31,31),31*t12),16*t7);t13<=min(min(floord(16*t8-31*t12+15,31),31*t12+31),16*t7+15);t13++) {
                  for (t14=max(16*t8,31*t12+31*t13);t14<=min(16*t8+15,31*t12+31*t13+31);t14++) {
                    lbv=0;
                    ubv=31;
#pragma ivdep
#pragma vector always
                    for (t15=lbv;t15<=ubv;t15++) {
                      dW[t9][t10][t11][t15] += (I[t12][t9 + (-31*t12+t13)][t10 + (-31*t12-31*t13+t14)][t11] * dO[t12][(-31*t12+t13)][(-31*t12-31*t13+t14)][t15]);;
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
