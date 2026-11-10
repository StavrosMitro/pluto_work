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
  for (t2=0;t2<=1;t2++) {
    for (t3=0;t3<=1;t3++) {
      for (t4=0;t4<=1;t4++) {
        for (t5=0;t5<=1;t5++) {
          for (t6=0;t6<=floord(t5+1,2);t6++) {
            for (t7=0;t7<=floord(5*t6+5,6);t7++) {
              for (t8=3*t1;t8<=min(3,3*t1+2);t8++) {
                for (t9=3*t2;t9<=min(3,3*t2+2);t9++) {
                  for (t10=2*t3;t10<=min(2,2*t3+1);t10++) {
                    for (t12=max(5*t5,10*t6);t12<=min(5*t5+5,10*t6+9);t12++) {
                      for (t13=max(60*t7,5*t5+5*t12);t13<=min(60*t7+59,5*t5+5*t12+5);t13++) {
                        lbv=2*t4;
                        ubv=min(2,2*t4+1);
#pragma ivdep
#pragma vector always
                        for (t14=lbv;t14<=ubv;t14++) {
                          O[t8][t9][t10][t14] = (O[t8][t9][t10][t14] + (I[t5][t9][t10 + (-5*t5+t12)][t14 + (-5*t5-5*t12+t13)] * G[t5][t8][(-5*t5+t12)][(-5*t5-5*t12+t13)]));;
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
    }
  }
}
  return 0;
}
