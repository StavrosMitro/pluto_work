#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float W[3][3][32][64];
float bias[64];
float O[8192][64];
float R[8192][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=255;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      O[t4][t5] = bias[t5];;
    }
  }
}
for (t2=0;t2<=255;t2++) {
  for (t4=0;t4<=1;t4++) {
    for (t5=31*t4;t5<=min(34,31*t4+31);t5++) {
      for (t6=32*t2;t6<=32*t2+31;t6++) {
        for (t7=max(ceild(8*t5-31,31),8*t4);t7<=min(min(8,floord(8*t5+7,31)),8*t4+7);t7++) {
          for (t8=max(8*t5,31*t7);t8<=min(8*t5+7,31*t7+31);t8++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t9=lbv;t9<=ubv;t9++) {
              O[t6][t9] += (I[t6 / 256][t6 / 16 - 16 * (t6 / 256) + t7 / 3][(t6 % 16) + (t7 % 3)][(-31*t7+t8)] * W[t7 / 3][t7 % 3][(-31*t7+t8)][t9]);;
            }
          }
        }
      }
    }
  }
}
}
