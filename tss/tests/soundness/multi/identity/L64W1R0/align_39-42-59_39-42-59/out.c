#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float X[40][70] __attribute__((aligned(64)));
float Y[40][70] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=1;t4++) {
    for (t5=39*t2;t5<=min(39,39*t2+38);t5++) {
      lbv=59*t4;
      ubv=min(59,59*t4+58);
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        X[t5][t7 + 1] = (Y[t5][t7] + 1.0f);;
      }
    }
  }
}
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=1;t4++) {
    for (t5=39*t2;t5<=min(39,39*t2+38);t5++) {
      lbv=59*t4;
      ubv=min(59,59*t4+58);
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        Y[t5][t7 + 3] = (2.0f * X[t5][t7 + 1]);;
      }
    }
  }
}
  return 0;
}
