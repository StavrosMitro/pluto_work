#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[64][64][9];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t6=32*t3;t6<=32*t3+31;t6++) {
        lbv=0;
        ubv=8;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          dW[t5][t6][t7] = 0;;
        }
      }
    }
  }
}
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=7;t3++) {
    for (t5=0;t5<=1;t5++) {
      for (t6=10*t5;t6<=10*t5+10;t6++) {
        for (t7=max(160*t5,16*t6-1);t7<=min(160*t5+160,16*t6+15);t7++) {
          for (t8=32*t2;t8<=32*t2+31;t8++) {
            for (t9=8*t3;t9<=8*t3+7;t9++) {
              for (t10=max(ceild(t7-10,10),16*t5);t10<=min(floord(t7,10),16*t5+15);t10++) {
                for (t11=max(max(ceild(8*t7-5*t10-5,5),15*t10),24*t6);t11<=min(min(floord(8*t7-5*t10+7,5),15*t10+15),24*t6+23);t11++) {
                  for (t12=max(24*t7,15*t10+15*t11);t12<=min(24*t7+23,15*t10+15*t11+15);t12++) {
                    lbv=0;
                    ubv=8;
#pragma ivdep
#pragma vector always
                    for (t13=lbv;t13<=ubv;t13++) {
                      dW[t8][t9][t13] += (I[t10][t9][(-15*t10+t11) + t13 / 3][(t13 % 3) + (-15*t10-15*t11+t12)] * dO[t10][t8][(-15*t10+t11)][(-15*t10-15*t11+t12)]);;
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
