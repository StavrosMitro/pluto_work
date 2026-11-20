#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float X[40][70] __attribute__((aligned(64)));
float Y[40][70] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=39;t2++) {
  lbv=0;
  ubv=59;
#pragma ivdep
#pragma vector always
  for (t7=lbv;t7<=ubv;t7++) {
    X[t2][t7 + 1] = (Y[t2][t7] + 1.0f);;
  }
}
for (t2=0;t2<=39;t2++) {
  lbv=0;
  ubv=59;
#pragma ivdep
#pragma vector always
  for (t7=lbv;t7<=ubv;t7++) {
    Y[t2][t7 + 3] = (2.0f * X[t2][t7 + 1]);;
  }
}
  return 0;
}
