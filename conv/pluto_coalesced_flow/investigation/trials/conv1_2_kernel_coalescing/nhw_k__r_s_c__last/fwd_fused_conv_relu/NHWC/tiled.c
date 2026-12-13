#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32768][32];
float R[32768][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1023;t1++) {
  for (t5=0;t5<=34;t5++) {
    if (t5 == 0) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t10] = bias[t10];;
          O[t6][t10] += (I[t6 / 1024][0 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 0][0] * W[0][0][0][t10]);;
        }
        for (t9=1;t9<=7;t9++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t10] += (I[t6 / 1024][0 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 0][t9] * W[0][0][t9][t10]);;
          }
        }
      }
    }
    if (t5 == 34) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        for (t9=272;t9<=278;t9++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            O[t6][t10] += (I[t6 / 1024][2 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 2][(t9-248)] * W[2][2][(t9-248)][t10]);;
          }
        }
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t10] += (I[t6 / 1024][2 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + 2][31] * W[2][2][31][t10]);;
          R[t6][t10] = ((O[t6][t10] > 0.0f) ? O[t6][t10] : 0.0f);;
        }
      }
    }
    if ((t5 >= 1) && (t5 <= 33)) {
      for (t6=32*t1;t6<=32*t1+31;t6++) {
        for (t7=ceild(8*t5-93,93);t7<=floord(8*t5+7,93);t7++) {
          for (t8=max(ceild(8*t5-31*t7-31,31),2*t7);t8<=min(floord(8*t5-31*t7+7,31),2*t7+2);t8++) {
            for (t9=max(8*t5,31*t7+31*t8);t9<=min(8*t5+7,31*t7+31*t8+31);t9++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                O[t6][t10] += (I[t6 / 1024][t7 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + (-2*t7+t8)][(-31*t7-31*t8+t9)] * W[t7][(-2*t7+t8)][(-31*t7-31*t8+t9)][t10]);;
              }
            }
          }
        }
      }
    }
  }
}
}
