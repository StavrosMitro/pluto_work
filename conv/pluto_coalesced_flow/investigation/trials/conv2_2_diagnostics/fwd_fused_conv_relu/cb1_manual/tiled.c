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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=8*t2;t8<=8*t2+7;t8++) {
        for (t9=8*t3;t9<=8*t3+7;t9++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t14=lbv;t14<=ubv;t14++) {
            O[t7][t8][t9][t14] = bias[t14];;
          }
        }
      }
    }
    for (t7=0;t7<=31;t7++) {
      for (t8=8*t2;t8<=8*t2+7;t8++) {
        for (t9=8*t3;t9<=8*t3+7;t9++) {
          for (t11=0;t11<=2;t11++) {
            for (t12=0;t12<=2;t12++) {
              for (t13=0;t13<=63;t13++) {
                lbv=0;
                ubv=63;
#pragma ivdep
#pragma vector always
                for (t14=lbv;t14<=ubv;t14++) {
                  O[t7][t8][t9][t14] += (I[t7][t8 + t11][t9 + t12][t13] * W[t11][t12][t13][t14]);;
                }
              }
            }
          }
        }
      }
    }
    for (t7=0;t7<=31;t7++) {
      for (t8=8*t2;t8<=8*t2+7;t8++) {
        for (t9=8*t3;t9<=8*t3+7;t9++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t14=lbv;t14<=ubv;t14++) {
            R[t7][t8][t9][t14] = ((O[t7][t8][t9][t14] > 0.0f) ? O[t7][t8][t9][t14] : 0.0f);;
          }
        }
      }
    }
  }
}
}
