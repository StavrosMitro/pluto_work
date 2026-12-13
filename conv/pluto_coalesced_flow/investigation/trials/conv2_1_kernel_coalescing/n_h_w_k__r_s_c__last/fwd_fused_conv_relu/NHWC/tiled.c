#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float W[3][3][32][64];
float bias[64];
float O[32][16][16][64];
float R[32][16][16][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t7=0;t7<=34;t7++) {
      if (t7 == 0) {
        for (t8=0;t8<=31;t8++) {
          for (t9=8*t2;t9<=8*t2+7;t9++) {
            for (t10=8*t3;t10<=8*t3+7;t10++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t14=lbv;t14<=ubv;t14++) {
                O[t8][t9][t10][t14] = bias[t14];;
                O[t8][t9][t10][t14] += (I[t8][t9 + 0][t10 + 0][0] * W[0][0][0][t14]);;
              }
              for (t13=1;t13<=7;t13++) {
                lbv=0;
                ubv=63;
#pragma ivdep
#pragma vector always
                for (t14=lbv;t14<=ubv;t14++) {
                  O[t8][t9][t10][t14] += (I[t8][t9 + 0][t10 + 0][t13] * W[0][0][t13][t14]);;
                }
              }
            }
          }
        }
      }
      if (t7 == 34) {
        for (t8=0;t8<=31;t8++) {
          for (t9=8*t2;t9<=8*t2+7;t9++) {
            for (t10=8*t3;t10<=8*t3+7;t10++) {
              for (t13=272;t13<=278;t13++) {
                lbv=0;
                ubv=63;
#pragma ivdep
#pragma vector always
                for (t14=lbv;t14<=ubv;t14++) {
                  O[t8][t9][t10][t14] += (I[t8][t9 + 2][t10 + 2][(t13-248)] * W[2][2][(t13-248)][t14]);;
                }
              }
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t14=lbv;t14<=ubv;t14++) {
                O[t8][t9][t10][t14] += (I[t8][t9 + 2][t10 + 2][31] * W[2][2][31][t14]);;
                R[t8][t9][t10][t14] = ((O[t8][t9][t10][t14] > 0.0f) ? O[t8][t9][t10][t14] : 0.0f);;
              }
            }
          }
        }
      }
      if ((t7 >= 1) && (t7 <= 33)) {
        for (t8=0;t8<=31;t8++) {
          for (t9=8*t2;t9<=8*t2+7;t9++) {
            for (t10=8*t3;t10<=8*t3+7;t10++) {
              for (t11=ceild(8*t7-93,93);t11<=floord(8*t7+7,93);t11++) {
                for (t12=max(ceild(8*t7-31*t11-31,31),2*t11);t12<=min(floord(8*t7-31*t11+7,31),2*t11+2);t12++) {
                  for (t13=max(8*t7,31*t11+31*t12);t13<=min(8*t7+7,31*t11+31*t12+31);t13++) {
                    lbv=0;
                    ubv=63;
#pragma ivdep
#pragma vector always
                    for (t14=lbv;t14<=ubv;t14++) {
                      O[t8][t9][t10][t14] += (I[t8][t9 + t11][t10 + (-2*t11+t12)][(-31*t11-31*t12+t13)] * W[t11][(-2*t11+t12)][(-31*t11-31*t12+t13)][t14]);;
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
