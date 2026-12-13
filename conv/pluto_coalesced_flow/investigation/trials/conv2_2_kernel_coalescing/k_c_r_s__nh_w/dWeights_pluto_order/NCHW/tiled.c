#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[64][64][3][3];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t6=32*t2;t6<=32*t2+31;t6++) {
      for (t7=32*t3;t7<=32*t3+31;t7++) {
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
  }
}
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=2;t3++) {
    for (t6=0;t6<=10;t6++) {
      for (t7=15*t6;t7<=min(160,15*t6+15);t7++) {
        for (t8=32*t2;t8<=32*t2+31;t8++) {
          for (t9=24*t3;t9<=min(63,24*t3+23);t9++) {
            for (t10=0;t10<=2;t10++) {
              for (t11=max(ceild(16*t7-5,5),48*t6);t11<=min(min(511,floord(16*t7+15,5)),48*t6+47);t11++) {
                for (t12=max(15*t11,48*t7);t12<=min(15*t11+15,48*t7+47);t12++) {
                  lbv=0;
                  ubv=2;
#pragma ivdep
#pragma vector always
                  for (t13=lbv;t13<=ubv;t13++) {
                    dW[t8][t9][t10][t13] += (I[t11 / 16][t9][(t11 % 16) + t10][t13 + (-15*t11+t12)] * dO[t11 / 16][t8][t11 % 16][(-15*t11+t12)]);;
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
