#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][3][1158];
float W[32][3][3][3];
float O[32][32][1088];
float bias[32];
void kernel(void)
{
  int n;
  int k;
  int t;
  int c;
  int r;
  int s;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t4=0;t4<=31;t4++) {
    for (t5=8*t2;t5<=8*t2+7;t5++) {
      for (t6=0;t6<=2;t6++) {
        for (t7=0;t7<=2;t7++) {
          for (t8=0;t8<=2;t8++) {
            lbv=0;
            ubv=1087;
#pragma ivdep
#pragma vector always
            for (t9=lbv;t9<=ubv;t9++) {
              O[t4][t5][t9] += (I[t4][t6][34 * t7 + t8 + t9] * W[t5][t6][t7][t8]);;
            }
          }
        }
      }
    }
  }
}
}


