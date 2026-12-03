#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][16][16][64];
float R[32][16][16][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=15;t7++) {
    for (t8=0;t8<=15;t8++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        O[t6][t7][t8][t9] = bias[t9];;
      }
    }
  }
}
for (t3=0;t3<=1;t3++) {
  for (t4=0;t4<=1;t4++) {
    for (t8=0;t8<=70;t8++) {
      for (t9=0;t9<=31;t9++) {
        for (t10=8*t3;t10<=8*t3+7;t10++) {
          for (t11=8*t4;t11<=8*t4+7;t11++) {
            for (t12=max(0,ceild(8*t8-189,189));t12<=min(2,floord(8*t8+7,189));t12++) {
              for (t13=max(ceild(8*t8-63*t12-63,63),2*t12);t13<=min(floord(8*t8-63*t12+7,63),2*t12+2);t13++) {
                for (t14=max(8*t8,63*t12+63*t13);t14<=min(8*t8+7,63*t12+63*t13+63);t14++) {
                  lbv=0;
                  ubv=63;
#pragma ivdep
#pragma vector always
                  for (t15=lbv;t15<=ubv;t15++) {
                    O[t9][t10][t11][t15] += (I[t9][t10 + t12][t11 + (-2*t12+t13)][(-63*t12-63*t13+t14)] * W[t12][(-2*t12+t13)][(-63*t12-63*t13+t14)][t15]);;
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
}
