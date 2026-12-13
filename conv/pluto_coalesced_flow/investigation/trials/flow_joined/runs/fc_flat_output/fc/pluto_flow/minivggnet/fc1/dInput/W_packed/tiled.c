#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float dI[131072], dO[32][512], WT[512][4096];

float W[4096][512];

void prepare_weights(void)
{
    for (int c = 0; c < 4096; ++c)
        for (int k = 0; k < 512; ++k)
            WT[k][c] = W[c][k];
}

void kernel(void)
{
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=4095;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    dI[t3] = 0.0f;;
  }
}
for (t2=0;t2<=4095;t2++) {
  for (t4=0;t4<=511;t4++) {
    lbv=32*t2;
    ubv=32*t2+31;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      dI[t5] += (dO[t5 / 4096][t4] * WT[t4][t5 % 4096]);;
    }
  }
}
}
