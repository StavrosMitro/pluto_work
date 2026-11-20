#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][32 +2][32 +2][32];
extern float G[32][32][32][32];
extern float O[32][3][3][32];
void dweight(void);
float I[32][32 +2][32 +2][32];
float G[32][32][32][32];
float O[32][3][3][32];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<32;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<32;c++) O[k][r][s][c]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t5=0;t5<=3;t5++) {
    for (t6=20*t1;t6<=min(31,20*t1+19);t6++) {
      for (t7=0;t7<=2;t7++) {
        for (t8=0;t8<=2;t8++) {
          for (t9=9*t5;t9<=min(31,9*t5+8);t9++) {
            for (t10=0;t10<=31;t10++) {
              for (t11=0;t11<=31;t11++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t12=lbv;t12<=ubv;t12++) {
                  O[t6][t7][t8][t12] += (I[t9][t7 + t10][t8 + t11][t12] * G[t9][t10][t11][t6]);;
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
