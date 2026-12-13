#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][16384];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t3=0;t3<=31;t3++) {
  for (t4=0;t4<=31;t4++) {
    lbv=512*t3;
    ubv=512*t3+511;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      O[t4][t5] = bias[t5 / 256];;
    }
  }
}
for (t3=0;t3<=31;t3++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=63;t8++) {
      for (t9=2*t8;t9<=2*t8+2;t9++) {
        for (t10=2*t8+2*t9;t10<=2*t8+2*t9+2;t10++) {
          lbv=512*t3;
          ubv=512*t3+511;
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            O[t7][t11] += (I[t7][t8][(-2*t8+t9) + t11 / 16 - 16 * (t11 / 256)][(t11 % 16) + (-2*t8-2*t9+t10)] * W[t11 / 256][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
          }
        }
      }
    }
  }
}
}
