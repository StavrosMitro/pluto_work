#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float W[64][32][3][3];
float bias[64];
float O[32][64][16][16];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t3=0;t3<=7;t3++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=8*t3;t7<=8*t3+7;t7++) {
      for (t8=0;t8<=15;t8++) {
        lbv=0;
        ubv=15;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          O[t6][t7][t8][t9] = bias[t7];;
        }
      }
    }
  }
}
for (t3=0;t3<=2;t3++) {
  for (t6=0;t6<=1;t6++) {
    for (t7=2*t6;t7<=2*t6+2;t7++) {
      for (t8=0;t8<=31;t8++) {
        for (t9=24*t3;t9<=min(63,24*t3+23);t9++) {
          for (t10=0;t10<=15;t10++) {
            for (t11=max(48*t6,24*t7-1);t11<=min(48*t6+47,24*t7+23);t11++) {
              for (t12=max(2*t11,48*t7);t12<=min(2*t11+2,48*t7+47);t12++) {
                lbv=0;
                ubv=15;
#pragma ivdep
#pragma vector always
                for (t13=lbv;t13<=ubv;t13++) {
                  O[t8][t9][t10][t13] += (I[t8][t11 / 3][(t11 % 3) + t10][t13 + (-2*t11+t12)] * W[t9][t11 / 3][t11 % 3][(-2*t11+t12)]);;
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
