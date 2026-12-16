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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t5=32*t1;t5<=32*t1+31;t5++) {
    for (t6=0;t6<=31;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t6][t8] = bias[t8];;
        O[t5][t6][t8] += (I[t5 / 32][(t5 % 32) + 0 / 9][t6 + 0 / 3 - 3 * (0 / 9)][0 % 3] * W[0 / 9][0 / 3 - 3 * (0 / 9)][0 % 3][t8]);;
      }
      for (t7=1;t7<=25;t7++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          O[t5][t6][t8] += (I[t5 / 32][(t5 % 32) + t7 / 9][t6 + t7 / 3 - 3 * (t7 / 9)][t7 % 3] * W[t7 / 9][t7 / 3 - 3 * (t7 / 9)][t7 % 3][t8]);;
        }
      }
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t6][t8] += (I[t5 / 32][(t5 % 32) + 26 / 9][t6 + 26 / 3 - 3 * (26 / 9)][26 % 3] * W[26 / 9][26 / 3 - 3 * (26 / 9)][26 % 3][t8]);;
        R[t5][t6][t8] = ((O[t5][t6][t8] > 0.0f) ? O[t5][t6][t8] : 0.0f);;
      }
    }
  }
}
}
