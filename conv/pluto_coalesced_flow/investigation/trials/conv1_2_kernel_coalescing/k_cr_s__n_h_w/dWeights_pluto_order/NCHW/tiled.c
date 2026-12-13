#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][96][3];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t3=0;t3<=2;t3++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=32*t3;t6<=32*t3+31;t6++) {
      lbv=0;
      ubv=2;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dW[t5][t6][t7] = 0;;
      }
    }
  }
}
for (t3=0;t3<=3;t3++) {
  for (t5=0;t5<=1;t5++) {
    for (t6=31*t5;t6<=min(-t5+42,31*t5+31);t6++) {
      for (t7=max(31*t5+31*t6,32*t6-2);t7<=min(min(min(1322,992*t5+992),32*t6+31),31*t5+31*t6+60);t7++) {
        for (t8=0;t8<=31;t8++) {
          for (t9=24*t3;t9<=24*t3+23;t9++) {
            for (t10=max(max(max(ceild(24*t6-31,31),ceild(-744*t6+24*t7-744,31)),ceild(3*t7-124,124)),24*t5);t10<=min(min(min(31,floord(-744*t6+24*t7+23,31)),floord(3*t7+2,124)),24*t5+23);t10++) {
              for (t11=max(max(ceild(24*t7-31*t10-31,31),31*t10),24*t6);t11<=min(min(floord(24*t7-31*t10+23,31),31*t10+31),24*t6+23);t11++) {
                for (t12=max(24*t7,31*t10+31*t11);t12<=min(24*t7+23,31*t10+31*t11+31);t12++) {
                  lbv=0;
                  ubv=2;
#pragma ivdep
#pragma vector always
                  for (t13=lbv;t13<=ubv;t13++) {
                    dW[t8][t9][t13] += (I[t10][t9 / 3][(t9 % 3) + (-31*t10+t11)][t13 + (-31*t10-31*t11+t12)] * dO[t10][t8][(-31*t10+t11)][(-31*t10-31*t11+t12)]);;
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
