#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[96][96] __attribute__((aligned(64)));
float B[96][96] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=95;t2++) {
  for (t4=0;t4<=1;t4++) {
    lbv=64*t4;
    ubv=min(95,64*t4+63);
#pragma ivdep
#pragma vector always
    for (t7=lbv;t7<=ubv;t7++) {
      B[t2][t7] = (A[t7][t2] + B[t2][t7]);;
    }
  }
}
  return 0;
}
