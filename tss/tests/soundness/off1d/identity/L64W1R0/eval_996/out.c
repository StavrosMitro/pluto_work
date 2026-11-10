#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[1005] __attribute__((aligned(64)));
int main(void) {
  int i;
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  lbv=max(3,996*t2);
  ubv=min(999,996*t2+995);
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    A[t3 + 2] = (A[t3 + 2] + 1.0f);;
  }
}
  return 0;
}
