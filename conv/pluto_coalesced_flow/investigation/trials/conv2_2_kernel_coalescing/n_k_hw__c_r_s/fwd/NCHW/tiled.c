#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][256];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t3=0;t3<=7;t3++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=8*t3;t6<=8*t3+7;t6++) {
      lbv=0;
      ubv=255;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        O[t5][t6][t7] = bias[t6];;
      }
    }
  }
}
for (t3=0;t3<=3;t3++) {
  for (t5=0;t5<=2;t5++) {
    for (t6=ceild(6*t5-4,5);t6<=floord(6*t5+6,5);t6++) {
      for (t7=max(ceild(18*t5-4,5),3*t6-1);t7<=min(min(9,floord(18*t5+18,5)),3*t6+2);t7++) {
        for (t8=0;t8<=31;t8++) {
          for (t9=16*t3;t9<=16*t3+15;t9++) {
            for (t10=max(max(ceild(20*t7-3,3),24*t5),20*t6-1);t10<=min(min(63,floord(20*t7+19,3)),24*t5+23);t10++) {
              for (t11=max(max(2*t10,40*t6),20*t7-t10-1);t11<=min(min(2*t10+2,40*t6+39),20*t7-t10+19);t11++) {
                for (t12=max(40*t7,2*t10+2*t11);t12<=min(40*t7+39,2*t10+2*t11+2);t12++) {
                  lbv=0;
                  ubv=255;
#pragma ivdep
#pragma vector always
                  for (t13=lbv;t13<=ubv;t13++) {
                    O[t8][t9][t13] += (I[t8][t10][(-2*t10+t11) + t13 / 16][(t13 % 16) + (-2*t10-2*t11+t12)] * W[t9][t10][(-2*t10+t11)][(-2*t10-2*t11+t12)]);;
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
