#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];
void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=31;t8++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t8][t10] = bias[t10];;
      }
      for (t10=0;t10<=2;t10++) {
        for (t11=0;t11<=2;t11++) {
          for (t12=0;t12<=31;t12++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t13=lbv;t13<=ubv;t13++) {
              O[t6][t7][t8][t13] += (I[t6][t7 + t10][t8 + t11][t12] * W[t10][t11][t12][t13]);;
            }
          }
        }
      }
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        R[t6][t7][t8][t10] = ((O[t6][t7][t8][t10] > 0.0f) ? O[t6][t7][t8][t10] : 0.0f);;
      }
    }
  }
}
}


