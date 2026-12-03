#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[32][4096], W[4096][512], O[32][512], bias[512];
float R[32][512];

void kernel(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t6=lbv;t6<=ubv;t6++) {
    O[t5][t6] = bias[t6];;
  }
}
for (t4=0;t4<=4;t4++) {
  for (t5=0;t5<=31;t5++) {
    for (t7=1016*t4;t7<=min(4095,1016*t4+1015);t7++) {
      lbv=0;
      ubv=511;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t8] += (I[t5][t7] * W[t7][t8]);;
      }
    }
  }
}
for (t5=0;t5<=31;t5++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t6=lbv;t6<=ubv;t6++) {
    R[t5][t6] = ((O[t5][t6] > 0.0f) ? O[t5][t6] : 0.0f);;
  }
}
}
