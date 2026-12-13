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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=255;t6++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t7=lbv;t7<=ubv;t7++) {
      O[t5][t6][t7] = bias[t7];;
    }
  }
}
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=255;t7++) {
    for (t8=0;t8<=575;t8++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        O[t6][t7][t9] += (I[t6][t7 / 16 + t8 / 192][(t7 % 16) + t8 / 64 - 3 * (t8 / 192)][t8 % 64] * W[t8 / 192][t8 / 64 - 3 * (t8 / 192)][t8 % 64][t9]);;
      }
    }
  }
}
}
