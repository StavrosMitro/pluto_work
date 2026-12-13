#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[36864];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=1151;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    dW[t3] = 0;;
  }
}
for (t2=0;t2<=1151;t2++) {
  for (t3=0;t3<=1023;t3++) {
    for (t4=8*t3;t4<=8*t3+7;t4++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        dW[t5] += (I[t4 / 256][t5 / 9 - 64 * (t5 / 576)][t5 / 3 - 3 * (t5 / 9) + t4 / 16 - 16 * (t4 / 256)][(t5 % 3) + (t4 % 16)] * dO[t4 / 256][t5 / 576][t4 / 16 - 16 * (t4 / 256)][t4 % 16]);;
      }
    }
  }
}
}
