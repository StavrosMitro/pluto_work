#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][32][32 +2][32 +2];
extern float G[32][32][32][32];
extern float O[32][32][3][3];
void dweight(void);
float I[32][32][32 +2][32 +2];
float G[32][32][32][32];
float O[32][32][3][3];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<32;k++) for(c=0;c<32;c++)
    for(r=0;r<3;r++) for(s=0;s<3;s++) O[k][c][r][s]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=2;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t5=0;t5<=1;t5++) {
      for (t6=14*t1;t6<=min(31,14*t1+13);t6++) {
        for (t7=10*t2;t7<=min(31,10*t2+9);t7++) {
          for (t8=0;t8<=2;t8++) {
            for (t9=0;t9<=2;t9++) {
              for (t10=20*t5;t10<=min(31,20*t5+19);t10++) {
                for (t11=0;t11<=31;t11++) {
                  for (t12=0;t12<=31;t12++) {
                    O[t6][t7][t8][t9] += (I[t10][t7][t8 + t11][t9 + t12] * G[t10][t6][t11][t12]);;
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
}
