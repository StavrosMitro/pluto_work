#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][3];
float W[3][3][3][32];
float bias[32];
float O[32768][32];
float R[32768][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=1023;t1++) {
  for (t3=0;t3<=3;t3++) {
    if (t3 == 0) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          O[t4][t6] = bias[t6];;
          O[t4][t6] += (I[t4 / 1024][t4 / 32 - 32 * (t4 / 1024) + 0 / 9][(t4 % 32) + 0 / 3 - 3 * (0 / 9)][0 % 3] * W[0 / 9][0 / 3 - 3 * (0 / 9)][0 % 3][t6]);;
        }
        for (t5=1;t5<=7;t5++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            O[t4][t6] += (I[t4 / 1024][t4 / 32 - 32 * (t4 / 1024) + t5 / 9][(t4 % 32) + t5 / 3 - 3 * (t5 / 9)][t5 % 3] * W[t5 / 9][t5 / 3 - 3 * (t5 / 9)][t5 % 3][t6]);;
          }
        }
      }
    }
    if (t3 == 3) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        for (t5=24;t5<=25;t5++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            O[t4][t6] += (I[t4 / 1024][t4 / 32 - 32 * (t4 / 1024) + t5 / 9][(t4 % 32) + t5 / 3 - 3 * (t5 / 9)][t5 % 3] * W[t5 / 9][t5 / 3 - 3 * (t5 / 9)][t5 % 3][t6]);;
          }
        }
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          O[t4][t6] += (I[t4 / 1024][t4 / 32 - 32 * (t4 / 1024) + 26 / 9][(t4 % 32) + 26 / 3 - 3 * (26 / 9)][26 % 3] * W[26 / 9][26 / 3 - 3 * (26 / 9)][26 % 3][t6]);;
          R[t4][t6] = ((O[t4][t6] > 0.0f) ? O[t4][t6] : 0.0f);;
        }
      }
    }
    if ((t3 >= 1) && (t3 <= 2)) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        for (t5=8*t3;t5<=8*t3+7;t5++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            O[t4][t6] += (I[t4 / 1024][t4 / 32 - 32 * (t4 / 1024) + t5 / 9][(t4 % 32) + t5 / 3 - 3 * (t5 / 9)][t5 % 3] * W[t5 / 9][t5 / 3 - 3 * (t5 / 9)][t5 % 3][t6]);;
          }
        }
      }
    }
  }
}
}
