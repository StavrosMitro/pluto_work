#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[21][300] __attribute__((aligned(64)));
int main(void) {
  int i, t;
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=19;t1++) {
  for (t2=ceild(t1-6,8);t2<=floord(t1+298,8);t2++) {
    lbv=max(8*t2,t1+1);
    ubv=min(t1+298,8*t2+7);
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      A[t1 + 1][(-t1+t4)] = (0.33f * ((A[t1][(-t1+t4) - 1] + A[t1][(-t1+t4)]) + A[t1][(-t1+t4) + 1]));;
    }
  }
}
  return 0;
}
