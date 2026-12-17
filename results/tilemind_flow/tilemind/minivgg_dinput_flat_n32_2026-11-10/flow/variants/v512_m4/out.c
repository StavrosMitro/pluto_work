#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
extern float I[32][32][1158];
extern float W[32][32][3][3];
extern float O[32][32][1088];
void dinput(void);
float I[32][32][1158];
float W[32][32][3][3];
float O[32][32][1088];
void dinput(void)
{
  int n;
  int c;
  int t;
  int k;
  int r;
  int s;
  for (n = 0; n < 32; n++)
    for (c = 0; c < 32; c++)
    for (t = 0; t < 1088; t++)
    O[n][c][t] = 0.0f;



  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=3;t1++) {
  for (t3=0;t3<=1;t3++) {
    for (t4=8*t1;t4<=8*t1+7;t4++) {
      for (t5=0;t5<=31;t5++) {
        for (t6=16*t3;t6<=16*t3+15;t6++) {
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
}


