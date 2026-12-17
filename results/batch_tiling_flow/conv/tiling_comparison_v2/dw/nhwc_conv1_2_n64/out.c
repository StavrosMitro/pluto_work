#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[64][32 +2][32 +2][32];
extern float G[64][32][32][32];
extern float O[32][3][3][32];
void dweight(void);
float I[64][32 +2][32 +2][32];
float G[64][32][32][32];
float O[32][3][3][32];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<32;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<32;c++) O[k][r][s][c]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t5=0;t5<=6;t5++) {
  for (t6=31*t5;t6<=min(198,31*t5+31);t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=0;t8<=2;t8++) {
        for (t9=0;t9<=2;t9++) {
          for (t10=max(ceild(10*t6-31,31),10*t5);t10<=min(min(63,floord(10*t6+9,31)),10*t5+9);t10++) {
            for (t11=max(31*t10,10*t6);t11<=min(31*t10+31,10*t6+9);t11++) {
              for (t12=0;t12<=31;t12++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t13=lbv;t13<=ubv;t13++) {
                  O[t7][t8][t9][t13] += (I[t10][t8 + (-31*t10+t11)][t9 + t12][t13] * G[t10][(-31*t10+t11)][t12][t7]);;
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
