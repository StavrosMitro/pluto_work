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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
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
  for (t6=0;t6<=31;t6++) {
    for (t7=15*t6;t7<=15*t6+15;t7++) {
      for (t8=15*t6+15*t7;t8<=15*t6+15*t7+15;t8++) {
        lbv=32*t2;
        ubv=32*t2+31;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          dW[t9] += (I[t6][t9 / 9 - 64 * (t9 / 576)][(-15*t6+t7) + t9 / 3 - 3 * (t9 / 9)][(t9 % 3) + (-15*t6-15*t7+t8)] * dO[t6][t9 / 576][(-15*t6+t7)][(-15*t6-15*t7+t8)]);;
        }
      }
    }
  }
}
}
