#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

void kernel(const float x[restrict 16384], float y[restrict 16384], const float dy[restrict 16384])
{
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t3=0;t3<=31;t3++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    y[512 * t3 + t4] = ((x[512 * t3 + t4] > 0.0f) ? dy[512 * t3 + t4] : 0.0f);;
  }
}
}
