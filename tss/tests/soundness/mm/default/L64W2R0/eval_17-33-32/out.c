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
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=2;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t3=0;t3<=1;t3++) {
      for (t4=17*t1;t4<=min(47,17*t1+16);t4++) {
        for (t5=32*t3;t5<=32*t3+31;t5++) {
          lbv=33*t2;
          ubv=min(63,33*t2+32);
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            C[t4][t6 + 1] = (C[t4][t6 + 1] + (A[t4][t5 + 2] * B[t5][t6]));;
          }
        }
      }
    }
  }
}
  return 0;
}
