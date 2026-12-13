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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t2=0;t2<=15;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    for (t6=0;t6<=15;t6++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        O[t5][t6][t7] = bias[t7];;
      }
    }
  }
}
for (t2=0;t2<=15;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t7=0;t7<=70;t7++) {
      for (t8=32*t2;t8<=32*t2+31;t8++) {
        for (t9=8*t3;t9<=8*t3+7;t9++) {
          for (t10=max(0,ceild(8*t7-189,189));t10<=min(2,floord(8*t7+7,189));t10++) {
            for (t11=max(ceild(8*t7-63*t10-63,63),2*t10);t11<=min(floord(8*t7-63*t10+7,63),2*t10+2);t11++) {
              for (t12=max(8*t7,63*t10+63*t11);t12<=min(8*t7+7,63*t10+63*t11+63);t12++) {
                lbv=0;
                ubv=63;
#pragma ivdep
#pragma vector always
                for (t13=lbv;t13<=ubv;t13++) {
                  O[t8][t9][t13] += (I[t8 / 16][(t8 % 16) + t10][t9 + (-2*t10+t11)][(-63*t10-63*t11+t12)] * W[t10][(-2*t10+t11)][(-63*t10-63*t11+t12)][t13]);;
                }
              }
            }
          }
        }
      }
    }
  }
}
}
