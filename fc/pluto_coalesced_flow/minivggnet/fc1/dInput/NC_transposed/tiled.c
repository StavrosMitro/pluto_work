#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float dI_T[4096][32], dO_T[512][32], W[4096][512];

void kernel(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=127;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      dI_T[t4][t5] = 0.0f;;
    }
  }
}
for (t2=0;t2<=127;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    for (t6=0;t6<=511;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dI_T[t5][t7] += (W[t5][t6] * dO_T[t6][t7]);;
      }
    }
  }
}
}
