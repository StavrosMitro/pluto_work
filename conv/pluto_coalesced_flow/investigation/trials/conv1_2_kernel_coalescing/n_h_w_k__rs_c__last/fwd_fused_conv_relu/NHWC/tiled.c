#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t6=0;t6<=8;t6++) {
      if (t6 == 0) {
        for (t7=0;t7<=31;t7++) {
          for (t8=24*t2;t8<=min(31,24*t2+23);t8++) {
            for (t9=24*t3;t9<=min(31,24*t3+23);t9++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                O[t7][t8][t9][t12] = bias[t12];;
                O[t7][t8][t9][t12] += (I[t7][t8 + 0 / 3][(0 % 3) + t9][0] * W[0 / 3][0 % 3][0][t12]);;
              }
              for (t11=1;t11<=31;t11++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t12=lbv;t12<=ubv;t12++) {
                  O[t7][t8][t9][t12] += (I[t7][t8 + 0 / 3][(0 % 3) + t9][t11] * W[0 / 3][0 % 3][t11][t12]);;
                }
              }
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                O[t7][t8][t9][t12] += (I[t7][t8 + 1 / 3][(1 % 3) + t9][0] * W[1 / 3][1 % 3][0][t12]);;
              }
            }
          }
        }
      }
      if (t6 == 8) {
        for (t7=0;t7<=31;t7++) {
          for (t8=24*t2;t8<=min(31,24*t2+23);t8++) {
            for (t9=24*t3;t9<=min(31,24*t3+23);t9++) {
              for (t11=256;t11<=278;t11++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t12=lbv;t12<=ubv;t12++) {
                  O[t7][t8][t9][t12] += (I[t7][t8 + 8 / 3][(8 % 3) + t9][(t11-248)] * W[8 / 3][8 % 3][(t11-248)][t12]);;
                }
              }
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                O[t7][t8][t9][t12] += (I[t7][t8 + 8 / 3][(8 % 3) + t9][31] * W[8 / 3][8 % 3][31][t12]);;
                R[t7][t8][t9][t12] = ((O[t7][t8][t9][t12] > 0.0f) ? O[t7][t8][t9][t12] : 0.0f);;
              }
            }
          }
        }
      }
      if ((t6 >= 1) && (t6 <= 7)) {
        for (t7=0;t7<=31;t7++) {
          for (t8=24*t2;t8<=min(31,24*t2+23);t8++) {
            for (t9=24*t3;t9<=min(31,24*t3+23);t9++) {
              for (t10=ceild(32*t6-31,31);t10<=floord(32*t6+31,31);t10++) {
                for (t11=max(31*t10,32*t6);t11<=min(31*t10+31,32*t6+31);t11++) {
                  lbv=0;
                  ubv=31;
#pragma ivdep
#pragma vector always
                  for (t12=lbv;t12<=ubv;t12++) {
                    O[t7][t8][t9][t12] += (I[t7][t8 + t10 / 3][(t10 % 3) + t9][(-31*t10+t11)] * W[t10 / 3][t10 % 3][(-31*t10+t11)][t12]);;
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
