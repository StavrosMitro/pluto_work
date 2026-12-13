#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][3];
float W[3][3][3][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=16*t2;t8<=16*t2+15;t8++) {
      for (t9=0;t9<=31;t9++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t12=lbv;t12<=ubv;t12++) {
          O[t7][t8][t9][t12] = bias[t12];;
          O[t7][t8][t9][t12] += (I[t7][t8 + 0][t9 + 0 / 3][0 % 3] * W[0][0 / 3][0 % 3][t12]);;
        }
        for (t11=1;t11<=8;t11++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t12=lbv;t12<=ubv;t12++) {
            O[t7][t8][t9][t12] += (I[t7][t8 + 0][t9 + t11 / 3][t11 % 3] * W[0][t11 / 3][t11 % 3][t12]);;
          }
        }
        for (t11=8;t11<=16;t11++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t12=lbv;t12<=ubv;t12++) {
            O[t7][t8][t9][t12] += (I[t7][t8 + 1][t9 + (t11-8) / 3][(t11-8) % 3] * W[1][(t11-8) / 3][(t11-8) % 3][t12]);;
          }
        }
        for (t11=16;t11<=23;t11++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t12=lbv;t12<=ubv;t12++) {
            O[t7][t8][t9][t12] += (I[t7][t8 + 2][t9 + (t11-16) / 3][(t11-16) % 3] * W[2][(t11-16) / 3][(t11-16) % 3][t12]);;
          }
        }
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t12=lbv;t12<=ubv;t12++) {
          O[t7][t8][t9][t12] += (I[t7][t8 + 2][t9 + 8 / 3][8 % 3] * W[2][8 / 3][8 % 3][t12]);;
          R[t7][t8][t9][t12] = ((O[t7][t8][t9][t12] > 0.0f) ? O[t7][t8][t9][t12] : 0.0f);;
        }
      }
    }
  }
}
}
