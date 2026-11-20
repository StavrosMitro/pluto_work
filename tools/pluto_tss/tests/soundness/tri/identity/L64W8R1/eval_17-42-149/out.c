#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

double C[150][150] __attribute__((aligned(64)));
double a[150] __attribute__((aligned(64)));
double b[150] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=8;t2++) {
  for (t4=ceild(17*t2-148,149);t4<=1;t4++) {
    for (t5=17*t2;t5<=min(min(149,17*t2+16),149*t4+148);t5++) {
      lbv=max(149*t4,t5);
      ubv=min(149,149*t4+148);
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        C[t5][t7] = (C[t5][t7] + (a[t5] * b[t7]));;
      }
    }
  }
}
  return 0;
}
