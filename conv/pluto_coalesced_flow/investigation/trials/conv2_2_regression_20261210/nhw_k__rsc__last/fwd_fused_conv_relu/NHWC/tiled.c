#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[8192][64];
float R[8192][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=255;t1++) {
  for (t3=0;t3<=71;t3++) {
    if (t3 == 0) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          O[t4][t6] = bias[t6];;
          O[t4][t6] += (I[t4 / 256][t4 / 16 - 16 * (t4 / 256) + 0 / 192][(t4 % 16) + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t6]);;
        }
        for (t5=1;t5<=7;t5++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            O[t4][t6] += (I[t4 / 256][t4 / 16 - 16 * (t4 / 256) + t5 / 192][(t4 % 16) + t5 / 64 - 3 * (t5 / 192)][t5 % 64] * W[t5 / 192][t5 / 64 - 3 * (t5 / 192)][t5 % 64][t6]);;
          }
        }
      }
    }
    if (t3 == 71) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        for (t5=568;t5<=574;t5++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            O[t4][t6] += (I[t4 / 256][t4 / 16 - 16 * (t4 / 256) + t5 / 192][(t4 % 16) + t5 / 64 - 3 * (t5 / 192)][t5 % 64] * W[t5 / 192][t5 / 64 - 3 * (t5 / 192)][t5 % 64][t6]);;
          }
        }
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          O[t4][t6] += (I[t4 / 256][t4 / 16 - 16 * (t4 / 256) + 575 / 192][(t4 % 16) + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t6]);;
          R[t4][t6] = ((O[t4][t6] > 0.0f) ? O[t4][t6] : 0.0f);;
        }
      }
    }
    if ((t3 >= 1) && (t3 <= 70)) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        for (t5=8*t3;t5<=8*t3+7;t5++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            O[t4][t6] += (I[t4 / 256][t4 / 16 - 16 * (t4 / 256) + t5 / 192][(t4 % 16) + t5 / 64 - 3 * (t5 / 192)][t5 % 64] * W[t5 / 192][t5 / 64 - 3 * (t5 / 192)][t5 % 64][t6]);;
          }
        }
      }
    }
  }
}
}
