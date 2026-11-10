#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[256][65] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=1;t4++) {
    for (t5=255*t2;t5<=min(255,255*t2+254);t5++) {
      lbv=63*t4;
      ubv=min(63,63*t4+62);
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        A[t5][t7 + 1] = (A[t5][t7 + 1] + 1.0f);;
      }
    }
  }
}
  return 0;
}
