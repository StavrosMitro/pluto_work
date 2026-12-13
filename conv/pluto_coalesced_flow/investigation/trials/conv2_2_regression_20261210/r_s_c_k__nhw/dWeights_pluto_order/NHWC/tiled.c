#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float dW[3][3][64][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t4=0;t4<=1;t4++) {
  for (t6=0;t6<=2;t6++) {
    for (t7=0;t7<=2;t7++) {
      for (t8=32*t4;t8<=32*t4+31;t8++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          dW[t6][t7][t8][t9] = 0;;
        }
      }
    }
  }
}
for (t4=0;t4<=2;t4++) {
  for (t6=0;t6<=93;t6++) {
    for (t7=0;t7<=2;t7++) {
      for (t8=0;t8<=2;t8++) {
        for (t9=24*t4;t9<=min(63,24*t4+23);t9++) {
          for (t10=88*t6;t10<=min(8191,88*t6+87);t10++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              dW[t7][t8][t9][t11] += (I[t10 / 256][t7 + t10 / 16 - 16 * (t10 / 256)][(t10 % 16) + t8][t9] * dO[t10 / 256][t10 / 16 - 16 * (t10 / 256)][t10 % 16][t11]);;
            }
          }
        }
      }
    }
  }
}
}
