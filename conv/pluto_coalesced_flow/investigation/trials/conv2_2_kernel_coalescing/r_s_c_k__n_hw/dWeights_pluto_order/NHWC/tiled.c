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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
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
  for (t7=0;t7<=92;t7++) {
    for (t8=0;t8<=2;t8++) {
      for (t9=0;t9<=2;t9++) {
        for (t10=24*t4;t10<=min(63,24*t4+23);t10++) {
          for (t11=max(0,ceild(88*t7-255,255));t11<=min(31,floord(88*t7+87,255));t11++) {
            for (t12=max(255*t11,88*t7);t12<=min(255*t11+255,88*t7+87);t12++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t13=lbv;t13<=ubv;t13++) {
                dW[t8][t9][t10][t13] += (I[t11][t8 + (-255*t11+t12) / 16][((-255*t11+t12) % 16) + t9][t10] * dO[t11][(-255*t11+t12) / 16][(-255*t11+t12) % 16][t13]);;
              }
            }
          }
        }
      }
    }
  }
}
}
