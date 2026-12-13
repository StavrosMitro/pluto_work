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
          for (t10=lbv;t10<=ubv;t10++) {
            O[t7][t8][t9][t10] = bias[t10];;
          }
        }
      }
    }
    for (t7=0;t7<=31;t7++) {
      for (t8=8*t2;t8<=8*t2+7;t8++) {
        for (t9=8*t3;t9<=8*t3+7;t9++) {
          for (t10=0;t10<=63;t10++) {
            for (t12=0;t12<=2;t12++) {
              for (t13=0;t13<=2;t13++) {
                for (t14=0;t14<=63;t14++) {
                  O[t7][t8][t9][t10] += (I[t7][t8 + t12][t9 + t13][t14] * W[t12][t13][t14][t10]);;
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
          for (t10=lbv;t10<=ubv;t10++) {
            R[t7][t8][t9][t10] = ((O[t7][t8][t9][t10] > 0.0f) ? O[t7][t8][t9][t10] : 0.0f);;
          }
        }
      }
    }
  }
}
}
