#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float dO_T[512][32], O_T[512][32], dZ_T[512][32], dX_T[4096][32];
float W[4096][512];
void kernel(void) {
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=31;t2++) {
    dX_T[t1][t2] = 0.0f;;
    dZ_T[t1][t2] = ((O_T[t1][t2] > 0.0f) ? dO_T[t1][t2] : 0.0f);;
  }
  for (t2=max(512,3584*t1);t2<=min(4095,3584*t1+3583);t2++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t3=lbv;t3<=ubv;t3++) {
      dX_T[t2][t3] = 0.0f;;
    }
  }
}
for (t1=2;t1<=511;t1++) {
  for (t2=0;t2<=31;t2++) {
    dX_T[t1][t2] = 0.0f;;
    dZ_T[t1][t2] = ((O_T[t1][t2] > 0.0f) ? dO_T[t1][t2] : 0.0f);;
  }
}
for (t3=0;t3<=7;t3++) {
  for (t5=0;t5<=4095;t5++) {
    for (t6=64*t3;t6<=64*t3+63;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dX_T[t5][t7] += (dZ_T[t6][t7] * W[t5][t6]);;
      }
    }
  }
}
}
