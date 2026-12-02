#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][18][18][32];
float W[3][3][32][64];
float O[32][16][16][64];
float bias[64];
void kernel(void)
{
  int n;
  int k;
  int h;
  int w;
  int r;
  int s;
  int c;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t3=0;t3<=1;t3++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=0;t6<=15;t6++) {
      for (t7=8*t3;t7<=8*t3+7;t7++) {
        for (t8=0;t8<=2;t8++) {
          for (t9=0;t9<=2;t9++) {
            for (t10=0;t10<=31;t10++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t11=lbv;t11<=ubv;t11++) {
                O[t5][t6][t7][t11] += (I[t5][t6 + t8][t7 + t9][t10] * W[t8][t9][t10][t11]);;
              }
            }
          }
        }
      }
    }
  }
}
}


