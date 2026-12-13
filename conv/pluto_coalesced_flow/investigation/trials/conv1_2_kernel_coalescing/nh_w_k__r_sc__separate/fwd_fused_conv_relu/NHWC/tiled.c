#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[1024][32][32];
float R[1024][32][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t6=32*t1;t6<=32*t1+31;t6++) {
    for (t7=0;t7<=31;t7++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t10] = bias[t10];;
        O[t6][t7][t10] += (I[t6 / 32][(t6 % 32) + 0][t7 + 0 / 32][0 % 32] * W[0][0 / 32][0 % 32][t10]);;
      }
      for (t9=1;t9<=95;t9++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t7][t10] += (I[t6 / 32][(t6 % 32) + 0][t7 + t9 / 32][t9 % 32] * W[0][t9 / 32][t9 % 32][t10]);;
        }
      }
      for (t8=1;t8<=2;t8++) {
        for (t9=95*t8;t9<=95*t8+95;t9++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t7][t10] += (I[t6 / 32][(t6 % 32) + t8][t7 + (-95*t8+t9) / 32][(-95*t8+t9) % 32] * W[t8][(-95*t8+t9) / 32][(-95*t8+t9) % 32][t10]);;
          }
        }
      }
    }
  }
  for (t6=32*t1;t6<=32*t1+31;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=0;t8<=31;t8++) {
        R[t6][t7][t8] = ((O[t6][t7][t8] > 0.0f) ? O[t6][t7][t8] : 0.0f);;
      }
    }
  }
}
}
