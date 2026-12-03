#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float dI[32][4096], dO[32][512], WT[512][4096];

float W[4096][512];

void prepare_weights(void)
{
    for (int c = 0; c < 4096; ++c)
        for (int k = 0; k < 512; ++k)
            WT[k][c] = W[c][k];
}

void kernel(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t3=0;t3<=7;t3++) {
  for (t4=0;t4<=31;t4++) {
    lbv=512*t3;
    ubv=512*t3+511;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      dI[t4][t5] = 0.0f;;
    }
  }
}
for (t3=0;t3<=7;t3++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=0;t6<=511;t6++) {
      lbv=512*t3;
      ubv=512*t3+511;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dI[t5][t7] += (dO[t5][t6] * WT[t6][t7]);;
      }
    }
  }
}
}
