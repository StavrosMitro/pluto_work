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
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t1=0;t1<=63;t1++) {
  for (t2=0;t2<=2;t2++) {
    for (t3=0;t3<=2;t3++) {
      for (t4=0;t4<=63;t4++) {
        for (t5=0;t5<=31;t5++) {
          for (t6=15*t5;t6<=15*t5+15;t6++) {
            for (t7=0;t7<=15;t7++) {
              O[t2][t3][t4][t1] += (I[t5][t2 + (-15*t5+t6)][t3 + t7][t4] * G[t5][(-15*t5+t6)][t7][t1]);;
            }
          }
        }
      }
    }
  }
}
}
