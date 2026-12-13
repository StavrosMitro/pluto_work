#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][288];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t4=0;t4<=31;t4++) {
  lbv=0;
  ubv=287;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    dW[t4][t5] = 0;;
  }
}
for (t5=0;t5<=1;t5++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=max(0,ceild(1024*t5-33,33));t7<=31;t7++) {
      for (t8=max(31744*t5,1023*t7);t8<=min(31744*t5+31743,1023*t7+1023);t8++) {
        lbv=0;
        ubv=287;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          dW[t6][t9] += (I[t7][t9 / 9][t9 / 3 - 3 * (t9 / 9) + (-1023*t7+t8) / 32][(t9 % 3) + ((-1023*t7+t8) % 32)] * dO[t7][t6][(-1023*t7+t8) / 32][(-1023*t7+t8) % 32]);;
        }
      }
    }
  }
}
}
