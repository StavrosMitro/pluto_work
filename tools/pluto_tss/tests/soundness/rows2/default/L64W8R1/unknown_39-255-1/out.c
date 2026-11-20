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
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t3=0;t3<=1;t3++) {
      for (t4=39*t1;t4<=min(39,39*t1+38);t4++) {
        lbv=255*t2;
        ubv=min(255,255*t2+254);
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          C[t4][t6] = (C[t4][t6] + (A[t4][t3] * ((((B0[t3] + B1[t3]) + B2[t3]) + B3[t3]) + B4[t3])));;
        }
      }
    }
  }
}
  return 0;
}
