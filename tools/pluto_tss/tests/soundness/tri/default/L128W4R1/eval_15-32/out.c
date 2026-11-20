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
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=9;t1++) {
  for (t2=ceild(15*t1-31,32);t2<=4;t2++) {
    for (t3=15*t1;t3<=min(15*t1+14,32*t2+31);t3++) {
      lbv=max(32*t2,t3);
      ubv=min(149,32*t2+31);
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        C[t3][t4] = (C[t3][t4] + (a[t3] * b[t4]));;
      }
    }
  }
}
  return 0;
}
