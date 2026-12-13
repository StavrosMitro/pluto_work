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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=255;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      O[t4][t5] = bias[t5];;
    }
  }
}
for (t2=0;t2<=255;t2++) {
  for (t6=0;t6<=70;t6++) {
    for (t7=32*t2;t7<=32*t2+31;t7++) {
      for (t8=max(0,ceild(8*t6-189,189));t8<=min(2,floord(8*t6+7,189));t8++) {
        for (t9=max(ceild(8*t6-63*t8-63,63),2*t8);t9<=min(floord(8*t6-63*t8+7,63),2*t8+2);t9++) {
          for (t10=max(8*t6,63*t8+63*t9);t10<=min(8*t6+7,63*t8+63*t9+63);t10++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              O[t7][t11] += (I[t7 / 256][t8 + t7 / 16 - 16 * (t7 / 256)][(t7 % 16) + (-2*t8+t9)][(-63*t8-63*t9+t10)] * W[t8][(-2*t8+t9)][(-63*t8-63*t9+t10)][t11]);;
            }
          }
        }
      }
    }
  }
}
}
