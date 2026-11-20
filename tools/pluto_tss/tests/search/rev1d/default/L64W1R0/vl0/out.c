#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[777] __attribute__((aligned(64)));
float B[785] __attribute__((aligned(64)));
int main(void) {
  int i;
  int t1, t2;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  lbv=512*t1;
  ubv=min(776,512*t1+511);
#pragma ivdep
#pragma vector always
  for (t2=lbv;t2<=ubv;t2++) {
    A[-t2 + 776] = (2.0f * B[t2 + 3]);;
  }
}
  return 0;
}
