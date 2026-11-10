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
for (t2=0;t2<=6;t2++) {
  for (t4=0;t4<=1;t4++) {
    for (t6=0;t6<=63;t6++) {
      for (t7=7*t2;t7<=min(47,7*t2+6);t7++) {
        for (t9=32*t4;t9<=32*t4+31;t9++) {
          C[t7][t6 + 1] = (C[t7][t6 + 1] + (A[t7][t9 + 2] * B[t9][t6]));;
        }
      }
    }
  }
}
  return 0;
}
