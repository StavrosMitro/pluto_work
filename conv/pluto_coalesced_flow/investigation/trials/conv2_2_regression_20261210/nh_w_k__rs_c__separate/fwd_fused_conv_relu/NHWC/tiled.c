#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[512][16][64];
float R[512][16][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t5=0;t5<=1;t5++) {
    if (t5 == 0) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        for (t7=0;t7<=15;t7++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t7][t10] = bias[t10];;
            O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + 0 / 3][(0 % 3) + t7][0] * W[0 / 3][0 % 3][0][t10]);;
          }
          for (t9=1;t9<=63;t9++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + 0 / 3][(0 % 3) + t7][t9] * W[0 / 3][0 % 3][t9][t10]);;
            }
          }
          for (t8=1;t8<=5;t8++) {
            for (t9=63*t8;t9<=min(343,63*t8+63);t9++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + t8 / 3][(t8 % 3) + t7][(-63*t8+t9)] * W[t8 / 3][t8 % 3][(-63*t8+t9)][t10]);;
              }
            }
          }
        }
      }
    }
    if (t5 == 1) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        for (t7=0;t7<=15;t7++) {
          for (t8=5;t8<=8;t8++) {
            for (t9=max(344,63*t8);t9<=63*t8+63;t9++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + t8 / 3][(t8 % 3) + t7][(-63*t8+t9)] * W[t8 / 3][t8 % 3][(-63*t8+t9)][t10]);;
              }
            }
          }
        }
      }
    }
  }
  for (t6=32*t1;t6<=32*t1+31;t6++) {
    for (t7=0;t7<=15;t7++) {
      for (t8=0;t8<=63;t8++) {
        R[t6][t7][t8] = ((O[t6][t7][t8] > 0.0f) ? O[t6][t7][t8] : 0.0f);;
      }
    }
  }
}
}
