#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[32][4096], W[4096][512], O[32][512], bias[512];

void kernel(void)
{
    for (int kb = 0; kb < 4; ++kb) {
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
t3 = floord(kb,4);
for (t4=0;t4<=31;t4++) {
  for (t5=128*kb;t5<=128*kb+127;t5++) {
    O[t4][t5] = bias[t5];;
  }
}
t3 = floord(kb,4);
for (t4=0;t4<=3;t4++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=1024*t4;t6<=1024*t4+1023;t6++) {
      for (t7=128*kb;t7<=128*kb+127;t7++) {
        O[t5][t7] += (I[t5][t6] * W[t6][t7]);;
      }
    }
  }
}
    }
}
