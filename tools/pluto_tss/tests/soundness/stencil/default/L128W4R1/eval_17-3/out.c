#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[21][300] __attribute__((aligned(64)));
int main(void) {
  int i, t;
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=ceild(17*t1-1,3);t2<=min(105,floord(17*t1+314,3));t2++) {
    for (t3=max(17*t1,3*t2-298);t3<=min(min(19,17*t1+16),3*t2+1);t3++) {
      lbv=max(3*t2,t3+1);
      ubv=min(3*t2+2,t3+298);
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        A[t3 + 1][(-t3+t4)] = (0.33f * ((A[t3][(-t3+t4) - 1] + A[t3][(-t3+t4)]) + A[t3][(-t3+t4) + 1]));;
      }
    }
  }
}
  return 0;
}
