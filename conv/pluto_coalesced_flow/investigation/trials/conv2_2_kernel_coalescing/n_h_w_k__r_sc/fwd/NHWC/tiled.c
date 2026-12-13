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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=15;t7++) {
    for (t8=0;t8<=15;t8++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        O[t6][t7][t8][t9] = bias[t9];;
      }
    }
  }
}
for (t7=0;t7<=6;t7++) {
  for (t8=0;t8<=31;t8++) {
    for (t9=0;t9<=15;t9++) {
      for (t10=0;t10<=15;t10++) {
        for (t11=max(0,ceild(88*t7-191,191));t11<=min(2,floord(88*t7+87,191));t11++) {
          for (t12=max(191*t11,88*t7);t12<=min(191*t11+191,88*t7+87);t12++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t13=lbv;t13<=ubv;t13++) {
              O[t8][t9][t10][t13] += (I[t8][t9 + t11][t10 + (-191*t11+t12) / 64][(-191*t11+t12) % 64] * W[t11][(-191*t11+t12) / 64][(-191*t11+t12) % 64][t13]);;
            }
          }
        }
      }
    }
  }
}
}
