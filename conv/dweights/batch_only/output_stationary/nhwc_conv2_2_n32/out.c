#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][16 +2][16 +2][64];
extern float G[32][16][16][64];
extern float O[3][3][64][64];
void dweight(void);
float I[32][16 +2][16 +2][64];
float G[32][16][16][64];
float O[3][3][64][64];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<64;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<64;c++) O[r][s][c][k]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24;
 register int lbv, ubv;
for (t10=0;t10<=2;t10++) {
  for (t12=0;t12<=2;t12++) {
    for (t14=0;t14<=2;t14++) {
      for (t16=0;t16<=63;t16++) {
        for (t18=13*t10;t18<=min(31,13*t10+12);t18++) {
          for (t20=0;t20<=15;t20++) {
            for (t22=0;t22<=15;t22++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t23=lbv;t23<=ubv;t23++) {
                O[t12][t14][t16][t23] += (I[t18][t12 + t20][t14 + t22][t16] * G[t18][t20][t22][t23]);;
              }
            }
          }
        }
      }
    }
  }
}
}
