#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float A[40][2] __attribute__((aligned(64)));
float C[40][256] __attribute__((aligned(64)));
float B0[2] __attribute__((aligned(64)));
float B1[2] __attribute__((aligned(64)));
float B2[2] __attribute__((aligned(64)));
float B3[2] __attribute__((aligned(64)));
float B4[2] __attribute__((aligned(64)));
int main(void) {
  int i, j, k;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t6=0;t6<=1;t6++) {
    for (t7=32*t2;t7<=min(39,32*t2+31);t7++) {
      for (t9=0;t9<=1;t9++) {
        lbv=255*t6;
        ubv=min(255,255*t6+254);
#pragma ivdep
#pragma vector always
        for (t11=lbv;t11<=ubv;t11++) {
          C[t7][t11] = (C[t7][t11] + (A[t7][t9] * ((((B0[t9] + B1[t9]) + B2[t9]) + B3[t9]) + B4[t9])));;
        }
      }
    }
  }
}
  return 0;
}
