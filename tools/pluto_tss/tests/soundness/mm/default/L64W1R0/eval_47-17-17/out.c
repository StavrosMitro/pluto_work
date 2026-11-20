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
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t3=0;t3<=3;t3++) {
      for (t4=47*t1;t4<=min(47,47*t1+46);t4++) {
        for (t5=17*t3;t5<=min(63,17*t3+16);t5++) {
          lbv=17*t2;
          ubv=min(63,17*t2+16);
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
