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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=1023;t6++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t7=lbv;t7<=ubv;t7++) {
      O[t5][t6][t7] = bias[t7];;
    }
  }
}
for (t7=0;t7<=31;t7++) {
  for (t8=0;t8<=1023;t8++) {
    for (t9=0;t9<=2;t9++) {
      for (t10=95*t9;t10<=95*t9+95;t10++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t11=lbv;t11<=ubv;t11++) {
          O[t7][t8][t11] += (I[t7][t9 + t8 / 32][(t8 % 32) + (-95*t9+t10) / 32][(-95*t9+t10) % 32] * W[t9][(-95*t9+t10) / 32][(-95*t9+t10) % 32][t11]);;
        }
      }
    }
  }
}
}
