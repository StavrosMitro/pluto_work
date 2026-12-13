#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[32][4096], W[4096][512], O[16384], bias[512];
float R[16384];

void kernel(void)
{
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=511;t1++) {
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    O[t4] = bias[t4 % 512];;
  }
  for (t5=0;t5<=4095;t5++) {
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t6=lbv;t6<=ubv;t6++) {
      O[t6] += (I[t6 / 512][t5] * W[t5][t6 % 512]);;
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    R[t4] = ((O[t4] > 0.0f) ? O[t4] : 0.0f);;
  }
}
}
