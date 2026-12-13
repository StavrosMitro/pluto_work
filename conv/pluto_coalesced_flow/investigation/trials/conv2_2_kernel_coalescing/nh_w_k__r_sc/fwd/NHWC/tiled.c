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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=15;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    for (t6=0;t6<=15;t6++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        O[t5][t6][t7] = bias[t7];;
      }
    }
  }
}
for (t2=0;t2<=15;t2++) {
  for (t7=32*t2;t7<=32*t2+31;t7++) {
    for (t8=0;t8<=15;t8++) {
      for (t9=0;t9<=2;t9++) {
        for (t10=191*t9;t10<=191*t9+191;t10++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            O[t7][t8][t11] += (I[t7 / 16][(t7 % 16) + t9][t8 + (-191*t9+t10) / 64][(-191*t9+t10) % 64] * W[t9][(-191*t9+t10) / 64][(-191*t9+t10) % 64][t11]);;
          }
        }
      }
    }
  }
}
}
