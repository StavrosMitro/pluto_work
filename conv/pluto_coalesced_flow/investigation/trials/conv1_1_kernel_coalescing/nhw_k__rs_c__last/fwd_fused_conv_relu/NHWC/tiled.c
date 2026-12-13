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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=1023;t1++) {
  for (t3=0;t3<=1;t3++) {
    for (t4=2*t3;t4<=2;t4++) {
      if ((t3 == 0) && (t4 == 0)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[t5][t8] = bias[t8];;
            O[t5][t8] += (I[t5 / 1024][t5 / 32 - 32 * (t5 / 1024) + 0 / 3][(t5 % 32) + (0 % 3)][0] * W[0 / 3][0 % 3][0][t8]);;
          }
          for (t7=1;t7<=2;t7++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t5][t8] += (I[t5 / 1024][t5 / 32 - 32 * (t5 / 1024) + 0 / 3][(t5 % 32) + (0 % 3)][t7] * W[0 / 3][0 % 3][t7][t8]);;
            }
          }
          for (t6=1;t6<=3;t6++) {
            for (t7=2*t6;t7<=min(7,2*t6+2);t7++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t5][t8] += (I[t5 / 1024][t5 / 32 - 32 * (t5 / 1024) + t6 / 3][(t5 % 32) + (t6 % 3)][(-2*t6+t7)] * W[t6 / 3][t6 % 3][(-2*t6+t7)][t8]);;
              }
            }
          }
        }
      }
      if ((t3 == 1) && (t4 == 2)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          for (t7=16;t7<=17;t7++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t5][t8] += (I[t5 / 1024][t5 / 32 - 32 * (t5 / 1024) + 8 / 3][(t5 % 32) + (8 % 3)][(t7-16)] * W[8 / 3][8 % 3][(t7-16)][t8]);;
            }
          }
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[t5][t8] += (I[t5 / 1024][t5 / 32 - 32 * (t5 / 1024) + 8 / 3][(t5 % 32) + (8 % 3)][2] * W[8 / 3][8 % 3][2][t8]);;
            R[t5][t8] = ((O[t5][t8] > 0.0f) ? O[t5][t8] : 0.0f);;
          }
        }
      }
      if ((t3 == 0) && (t4 >= 1)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          for (t6=4*t4-1;t6<=7;t6++) {
            for (t7=max(8*t4,2*t6);t7<=min(8*t4+7,2*t6+2);t7++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t5][t8] += (I[t5 / 1024][t5 / 32 - 32 * (t5 / 1024) + t6 / 3][(t5 % 32) + (t6 % 3)][(-2*t6+t7)] * W[t6 / 3][t6 % 3][(-2*t6+t7)][t8]);;
              }
            }
          }
        }
      }
    }
  }
}
}
