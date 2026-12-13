#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[512][16][64];
float R[512][16][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t6=0;t6<=70;t6++) {
      if (t6 == 0) {
        for (t7=32*t1;t7<=32*t1+31;t7++) {
          for (t8=8*t2;t8<=8*t2+7;t8++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t12=lbv;t12<=ubv;t12++) {
              O[t7][t8][t12] = bias[t12];;
              O[t7][t8][t12] += (I[t7 / 16][(t7 % 16) + 0][t8 + 0][0] * W[0][0][0][t12]);;
            }
            for (t11=1;t11<=7;t11++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                O[t7][t8][t12] += (I[t7 / 16][(t7 % 16) + 0][t8 + 0][t11] * W[0][0][t11][t12]);;
              }
            }
          }
        }
      }
      if (t6 == 70) {
        for (t7=32*t1;t7<=32*t1+31;t7++) {
          for (t8=8*t2;t8<=8*t2+7;t8++) {
            for (t11=560;t11<=566;t11++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                O[t7][t8][t12] += (I[t7 / 16][(t7 % 16) + 2][t8 + 2][(t11-504)] * W[2][2][(t11-504)][t12]);;
              }
            }
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t12=lbv;t12<=ubv;t12++) {
              O[t7][t8][t12] += (I[t7 / 16][(t7 % 16) + 2][t8 + 2][63] * W[2][2][63][t12]);;
              R[t7][t8][t12] = ((O[t7][t8][t12] > 0.0f) ? O[t7][t8][t12] : 0.0f);;
            }
          }
        }
      }
      if ((t6 >= 1) && (t6 <= 69)) {
        for (t7=32*t1;t7<=32*t1+31;t7++) {
          for (t8=8*t2;t8<=8*t2+7;t8++) {
            for (t9=ceild(8*t6-189,189);t9<=floord(8*t6+7,189);t9++) {
              for (t10=max(ceild(8*t6-63*t9-63,63),2*t9);t10<=min(floord(8*t6-63*t9+7,63),2*t9+2);t10++) {
                for (t11=max(8*t6,63*t9+63*t10);t11<=min(8*t6+7,63*t9+63*t10+63);t11++) {
                  lbv=0;
                  ubv=63;
#pragma ivdep
#pragma vector always
                  for (t12=lbv;t12<=ubv;t12++) {
                    O[t7][t8][t12] += (I[t7 / 16][(t7 % 16) + t9][t8 + (-2*t9+t10)][(-63*t9-63*t10+t11)] * W[t9][(-2*t9+t10)][(-63*t9-63*t10+t11)][t12]);;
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
