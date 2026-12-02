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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t7=16*t1;t7<=16*t1+15;t7++) {
      for (t8=8*t2;t8<=8*t2+7;t8++) {
        for (t9=0;t9<=31;t9++) {
          for (t10=0;t10<=31;t10++) {
            O[t7][t8][t9][t10] = bias[t10];;
            for (t12=0;t12<=2;t12++) {
              for (t13=0;t13<=2;t13++) {
                for (t14=0;t14<=31;t14++) {
                  O[t7][t8][t9][t10] += (I[t7][t8 + t12][t9 + t13][t14] * W[t12][t13][t14][t10]);;
                }
              }
            }
            R[t7][t8][t9][t10] = ((O[t7][t8][t9][t10] > 0.0f) ? O[t7][t8][t9][t10] : 0.0f);;
          }
        }
      }
    }
  }
}
}


