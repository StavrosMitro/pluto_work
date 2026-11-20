#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[2][4][8][8] __attribute__((aligned(64)));
float G[2][4][6][6] __attribute__((aligned(64)));
float O[4][4][3][3] __attribute__((aligned(64)));
int main(void) {
  int c, h, k, n, r, s, w;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t1=0;t1<=3;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t3=0;t3<=2;t3++) {
      for (t5=0;t5<=1;t5++) {
        for (t6=5*t5;t6<=5*t5+5;t6++) {
          for (t7=5*t5+5*t6;t7<=5*t5+5*t6+5;t7++) {
            for (t11=0;t11<=2;t11++) {
              O[t1][t2][t3][t11] = (O[t1][t2][t3][t11] + (I[t5][t2][t3 + (-5*t5+t6)][t11 + (-5*t5-5*t6+t7)] * G[t5][t1][(-5*t5+t6)][(-5*t5-5*t6+t7)]));;
            }
          }
        }
      }
    }
  }
}
  return 0;
}
