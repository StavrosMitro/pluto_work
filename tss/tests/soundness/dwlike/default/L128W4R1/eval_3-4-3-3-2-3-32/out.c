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
for (t1=0;t1<=1;t1++) {
  for (t6=0;t6<=3;t6++) {
    for (t7=max(0,ceild(9*t6-18,16));t7<=min(1,floord(9*t6+8,16));t7++) {
      for (t8=3*t1;t8<=min(3,3*t1+2);t8++) {
        for (t9=0;t9<=3;t9++) {
          for (t10=0;t10<=2;t10++) {
            for (t11=max(max(0,ceild(3*t6-5,5)),ceild(-15*t6+32*t7-15,5));t11<=min(min(1,floord(3*t6+2,5)),floord(-15*t6+32*t7+31,5));t11++) {
              for (t12=max(5*t11,3*t6);t12<=min(5*t11+5,3*t6+2);t12++) {
                for (t13=max(32*t7,5*t11+5*t12);t13<=min(32*t7+31,5*t11+5*t12+5);t13++) {
                  lbv=0;
                  ubv=2;
#pragma ivdep
#pragma vector always
                  for (t14=lbv;t14<=ubv;t14++) {
                    O[t8][t9][t10][t14] = (O[t8][t9][t10][t14] + (I[t11][t9][t10 + (-5*t11+t12)][t14 + (-5*t11-5*t12+t13)] * G[t11][t8][(-5*t11+t12)][(-5*t11-5*t12+t13)]));;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}
  return 0;
}
