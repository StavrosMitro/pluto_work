#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float B[60][100] __attribute__((aligned(64)));
float C[60][100] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t3=max(1,59*t1);t3<=min(59,59*t1+58);t3++) {
      lbv=max(2,31*t2);
      ubv=min(97,31*t2+30);
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        B[t3][t4 + 1] = (0.5f * (C[t3 - 1][t4 - 2] + C[t3][t4 + 2]));;
      }
    }
  }
}
  return 0;
}
