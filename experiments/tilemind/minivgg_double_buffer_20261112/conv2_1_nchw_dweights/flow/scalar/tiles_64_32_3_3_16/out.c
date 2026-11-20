#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][32][18][18];
float W[32][64][16][16];
float O[64][32][3][3];
void kernel(void)
{
  int k;
  int c;
  int r;
  int s;
  int n;
  int h;
  int w;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t5=0;t5<=1;t5++) {
  for (t6=0;t6<=63;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=0;t8<=2;t8++) {
        for (t9=0;t9<=2;t9++) {
          for (t10=16*t5;t10<=16*t5+15;t10++) {
            for (t11=0;t11<=15;t11++) {
              for (t12=0;t12<=15;t12++) {
                O[t6][t7][t8][t9] += (I[t10][t7][t8 + t11][t9 + t12] * W[t10][t6][t11][t12]);;
              }
            }
          }
        }
      }
    }
  }
}
}


