#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float X[40][70] __attribute__((aligned(64)));
float Y[40][70] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t1=0;t1<=2;t1++) {
  for (t2=0;t2<=31;t2++) {
    if (t2 == 1) {
      for (t3=15*t1;t3<=min(39,15*t1+14);t3++) {
        X[t3][2 + 1] = (Y[t3][2] + 1.0f);;
        X[t3][3 + 1] = (Y[t3][3] + 1.0f);;
        Y[t3][0 + 3] = (2.0f * X[t3][0 + 1]);;
      }
    }
    if ((t2 >= 2) && (t2 <= 29)) {
      for (t3=15*t1;t3<=min(39,15*t1+14);t3++) {
        lbv=2*t2;
        ubv=2*t2+1;
#pragma ivdep
#pragma vector always
        for (t4=lbv;t4<=ubv;t4++) {
          X[t3][t4 + 1] = (Y[t3][t4] + 1.0f);;
          Y[t3][(t4-3) + 3] = (2.0f * X[t3][(t4-3) + 1]);;
        }
      }
    }
    if (t2 == 0) {
      for (t3=15*t1;t3<=min(39,15*t1+14);t3++) {
        lbv=0;
        ubv=1;
#pragma ivdep
#pragma vector always
        for (t4=lbv;t4<=ubv;t4++) {
          X[t3][t4 + 1] = (Y[t3][t4] + 1.0f);;
        }
      }
    }
    if (t2 >= 30) {
      for (t3=15*t1;t3<=min(39,15*t1+14);t3++) {
        lbv=2*t2;
        ubv=min(62,2*t2+1);
#pragma ivdep
#pragma vector always
        for (t4=lbv;t4<=ubv;t4++) {
          Y[t3][(t4-3) + 3] = (2.0f * X[t3][(t4-3) + 1]);;
        }
      }
    }
  }
}
  return 0;
}
