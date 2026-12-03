#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t3=0;t3<=7;t3++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=8*t3;t7<=8*t3+7;t7++) {
      for (t8=0;t8<=15;t8++) {
        lbv=0;
        ubv=15;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          O[t6][t7][t8][t9] = bias[t7];;
        }
      }
    }
  }
}
for (t3=0;t3<=3;t3++) {
  for (t6=0;t6<=1;t6++) {
    for (t7=2*t6;t7<=2*t6+2;t7++) {
      for (t8=max(6*t6,3*t7-1);t8<=min(6*t6+6,3*t7+2);t8++) {
        for (t9=0;t9<=31;t9++) {
          for (t10=16*t3;t10<=16*t3+15;t10++) {
            for (t11=0;t11<=15;t11++) {
              for (t12=max(max(ceild(16*t8-3,3),32*t6),16*t7-1);t12<=min(floord(16*t8+15,3),32*t6+31);t12++) {
                for (t13=max(max(2*t12,32*t7),16*t8-t12-1);t13<=min(min(2*t12+2,32*t7+31),16*t8-t12+15);t13++) {
                  for (t14=max(32*t8,2*t12+2*t13);t14<=min(32*t8+31,2*t12+2*t13+2);t14++) {
                    lbv=0;
                    ubv=15;
#pragma ivdep
#pragma vector always
                    for (t15=lbv;t15<=ubv;t15++) {
                      O[t9][t10][t11][t15] += (I[t9][t12][t11 + (-2*t12+t13)][t15 + (-2*t12-2*t13+t14)] * W[t10][t12][(-2*t12+t13)][(-2*t12-2*t13+t14)]);;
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
}
