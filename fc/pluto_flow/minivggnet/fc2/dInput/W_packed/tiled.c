#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float dI[32][512], dO[32][100], WT[100][512];

float W[512][100];

void prepare_weights(void)
{
    for (int c = 0; c < 512; ++c)
        for (int k = 0; k < 100; ++k)
            WT[k][c] = W[c][k];
}

void kernel(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t4=0;t4<=31;t4++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    dI[t4][t5] = 0.0f;;
  }
}
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=99;t6++) {
    lbv=0;
    ubv=511;
#pragma ivdep
#pragma vector always
    for (t7=lbv;t7<=ubv;t7++) {
      dI[t5][t7] += (dO[t5][t6] * WT[t6][t7]);;
    }
  }
}
}
