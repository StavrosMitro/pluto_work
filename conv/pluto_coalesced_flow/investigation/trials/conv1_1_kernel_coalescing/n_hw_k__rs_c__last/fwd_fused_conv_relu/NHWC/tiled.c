#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][3];
float W[3][3][3][32];
float bias[32];
float O[32][1024][32];
float R[32][1024][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=512*t2;t7<=512*t2+511;t7++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t10] = bias[t10];;
        O[t6][t7][t10] += (I[t6][t7 / 32 + 0 / 3][(t7 % 32) + (0 % 3)][0] * W[0 / 3][0 % 3][0][t10]);;
      }
      for (t9=1;t9<=2;t9++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t7][t10] += (I[t6][t7 / 32 + 0 / 3][(t7 % 32) + (0 % 3)][t9] * W[0 / 3][0 % 3][t9][t10]);;
        }
      }
      for (t8=1;t8<=7;t8++) {
        for (t9=2*t8;t9<=2*t8+2;t9++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t7][t10] += (I[t6][t7 / 32 + t8 / 3][(t7 % 32) + (t8 % 3)][(-2*t8+t9)] * W[t8 / 3][t8 % 3][(-2*t8+t9)][t10]);;
          }
        }
      }
      for (t9=16;t9<=17;t9++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t7][t10] += (I[t6][t7 / 32 + 8 / 3][(t7 % 32) + (8 % 3)][(t9-16)] * W[8 / 3][8 % 3][(t9-16)][t10]);;
        }
      }
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t10] += (I[t6][t7 / 32 + 8 / 3][(t7 % 32) + (8 % 3)][2] * W[8 / 3][8 % 3][2][t10]);;
        R[t6][t7][t10] = ((O[t6][t7][t10] > 0.0f) ? O[t6][t7][t10] : 0.0f);;
      }
    }
  }
}
}
