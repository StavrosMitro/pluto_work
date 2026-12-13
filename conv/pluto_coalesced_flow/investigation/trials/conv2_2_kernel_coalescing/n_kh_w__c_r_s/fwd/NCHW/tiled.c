#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][1024][16];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=1023;t6++) {
    lbv=0;
    ubv=15;
#pragma ivdep
#pragma vector always
    for (t7=lbv;t7<=ubv;t7++) {
      O[t5][t6][t7] = bias[t6 / 16];;
    }
  }
}
for (t8=0;t8<=31;t8++) {
  for (t9=0;t9<=1023;t9++) {
    for (t10=0;t10<=63;t10++) {
      for (t11=2*t10;t11<=2*t10+2;t11++) {
        for (t12=2*t10+2*t11;t12<=2*t10+2*t11+2;t12++) {
          lbv=0;
          ubv=15;
#pragma ivdep
#pragma vector always
          for (t13=lbv;t13<=ubv;t13++) {
            O[t8][t9][t13] += (I[t8][t10][(t9 % 16) + (-2*t10+t11)][t13 + (-2*t10-2*t11+t12)] * W[t9 / 16][t10][(-2*t10+t11)][(-2*t10-2*t11+t12)]);;
          }
        }
      }
    }
  }
}
}
