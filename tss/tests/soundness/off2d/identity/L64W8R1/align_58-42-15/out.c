#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float B[60][100] __attribute__((aligned(64)));
float C[60][100] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=6;t4++) {
    for (t5=max(1,58*t2);t5<=min(59,58*t2+57);t5++) {
      lbv=max(2,15*t4);
      ubv=min(97,15*t4+14);
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        B[t5][t7 + 1] = (0.5f * (C[t5 - 1][t7 - 2] + C[t5][t7 + 2]));;
      }
    }
  }
}
  return 0;
}
