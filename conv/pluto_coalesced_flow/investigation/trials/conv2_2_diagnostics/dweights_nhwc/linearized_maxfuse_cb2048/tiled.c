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
for (t3=0;t3<=2;t3++) {
  for (t5=0;t5<=93;t5++) {
    if (t5 == 0) {
      for (t6=0;t6<=2;t6++) {
        for (t7=0;t7<=2;t7++) {
          for (t8=24*t3;t8<=min(63,24*t3+23);t8++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              dW[t6][t7][t8][t10] = 0;;
              dW[t6][t7][t8][t10] += (I[0 / 256][t6 + 0 / 16 - 16 * (0 / 256)][(0 % 16) + t7][t8] * dO[0 / 256][0 / 16 - 16 * (0 / 256)][0 % 16][t10]);;
            }
            for (t9=1;t9<=87;t9++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                dW[t6][t7][t8][t10] += (I[t9 / 256][t6 + t9 / 16 - 16 * (t9 / 256)][(t9 % 16) + t7][t8] * dO[t9 / 256][t9 / 16 - 16 * (t9 / 256)][t9 % 16][t10]);;
              }
            }
          }
        }
      }
    }
    if (t5 >= 1) {
      for (t6=0;t6<=2;t6++) {
        for (t7=0;t7<=2;t7++) {
          for (t8=24*t3;t8<=min(63,24*t3+23);t8++) {
            for (t9=88*t5;t9<=min(8191,88*t5+87);t9++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                dW[t6][t7][t8][t10] += (I[t9 / 256][t6 + t9 / 16 - 16 * (t9 / 256)][(t9 % 16) + t7][t8] * dO[t9 / 256][t9 / 16 - 16 * (t9 / 256)][t9 % 16][t10]);;
              }
            }
          }
        }
      }
    }
  }
}
}
