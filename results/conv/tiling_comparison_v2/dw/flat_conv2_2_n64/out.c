#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[64][64][(16 +2)*(16 +2)+2];
extern float G[64][64][(16*(16 +2))];
extern float O[64][64][3][3];
void dweight(void);
float I[64][64][(16 +2)*(16 +2)+2];
float G[64][64][(16*(16 +2))];
float O[64][64][3][3];
void dweight(void) {
  int n,c,k,t,r,s;
  for(k=0;k<64;k++) for(c=0;c<64;c++)
    for(r=0;r<3;r++) for(s=0;s<3;s++) O[k][c][r][s]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=4;t1++) {
  for (t2=0;t2<=2;t2++) {
    for (t5=0;t5<=1;t5++) {
      for (t6=15*t1;t6<=min(63,15*t1+14);t6++) {
        for (t7=22*t2;t7<=min(63,22*t2+21);t7++) {
          for (t8=0;t8<=2;t8++) {
            for (t9=0;t9<=2;t9++) {
              for (t10=45*t5;t10<=min(63,45*t5+44);t10++) {
                for (t11=0;t11<=287;t11++) {
                  O[t6][t7][t8][t9] += (I[t10][t7][18 * t8 + t9 + t11] * G[t10][t6][t11]);;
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
