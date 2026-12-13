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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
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
    for (t6=0;t6<=93;t6++) {
      for (t7=32*t2;t7<=32*t2+31;t7++) {
        for (t8=24*t3;t8<=min(63,24*t3+23);t8++) {
          for (t9=0;t9<=2;t9++) {
            for (t10=88*t6;t10<=min(8191,88*t6+87);t10++) {
              lbv=0;
              ubv=2;
#pragma ivdep
#pragma vector always
              for (t11=lbv;t11<=ubv;t11++) {
                dW[t7][t8][t9][t11] += (I[t10 / 256][t8][t9 + t10 / 16 - 16 * (t10 / 256)][(t10 % 16) + t11] * dO[t10 / 256][t7][t10 / 16 - 16 * (t10 / 256)][t10 % 16]);;
              }
            }
          }
        }
      }
    }
  }
}
}
