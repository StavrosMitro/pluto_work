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
for (t1=0;t1<=2;t1++) {
  lbv=max(3,499*t1);
  ubv=min(999,499*t1+498);
#pragma ivdep
#pragma vector always
  for (t2=lbv;t2<=ubv;t2++) {
    A[t2 + 2] = (A[t2 + 2] + 1.0f);;
  }
}
  return 0;
}
