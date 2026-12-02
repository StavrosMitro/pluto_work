#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][18][18][32];
float W[32][16][16][64];
float O[3][3][32][64];
void kernel(void)
{
  int k;
  int r;
  int s;
  int c;
  int n;
  int h;
  int w;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t4=0;t4<=1;t4++) {
  for (t5=0;t5<=2;t5++) {
    for (t6=0;t6<=2;t6++) {
      for (t7=0;t7<=31;t7++) {
        for (t8=16*t4;t8<=16*t4+15;t8++) {
          for (t9=0;t9<=15;t9++) {
            for (t10=0;t10<=15;t10++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t11=lbv;t11<=ubv;t11++) {
                O[t5][t6][t7][t11] += (I[t8][t5 + t9][t6 + t10][t7] * W[t8][t9][t10][t11]);;
              }
            }
          }
        }
      }
    }
  }
}
}


