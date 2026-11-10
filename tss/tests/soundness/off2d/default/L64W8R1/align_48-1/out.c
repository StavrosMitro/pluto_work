#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float B[60][100] __attribute__((aligned(64)));
float C[60][100] __attribute__((aligned(64)));
int main(void) {
  int i, j;
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=2;t2<=97;t2++) {
    for (t3=max(1,48*t1);t3<=min(59,48*t1+47);t3++) {
      B[t3][t2 + 1] = (0.5f * (C[t3 - 1][t2 - 2] + C[t3][t2 + 2]));;
    }
  }
}
  return 0;
}
