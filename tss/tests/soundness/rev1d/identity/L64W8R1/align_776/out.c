#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[777] __attribute__((aligned(64)));
float B[785] __attribute__((aligned(64)));
int main(void) {
  int i;
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  lbv=776*t2;
  ubv=min(776,776*t2+775);
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    A[-t3 + 776] = (2.0f * B[t3 + 3]);;
  }
}
  return 0;
}
