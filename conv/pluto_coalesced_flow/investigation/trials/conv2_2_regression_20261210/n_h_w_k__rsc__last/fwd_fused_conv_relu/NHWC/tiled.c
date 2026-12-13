#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][16][16][64];
float R[32][16][16][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t5=0;t5<=14;t5++) {
  if (t5 == 0) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=15;t7++) {
        for (t8=0;t8<=15;t8++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t7][t8][t10] = bias[t10];;
            O[t6][t7][t8][t10] += (I[t6][t7 + 0 / 192][t8 + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t10]);;
          }
          for (t9=1;t9<=39;t9++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              O[t6][t7][t8][t10] += (I[t6][t7 + t9 / 192][t8 + t9 / 64 - 3 * (t9 / 192)][t9 % 64] * W[t9 / 192][t9 / 64 - 3 * (t9 / 192)][t9 % 64][t10]);;
            }
          }
        }
      }
    }
  }
  if (t5 == 14) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=15;t7++) {
        for (t8=0;t8<=15;t8++) {
          for (t9=560;t9<=574;t9++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              O[t6][t7][t8][t10] += (I[t6][t7 + t9 / 192][t8 + t9 / 64 - 3 * (t9 / 192)][t9 % 64] * W[t9 / 192][t9 / 64 - 3 * (t9 / 192)][t9 % 64][t10]);;
            }
          }
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t7][t8][t10] += (I[t6][t7 + 575 / 192][t8 + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t10]);;
            R[t6][t7][t8][t10] = ((O[t6][t7][t8][t10] > 0.0f) ? O[t6][t7][t8][t10] : 0.0f);;
          }
        }
      }
    }
  }
  if ((t5 >= 1) && (t5 <= 13)) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=15;t7++) {
        for (t8=0;t8<=15;t8++) {
          for (t9=40*t5;t9<=40*t5+39;t9++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              O[t6][t7][t8][t10] += (I[t6][t7 + t9 / 192][t8 + t9 / 64 - 3 * (t9 / 192)][t9 % 64] * W[t9 / 192][t9 / 64 - 3 * (t9 / 192)][t9 % 64][t10]);;
            }
          }
        }
      }
    }
  }
}
}
