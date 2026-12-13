#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

void kernel(const float x[restrict 524288], float y[restrict 524288], const float dy[restrict 524288])
{
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=31;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      lbv=0;
      ubv=255;
#pragma ivdep
#pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        y[16384 * t4 + 256 * t5 + t6] = ((x[16384 * t4 + 256 * t5 + t6] > 0.0f) ? dy[16384 * t4 + 256 * t5 + t6] : 0.0f);;
      }
    }
  }
}
}
