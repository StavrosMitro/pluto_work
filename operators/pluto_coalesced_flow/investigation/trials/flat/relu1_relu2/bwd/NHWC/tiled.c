#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

void kernel(const float x[restrict 1048576], float y[restrict 1048576], const float dy[restrict 1048576])
{
  int t1, t2;
 register int lbv, ubv;
for (t1=0;t1<=32767;t1++) {
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t2=lbv;t2<=ubv;t2++) {
    y[t2] = ((x[t2] > 0.0f) ? dy[t2] : 0.0f);;
  }
}
}
