#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[21][300] __attribute__((aligned(64)));
int main(void) {
  int i, t;
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t2=0;t2<=19;t2++) {
  for (t4=0;t4<=1;t4++) {
    lbv=max(1,150*t4);
    ubv=min(298,150*t4+149);
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      A[t2 + 1][t5] = (0.33f * ((A[t2][t5 - 1] + A[t2][t5]) + A[t2][t5 + 1]));;
    }
  }
}
  return 0;
}
