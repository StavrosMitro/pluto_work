#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][3];
float W[3][3][3][32];
float bias[32];
float O[32768][32];
float R[32768][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1023;t1++) {
  for (t5=0;t5<=2;t5++) {
    if (t5 == 0) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t10] = bias[t10];;
          O[t6][t10] += (I[t6 / 1024][0 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 0][0] * W[0][0][0][t10]);;
        }
        for (t9=1;t9<=2;t9++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t10] += (I[t6 / 1024][0 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 0][t9] * W[0][0][t9][t10]);;
          }
        }
        for (t8=1;t8<=2;t8++) {
          for (t9=2*t8;t9<=2*t8+2;t9++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              O[t6][t10] += (I[t6 / 1024][0 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + t8][(-2*t8+t9)] * W[0][t8][(-2*t8+t9)][t10]);;
            }
          }
        }
        for (t9=6;t9<=7;t9++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t10] += (I[t6 / 1024][1 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 0][(t9-6)] * W[1][0][(t9-6)][t10]);;
          }
        }
      }
    }
    if (t5 == 2) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t10] += (I[t6 / 1024][2 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 1][2] * W[2][1][2][t10]);;
        }
        for (t9=16;t9<=17;t9++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t10] += (I[t6 / 1024][2 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 2][(t9-16)] * W[2][2][(t9-16)][t10]);;
          }
        }
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t10] += (I[t6 / 1024][2 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 2][2] * W[2][2][2][t10]);;
          R[t6][t10] = ((O[t6][t10] > 0.0f) ? O[t6][t10] : 0.0f);;
        }
      }
    }
    if (t5 == 1) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        for (t7=1;t7<=2;t7++) {
          for (t8=2*t7;t8<=min(-t7+7,2*t7+2);t8++) {
            for (t9=max(8,2*t7+2*t8);t9<=min(15,2*t7+2*t8+2);t9++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                O[t6][t10] += (I[t6 / 1024][t7 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + (-2*t7+t8)][(-2*t7-2*t8+t9)] * W[t7][(-2*t7+t8)][(-2*t7-2*t8+t9)][t10]);;
              }
            }
          }
        }
      }
    }
  }
}
}
