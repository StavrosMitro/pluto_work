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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t5=0;t5<=7;t5++) {
      if (t5 == 0) {
        for (t6=0;t6<=31;t6++) {
          for (t7=24*t2;t7<=min(31,24*t2+23);t7++) {
            for (t8=24*t3;t8<=min(31,24*t3+23);t8++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                O[t6][t7][t8][t10] = bias[t10];;
                O[t6][t7][t8][t10] += (I[t6][t7 + 0 / 96][t8 + 0 / 32 - 3 * (0 / 96)][0 % 32] * W[0 / 96][0 / 32 - 3 * (0 / 96)][0 % 32][t10]);;
              }
              for (t9=1;t9<=39;t9++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t10=lbv;t10<=ubv;t10++) {
                  O[t6][t7][t8][t10] += (I[t6][t7 + t9 / 96][t8 + t9 / 32 - 3 * (t9 / 96)][t9 % 32] * W[t9 / 96][t9 / 32 - 3 * (t9 / 96)][t9 % 32][t10]);;
                }
              }
            }
          }
        }
      }
      if (t5 == 7) {
        for (t6=0;t6<=31;t6++) {
          for (t7=24*t2;t7<=min(31,24*t2+23);t7++) {
            for (t8=24*t3;t8<=min(31,24*t3+23);t8++) {
              for (t9=280;t9<=286;t9++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t10=lbv;t10<=ubv;t10++) {
                  O[t6][t7][t8][t10] += (I[t6][t7 + t9 / 96][t8 + t9 / 32 - 3 * (t9 / 96)][t9 % 32] * W[t9 / 96][t9 / 32 - 3 * (t9 / 96)][t9 % 32][t10]);;
                }
              }
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                O[t6][t7][t8][t10] += (I[t6][t7 + 287 / 96][t8 + 287 / 32 - 3 * (287 / 96)][287 % 32] * W[287 / 96][287 / 32 - 3 * (287 / 96)][287 % 32][t10]);;
                R[t6][t7][t8][t10] = ((O[t6][t7][t8][t10] > 0.0f) ? O[t6][t7][t8][t10] : 0.0f);;
              }
            }
          }
        }
      }
      if ((t5 >= 1) && (t5 <= 6)) {
        for (t6=0;t6<=31;t6++) {
          for (t7=24*t2;t7<=min(31,24*t2+23);t7++) {
            for (t8=24*t3;t8<=min(31,24*t3+23);t8++) {
              for (t9=40*t5;t9<=40*t5+39;t9++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t10=lbv;t10<=ubv;t10++) {
                  O[t6][t7][t8][t10] += (I[t6][t7 + t9 / 96][t8 + t9 / 32 - 3 * (t9 / 96)][t9 % 32] * W[t9 / 96][t9 / 32 - 3 * (t9 / 96)][t9 % 32][t10]);;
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
