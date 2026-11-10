#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[1005] __attribute__((aligned(64)));
int main(void) {
  int i;
  int t1, t2;
 register int lbv, ubv;
for (t1=3;t1<=999;t1++) {
  A[t1 + 2] = (A[t1 + 2] + 1.0f);;
}
  return 0;
}
