#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[48][70] __attribute__((aligned(64)));
float B[64][70] __attribute__((aligned(64)));
float C[48][70] __attribute__((aligned(64)));
int main(void) {
  int i, j, k;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=4;t4++) {
    for (t6=0;t6<=2;t6++) {
      for (t7=32*t2;t7<=min(47,32*t2+31);t7++) {
        for (t9=15*t4;t9<=min(63,15*t4+14);t9++) {
          lbv=31*t6;
          ubv=min(63,31*t6+30);
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            C[t7][t11 + 1] = (C[t7][t11 + 1] + (A[t7][t9 + 2] * B[t9][t11]));;
          }
        }
      }
    }
  }
}
  return 0;
}
