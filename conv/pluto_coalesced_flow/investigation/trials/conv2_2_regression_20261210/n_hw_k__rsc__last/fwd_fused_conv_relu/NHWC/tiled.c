#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][256][64];
float R[32][256][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=255;t6++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t8=lbv;t8<=ubv;t8++) {
      O[t5][t6][t8] = bias[t8];;
      O[t5][t6][t8] += (I[t5][t6 / 16 + 0 / 192][(t6 % 16) + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t8]);;
    }
    for (t7=1;t7<=574;t7++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t6][t8] += (I[t5][t6 / 16 + t7 / 192][(t6 % 16) + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
      }
    }
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t8=lbv;t8<=ubv;t8++) {
      O[t5][t6][t8] += (I[t5][t6 / 16 + 575 / 192][(t6 % 16) + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t8]);;
      R[t5][t6][t8] = ((O[t5][t6][t8] > 0.0f) ? O[t5][t6][t8] : 0.0f);;
    }
  }
}
}
