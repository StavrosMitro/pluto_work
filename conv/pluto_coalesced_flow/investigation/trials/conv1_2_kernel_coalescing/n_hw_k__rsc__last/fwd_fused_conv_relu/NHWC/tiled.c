#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][1024][32];
float R[32][1024][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=512*t2;t6<=512*t2+511;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t6][t8] = bias[t8];;
        O[t5][t6][t8] += (I[t5][t6 / 32 + 0 / 96][(t6 % 32) + 0 / 32 - 3 * (0 / 96)][0 % 32] * W[0 / 96][0 / 32 - 3 * (0 / 96)][0 % 32][t8]);;
      }
      for (t7=1;t7<=286;t7++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          O[t5][t6][t8] += (I[t5][t6 / 32 + t7 / 96][(t6 % 32) + t7 / 32 - 3 * (t7 / 96)][t7 % 32] * W[t7 / 96][t7 / 32 - 3 * (t7 / 96)][t7 % 32][t8]);;
        }
      }
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t6][t8] += (I[t5][t6 / 32 + 287 / 96][(t6 % 32) + 287 / 32 - 3 * (287 / 96)][287 % 32] * W[287 / 96][287 / 32 - 3 * (287 / 96)][287 % 32][t8]);;
        R[t5][t6][t8] = ((O[t5][t6][t8] > 0.0f) ? O[t5][t6][t8] : 0.0f);;
      }
    }
  }
}
}
