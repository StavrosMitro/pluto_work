#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float D[24][4][3] __attribute__((aligned(64)));
float E[24][3] __attribute__((aligned(64)));
int main(void) {
  int i, j, k;
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t3=0;t3<=1;t3++) {
      for (t4=23*t1;t4<=min(23,23*t1+22);t4++) {
        for (t5=3*t2;t5<=min(3,3*t2+2);t5++) {
          lbv=2*t3;
          ubv=min(2,2*t3+1);
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            D[t4][t5][t6] = (D[t4][t5][t6] + E[t4][t6]);;
          }
        }
      }
    }
  }
}
  return 0;
}
