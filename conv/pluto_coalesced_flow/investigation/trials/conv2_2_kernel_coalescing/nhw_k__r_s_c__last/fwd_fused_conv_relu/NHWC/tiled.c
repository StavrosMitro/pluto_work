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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=255;t1++) {
  for (t5=0;t5<=70;t5++) {
    if (t5 == 0) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t10] = bias[t10];;
          O[t6][t10] += (I[t6 / 256][0 + t6 / 16 - 16 * (t6 / 256)][(t6 % 16) + 0][0] * W[0][0][0][t10]);;
        }
        for (t9=1;t9<=7;t9++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t10] += (I[t6 / 256][0 + t6 / 16 - 16 * (t6 / 256)][(t6 % 16) + 0][t9] * W[0][0][t9][t10]);;
          }
        }
      }
    }
    if (t5 == 70) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        for (t9=560;t9<=566;t9++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t10] += (I[t6 / 256][2 + t6 / 16 - 16 * (t6 / 256)][(t6 % 16) + 2][(t9-504)] * W[2][2][(t9-504)][t10]);;
          }
        }
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t10] += (I[t6 / 256][2 + t6 / 16 - 16 * (t6 / 256)][(t6 % 16) + 2][63] * W[2][2][63][t10]);;
          R[t6][t10] = ((O[t6][t10] > 0.0f) ? O[t6][t10] : 0.0f);;
        }
      }
    }
    if ((t5 >= 1) && (t5 <= 69)) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        for (t7=ceild(8*t5-189,189);t7<=floord(8*t5+7,189);t7++) {
          for (t8=max(ceild(8*t5-63*t7-63,63),2*t7);t8<=min(floord(8*t5-63*t7+7,63),2*t7+2);t8++) {
            for (t9=max(8*t5,63*t7+63*t8);t9<=min(8*t5+7,63*t7+63*t8+63);t9++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                O[t6][t10] += (I[t6 / 256][t7 + t6 / 16 - 16 * (t6 / 256)][(t6 % 16) + (-2*t7+t8)][(-63*t7-63*t8+t9)] * W[t7][(-2*t7+t8)][(-63*t7-63*t8+t9)][t10]);;
              }
            }
          }
        }
      }
    }
  }
}
}
