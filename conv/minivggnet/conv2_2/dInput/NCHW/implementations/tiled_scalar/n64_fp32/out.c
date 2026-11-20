#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[64][64][16 +2][16 +2];
extern float W[64][64][3][3];
extern float O[64][64][16][16];
void dinput(void);
float I[64][64][16 +2][16 +2];
float W[64][64][3][3];
float O[64][64][16][16];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<64;n++) for(c=0;c<64;c++)
    for(h=0;h<16;h++) for(w=0;w<16;w++) O[n][c][h][w]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24;
 register int lbv, ubv;
for (t2=0;t2<=4;t2++) {
  for (t11=13*t2;t11<=min(63,13*t2+12);t11++) {
    for (t13=0;t13<=63;t13++) {
      for (t15=0;t15<=15;t15++) {
        for (t18=0;t18<=63;t18++) {
          for (t20=0;t20<=2;t20++) {
            for (t22=0;t22<=2;t22++) {
              lbv=0;
              ubv=15;
#pragma ivdep
#pragma vector always
              for (t23=lbv;t23<=ubv;t23++) {
                O[t11][t13][t15][t23] += (I[t11][t18][t15 + t20][t23 + t22] * W[t13][t18][t20][t22]);;
              }
            }
          }
        }
      }
    }
  }
}
}
