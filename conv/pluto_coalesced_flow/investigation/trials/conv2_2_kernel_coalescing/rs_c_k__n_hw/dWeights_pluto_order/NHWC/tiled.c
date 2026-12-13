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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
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
for (t6=0;t6<=2;t6++) {
  for (t7=0;t7<=8;t7++) {
    for (t8=0;t8<=63;t8++) {
      for (t9=max(0,ceild(4064*t6-255,255));t9<=min(31,floord(4064*t6+4063,255));t9++) {
        for (t10=max(4064*t6,255*t9);t10<=min(4064*t6+4063,255*t9+255);t10++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            dW[t7][t8][t11] += (I[t9][t7 / 3 + (-255*t9+t10) / 16][(t7 % 3) + ((-255*t9+t10) % 16)][t8] * dO[t9][(-255*t9+t10) / 16][(-255*t9+t10) % 16][t11]);;
          }
        }
      }
    }
  }
}
}
