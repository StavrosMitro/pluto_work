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
for (t3=0;t3<=1;t3++) {
  for (t4=0;t4<=1;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=8*t3;t7<=8*t3+7;t7++) {
        for (t8=8*t4;t8<=8*t4+7;t8++) {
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
  }
}
for (t3=0;t3<=1;t3++) {
  for (t4=0;t4<=1;t4++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=8*t3;t8<=8*t3+7;t8++) {
        for (t9=8*t4;t9<=8*t4+7;t9++) {
          for (t10=0;t10<=63;t10++) {
            for (t11=0;t11<=2;t11++) {
              for (t13=0;t13<=2;t13++) {
                for (t15=0;t15<=63;t15++) {
                  O[t7][t8][t9][t10] += (I[t7][t8 + t11][t9 + t13][t15] * W[t11][t13][t15][t10]);;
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
