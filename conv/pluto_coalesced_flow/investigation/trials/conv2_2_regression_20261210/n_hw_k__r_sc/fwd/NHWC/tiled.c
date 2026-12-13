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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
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
for (t7=0;t7<=31;t7++) {
  for (t8=0;t8<=255;t8++) {
    for (t9=0;t9<=2;t9++) {
      for (t10=191*t9;t10<=191*t9+191;t10++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t11=lbv;t11<=ubv;t11++) {
          O[t7][t8][t11] += (I[t7][t9 + t8 / 16][(t8 % 16) + (-191*t9+t10) / 64][(-191*t9+t10) % 64] * W[t9][(-191*t9+t10) / 64][(-191*t9+t10) % 64][t11]);;
        }
      }
    }
  }
}
}
