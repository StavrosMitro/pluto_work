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
  int t1, t2, t3, t4, t5, t6, t7;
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
  for (t3=0;t3<=63;t3++) {
    for (t4=15*t3;t4<=15*t3+15;t4++) {
      for (t5=max(ceild(8*t4-15,15),8*t3);t5<=min(floord(8*t4+7,15),8*t3+7);t5++) {
        for (t6=max(8*t4,15*t5);t6<=min(8*t4+7,15*t5+15);t6++) {
          lbv=32*t2;
          ubv=32*t2+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            dW[t7] += (I[t5 / 16][t7 / 9 - 64 * (t7 / 576)][(t5 % 16) + t7 / 3 - 3 * (t7 / 9)][(t7 % 3) + (-15*t5+t6)] * dO[t5 / 16][t7 / 576][t5 % 16][(-15*t5+t6)]);;
          }
        }
      }
    }
  }
}
}
