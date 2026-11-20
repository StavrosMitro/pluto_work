#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[64][16 +2][16 +2][64];
extern float G[64][16][16][64];
extern float O[64][3][3][64];
void dweight(void);
float I[64][16 +2][16 +2][64];
float G[64][16][16][64];
float O[64][3][3][64];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<64;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<64;c++) O[k][r][s][c]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t5=0;t5<=6;t5++) {
    for (t6=15*t5;t6<=min(96,15*t5+15);t6++) {
      for (t7=32*t1;t7<=32*t1+31;t7++) {
        for (t8=0;t8<=2;t8++) {
          for (t9=0;t9<=2;t9++) {
            for (t10=max(ceild(2*t6-3,3),10*t5);t10<=min(min(63,floord(2*t6+1,3)),10*t5+9);t10++) {
              for (t11=max(15*t10,10*t6);t11<=min(15*t10+15,10*t6+9);t11++) {
                for (t12=0;t12<=15;t12++) {
                  lbv=0;
                  ubv=63;
#pragma ivdep
#pragma vector always
                  for (t13=lbv;t13<=ubv;t13++) {
                    O[t7][t8][t9][t13] += (I[t10][t8 + (-15*t10+t11)][t9 + t12][t13] * G[t10][(-15*t10+t11)][t12][t7]);;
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
