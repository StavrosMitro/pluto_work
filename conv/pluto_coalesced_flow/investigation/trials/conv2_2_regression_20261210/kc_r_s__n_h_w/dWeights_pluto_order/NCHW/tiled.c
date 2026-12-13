#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[4096][3][3];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t2=0;t2<=127;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    for (t6=0;t6<=2;t6++) {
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
for (t2=0;t2<=127;t2++) {
  for (t7=0;t7<=3;t7++) {
    for (t8=32*t2;t8<=32*t2+31;t8++) {
      for (t9=0;t9<=2;t9++) {
        for (t10=max(0,ceild(127*t7-15,15));t10<=min(31,floord(127*t7+126,15));t10++) {
          for (t11=max(ceild(2032*t7-15*t10-15,15),15*t10);t11<=min(floord(2032*t7-15*t10+2031,15),15*t10+15);t11++) {
            for (t12=max(2032*t7,15*t10+15*t11);t12<=min(2032*t7+2031,15*t10+15*t11+15);t12++) {
              lbv=0;
              ubv=2;
#pragma ivdep
#pragma vector always
              for (t13=lbv;t13<=ubv;t13++) {
                dW[t8][t9][t13] += (I[t10][t8 % 64][t9 + (-15*t10+t11)][t13 + (-15*t10-15*t11+t12)] * dO[t10][t8 / 64][(-15*t10+t11)][(-15*t10-15*t11+t12)]);;
              }
            }
          }
        }
      }
    }
  }
}
}
