#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[96][96] __attribute__((aligned(64)));
float B[96][96] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=6;t2++) {
  for (t4=0;t4<=95;t4++) {
    for (t5=15*t2;t5<=min(95,15*t2+14);t5++) {
      B[t5][t4] = (A[t4][t5] + B[t5][t4]);;
    }
  }
}
  return 0;
}
