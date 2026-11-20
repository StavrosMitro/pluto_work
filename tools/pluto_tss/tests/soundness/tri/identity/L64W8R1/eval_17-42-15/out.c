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
  for (t4=ceild(17*t2-14,15);t4<=9;t4++) {
    for (t5=17*t2;t5<=min(17*t2+16,15*t4+14);t5++) {
      lbv=max(15*t4,t5);
      ubv=15*t4+14;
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
