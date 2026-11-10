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
for (t1=0;t1<=4;t1++) {
  for (t2=ceild(31*t1-16,17);t2<=8;t2++) {
    for (t3=31*t1;t3<=min(min(149,31*t1+30),17*t2+16);t3++) {
      lbv=max(17*t2,t3);
      ubv=min(149,17*t2+16);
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
