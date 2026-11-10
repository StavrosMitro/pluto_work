#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[64][64][16 +2][16 +2];
extern float G[64][64][16][16];
extern float O[64][64][3][3];
void dweight(void);
float I[64][64][16 +2][16 +2];
float G[64][64][16][16];
float O[64][64][3][3];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<64;k++) for(c=0;c<64;c++)
    for(r=0;r<3;r++) for(s=0;s<3;s++) O[k][c][r][s]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24;
 register int lbv, ubv;
for (t10=0;t10<=4;t10++) {
  for (t11=0;t11<=63;t11++) {
    for (t13=0;t13<=63;t13++) {
      for (t15=0;t15<=2;t15++) {
        for (t17=0;t17<=2;t17++) {
          for (t19=13*t10;t19<=min(63,13*t10+12);t19++) {
            for (t21=0;t21<=15;t21++) {
              for (t23=0;t23<=15;t23++) {
                O[t11][t13][t15][t17] += (I[t19][t13][t15 + t21][t17 + t23] * G[t19][t11][t21][t23]);;
              }
            }
          }
        }
      }
    }
  }
}
}
