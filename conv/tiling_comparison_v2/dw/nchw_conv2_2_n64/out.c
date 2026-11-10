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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t5=0;t5<=1;t5++) {
      for (t6=15*t5;t6<=min(28,15*t5+15);t6++) {
        for (t7=32*t1;t7<=32*t1+31;t7++) {
          for (t8=17*t2;t8<=min(63,17*t2+16);t8++) {
            for (t9=0;t9<=2;t9++) {
              for (t10=0;t10<=2;t10++) {
                for (t11=max(ceild(34*t6-15,15),34*t5);t11<=min(min(63,floord(34*t6+33,15)),34*t5+33);t11++) {
                  for (t12=max(15*t11,34*t6);t12<=min(15*t11+15,34*t6+33);t12++) {
                    for (t13=0;t13<=15;t13++) {
                      O[t7][t8][t9][t10] += (I[t11][t8][t9 + (-15*t11+t12)][t10 + t13] * G[t11][t7][(-15*t11+t12)][t13]);;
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
}
