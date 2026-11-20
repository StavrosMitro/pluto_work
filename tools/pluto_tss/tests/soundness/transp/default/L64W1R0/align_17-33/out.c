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
for (t1=0;t1<=5;t1++) {
  for (t2=0;t2<=2;t2++) {
    for (t3=17*t1;t3<=min(95,17*t1+16);t3++) {
      lbv=33*t2;
      ubv=min(95,33*t2+32);
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        B[t3][t4] = (A[t4][t3] + B[t3][t4]);;
      }
    }
  }
}
  return 0;
}
