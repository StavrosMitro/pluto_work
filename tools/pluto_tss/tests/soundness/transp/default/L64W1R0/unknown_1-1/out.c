#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[96][96] __attribute__((aligned(64)));
float B[96][96] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=95;t1++) {
  for (t2=0;t2<=95;t2++) {
    B[t1][t2] = (A[t2][t1] + B[t1][t2]);;
  }
}
  return 0;
}
