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
  for (t2=0;t2<=8;t2++) {
    if (t2 == 0) {
      for (t3=15*t1;t3<=min(39,15*t1+14);t3++) {
        for (t4=0;t4<=2;t4++) {
          X[t3][t4 + 1] = (Y[t3][t4] + 1.0f);;
        }
        for (t4=3;t4<=6;t4++) {
          X[t3][t4 + 1] = (Y[t3][t4] + 1.0f);;
          Y[t3][(t4-3) + 3] = (2.0f * X[t3][(t4-3) + 1]);;
        }
      }
    }
    if (t2 == 8) {
      for (t3=15*t1;t3<=min(39,15*t1+14);t3++) {
        for (t4=56;t4<=59;t4++) {
          X[t3][t4 + 1] = (Y[t3][t4] + 1.0f);;
          Y[t3][(t4-3) + 3] = (2.0f * X[t3][(t4-3) + 1]);;
        }
        for (t4=60;t4<=62;t4++) {
          Y[t3][(t4-3) + 3] = (2.0f * X[t3][(t4-3) + 1]);;
        }
      }
    }
    if ((t2 >= 1) && (t2 <= 7)) {
      for (t3=15*t1;t3<=min(39,15*t1+14);t3++) {
        for (t4=7*t2;t4<=7*t2+6;t4++) {
          X[t3][t4 + 1] = (Y[t3][t4] + 1.0f);;
          Y[t3][(t4-3) + 3] = (2.0f * X[t3][(t4-3) + 1]);;
        }
      }
    }
  }
}
  return 0;
}
