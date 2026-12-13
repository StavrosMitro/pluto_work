#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][3];
float W[3][3][3][32];
float bias[32];
float O[1024][32][32];
float R[1024][32][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t6=0;t6<=2;t6++) {
      if (t6 == 0) {
        for (t7=32*t1;t7<=32*t1+31;t7++) {
          for (t8=8*t2;t8<=8*t2+7;t8++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t12=lbv;t12<=ubv;t12++) {
              O[t7][t8][t12] = bias[t12];;
              O[t7][t8][t12] += (I[t7 / 32][(t7 % 32) + 0][t8 + 0][0] * W[0][0][0][t12]);;
            }
            for (t11=1;t11<=2;t11++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                O[t7][t8][t12] += (I[t7 / 32][(t7 % 32) + 0][t8 + 0][t11] * W[0][0][t11][t12]);;
              }
            }
            for (t10=1;t10<=2;t10++) {
              for (t11=2*t10;t11<=2*t10+2;t11++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t12=lbv;t12<=ubv;t12++) {
                  O[t7][t8][t12] += (I[t7 / 32][(t7 % 32) + 0][t8 + t10][(-2*t10+t11)] * W[0][t10][(-2*t10+t11)][t12]);;
                }
              }
            }
            for (t11=6;t11<=7;t11++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                O[t7][t8][t12] += (I[t7 / 32][(t7 % 32) + 1][t8 + 0][(t11-6)] * W[1][0][(t11-6)][t12]);;
              }
            }
          }
        }
      }
      if (t6 >= 1) {
        for (t7=32*t1;t7<=32*t1+31;t7++) {
          for (t8=8*t2;t8<=8*t2+7;t8++) {
            for (t9=ceild(4*t6-3,3);t9<=2;t9++) {
              for (t10=max(2*t9,4*t6-t9-1);t10<=min(2*t9+2,4*t6-t9+3);t10++) {
                for (t11=max(8*t6,2*t9+2*t10);t11<=min(8*t6+7,2*t9+2*t10+2);t11++) {
                  lbv=0;
                  ubv=31;
#pragma ivdep
#pragma vector always
                  for (t12=lbv;t12<=ubv;t12++) {
                    O[t7][t8][t12] += (I[t7 / 32][(t7 % 32) + t9][t8 + (-2*t9+t10)][(-2*t9-2*t10+t11)] * W[t9][(-2*t9+t10)][(-2*t9-2*t10+t11)][t12]);;
                  }
                }
              }
            }
          }
        }
      }
    }
    for (t7=32*t1;t7<=32*t1+31;t7++) {
      for (t8=8*t2;t8<=8*t2+7;t8++) {
        for (t9=0;t9<=31;t9++) {
          R[t7][t8][t9] = ((O[t7][t8][t9] > 0.0f) ? O[t7][t8][t9] : 0.0f);;
        }
      }
    }
  }
}
}
