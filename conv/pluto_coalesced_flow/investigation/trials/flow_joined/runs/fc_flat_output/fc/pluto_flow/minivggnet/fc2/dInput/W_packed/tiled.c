#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float dI[16384], dO[32][100], WT[100][512];

float W[512][100];

void prepare_weights(void)
{
    for (int c = 0; c < 512; ++c)
        for (int k = 0; k < 100; ++k)
            WT[k][c] = W[c][k];
}

void kernel(void)
{
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=511;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    dI[t3] = 0.0f;;
  }
}
for (t2=0;t2<=511;t2++) {
  for (t4=0;t4<=99;t4++) {
    lbv=32*t2;
    ubv=32*t2+31;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      dI[t5] += (dO[t5 / 512][t4] * WT[t4][t5 % 512]);;
    }
  }
}
}
