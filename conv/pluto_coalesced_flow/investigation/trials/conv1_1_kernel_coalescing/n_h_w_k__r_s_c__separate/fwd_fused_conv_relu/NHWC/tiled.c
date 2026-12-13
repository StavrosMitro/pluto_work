#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][3];
float W[3][3][3][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t3=0;t3<=3;t3++) {
    for (t7=0;t7<=2;t7++) {
      if (t7 == 0) {
        for (t8=0;t8<=31;t8++) {
          for (t9=8*t2;t9<=8*t2+7;t9++) {
            for (t10=8*t3;t10<=8*t3+7;t10++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t14=lbv;t14<=ubv;t14++) {
                O[t8][t9][t10][t14] = bias[t14];;
                O[t8][t9][t10][t14] += (I[t8][t9 + 0][t10 + 0][0] * W[0][0][0][t14]);;
              }
              for (t13=1;t13<=2;t13++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t14=lbv;t14<=ubv;t14++) {
                  O[t8][t9][t10][t14] += (I[t8][t9 + 0][t10 + 0][t13] * W[0][0][t13][t14]);;
                }
              }
              for (t12=1;t12<=2;t12++) {
                for (t13=2*t12;t13<=2*t12+2;t13++) {
                  lbv=0;
                  ubv=31;
#pragma ivdep
#pragma vector always
                  for (t14=lbv;t14<=ubv;t14++) {
                    O[t8][t9][t10][t14] += (I[t8][t9 + 0][t10 + t12][(-2*t12+t13)] * W[0][t12][(-2*t12+t13)][t14]);;
                  }
                }
              }
              for (t13=6;t13<=7;t13++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t14=lbv;t14<=ubv;t14++) {
                  O[t8][t9][t10][t14] += (I[t8][t9 + 1][t10 + 0][(t13-6)] * W[1][0][(t13-6)][t14]);;
                }
              }
            }
          }
        }
      }
      if (t7 >= 1) {
        for (t8=0;t8<=31;t8++) {
          for (t9=8*t2;t9<=8*t2+7;t9++) {
            for (t10=8*t3;t10<=8*t3+7;t10++) {
              for (t11=ceild(4*t7-3,3);t11<=2;t11++) {
                for (t12=max(2*t11,4*t7-t11-1);t12<=min(2*t11+2,4*t7-t11+3);t12++) {
                  for (t13=max(8*t7,2*t11+2*t12);t13<=min(8*t7+7,2*t11+2*t12+2);t13++) {
                    lbv=0;
                    ubv=31;
#pragma ivdep
#pragma vector always
                    for (t14=lbv;t14<=ubv;t14++) {
                      O[t8][t9][t10][t14] += (I[t8][t9 + t11][t10 + (-2*t11+t12)][(-2*t11-2*t12+t13)] * W[t11][(-2*t11+t12)][(-2*t11-2*t12+t13)][t14]);;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    for (t8=0;t8<=31;t8++) {
      for (t9=8*t2;t9<=8*t2+7;t9++) {
        for (t10=8*t3;t10<=8*t3+7;t10++) {
          for (t11=0;t11<=31;t11++) {
            R[t8][t9][t10][t11] = ((O[t8][t9][t10][t11] > 0.0f) ? O[t8][t9][t10][t11] : 0.0f);;
          }
        }
      }
    }
  }
}
}
