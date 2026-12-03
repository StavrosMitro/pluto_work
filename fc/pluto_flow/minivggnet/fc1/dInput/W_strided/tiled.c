#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float dI[32][4096], dO[32][512], W[4096][512];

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
for (t3=0;t3<=3;t3++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=1024*t3;t6<=1024*t3+1023;t6++) {
      for (t7=0;t7<=511;t7++) {
        dI[t5][t6] += (dO[t5][t7] * W[t6][t7]);;
      }
    }
  }
}
}
