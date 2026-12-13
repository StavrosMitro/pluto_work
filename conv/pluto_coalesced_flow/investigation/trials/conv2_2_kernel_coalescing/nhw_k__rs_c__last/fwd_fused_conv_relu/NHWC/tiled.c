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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=255;t1++) {
  for (t3=0;t3<=1;t3++) {
    for (t4=63*t3;t4<=min(70,63*t3+63);t4++) {
      if ((t3 == 0) && (t4 == 0)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[t5][t8] = bias[t8];;
            O[t5][t8] += (I[t5 / 256][t5 / 16 - 16 * (t5 / 256) + 0 / 3][(t5 % 16) + (0 % 3)][0] * W[0 / 3][0 % 3][0][t8]);;
          }
          for (t7=1;t7<=7;t7++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t5][t8] += (I[t5 / 256][t5 / 16 - 16 * (t5 / 256) + 0 / 3][(t5 % 16) + (0 % 3)][t7] * W[0 / 3][0 % 3][t7][t8]);;
            }
          }
        }
      }
      if ((t3 == 1) && (t4 == 70)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          for (t7=560;t7<=566;t7++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t5][t8] += (I[t5 / 256][t5 / 16 - 16 * (t5 / 256) + 8 / 3][(t5 % 16) + (8 % 3)][(t7-504)] * W[8 / 3][8 % 3][(t7-504)][t8]);;
            }
          }
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[t5][t8] += (I[t5 / 256][t5 / 16 - 16 * (t5 / 256) + 8 / 3][(t5 % 16) + (8 % 3)][63] * W[8 / 3][8 % 3][63][t8]);;
            R[t5][t8] = ((O[t5][t8] > 0.0f) ? O[t5][t8] : 0.0f);;
          }
        }
      }
      if ((t4 >= 1) && (t4 <= 69)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          for (t6=max(ceild(8*t4-63,63),8*t3);t6<=min(floord(8*t4+7,63),8*t3+7);t6++) {
            for (t7=max(8*t4,63*t6);t7<=min(8*t4+7,63*t6+63);t7++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t5][t8] += (I[t5 / 256][t5 / 16 - 16 * (t5 / 256) + t6 / 3][(t5 % 16) + (t6 % 3)][(-63*t6+t7)] * W[t6 / 3][t6 % 3][(-63*t6+t7)][t8]);;
              }
            }
          }
        }
      }
    }
  }
}
}
