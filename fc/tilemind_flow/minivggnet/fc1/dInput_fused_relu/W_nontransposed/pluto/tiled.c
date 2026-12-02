#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float dO[32][512], O[32][512], dZ[32][512], dX[32][4096];
float W[4096][512];
void kernel(void) {
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t2=lbv;t2<=ubv;t2++) {
    dX[t1][t2] = 0.0f;;
    dZ[t1][t2] = ((O[t1][t2] > 0.0f) ? dO[t1][t2] : 0.0f);;
  }
  lbv=512;
  ubv=4095;
#pragma ivdep
#pragma vector always
  for (t2=lbv;t2<=ubv;t2++) {
    dX[t1][t2] = 0.0f;;
  }
}
for (t3=0;t3<=7;t3++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=64*t3;t6<=64*t3+63;t6++) {
      lbv=0;
      ubv=4095;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dX[t5][t7] += (dZ[t5][t6] * W[t7][t6]);;
      }
    }
  }
}
}
