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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t8=0;t8<=1;t8++) {
    for (t11=3*t2;t11<=min(3,3*t2+2);t11++) {
      for (t13=0;t13<=3;t13++) {
        for (t15=0;t15<=2;t15++) {
          for (t18=0;t18<=1;t18++) {
            for (t20=0;t20<=5;t20++) {
              for (t22=0;t22<=5;t22++) {
                lbv=2*t8;
                ubv=min(2,2*t8+1);
#pragma ivdep
#pragma vector always
                for (t23=lbv;t23<=ubv;t23++) {
                  O[t11][t13][t15][t23] = (O[t11][t13][t15][t23] + (I[t18][t13][t15 + t20][t23 + t22] * G[t18][t11][t20][t22]));;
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
