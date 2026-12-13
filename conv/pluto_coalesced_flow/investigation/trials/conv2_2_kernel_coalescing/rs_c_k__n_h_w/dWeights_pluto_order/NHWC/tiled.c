#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float dW[9][64][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t3=0;t3<=1;t3++) {
  for (t5=0;t5<=8;t5++) {
    for (t6=32*t3;t6<=32*t3+31;t6++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dW[t5][t6][t7] = 0;;
      }
    }
  }
}
for (t3=0;t3<=7;t3++) {
  for (t5=0;t5<=3;t5++) {
    for (t6=15*t5;t6<=15*t5+15;t6++) {
      for (t7=max(15*t5+15*t6,16*t6-2);t7<=min(min(240*t5+240,16*t6+15),15*t5+15*t6+28);t7++) {
        for (t8=0;t8<=8;t8++) {
          for (t9=8*t3;t9<=8*t3+7;t9++) {
            for (t10=max(max(max(ceild(8*t6-15,15),ceild(-120*t6+8*t7-120,15)),ceild(t7-30,30)),8*t5);t10<=min(min(floord(-120*t6+8*t7+7,15),floord(t7,30)),8*t5+7);t10++) {
              for (t11=max(max(ceild(8*t7-15*t10-15,15),15*t10),8*t6);t11<=min(min(floord(8*t7-15*t10+7,15),15*t10+15),8*t6+7);t11++) {
                for (t12=max(8*t7,15*t10+15*t11);t12<=min(8*t7+7,15*t10+15*t11+15);t12++) {
                  lbv=0;
                  ubv=63;
#pragma ivdep
#pragma vector always
                  for (t13=lbv;t13<=ubv;t13++) {
                    dW[t8][t9][t13] += (I[t10][(-15*t10+t11) + t8 / 3][(t8 % 3) + (-15*t10-15*t11+t12)][t9] * dO[t10][(-15*t10+t11)][(-15*t10-15*t11+t12)][t13]);;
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
