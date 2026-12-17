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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t5=0;t5<=1;t5++) {
      for (t6=2*t5;t6<=2*t5+2;t6++) {
        for (t7=max(6*t5,3*t6-1);t7<=min(6*t5+6,3*t6+2);t7++) {
          for (t8=32*t1;t8<=32*t1+31;t8++) {
            for (t9=16*t2;t9<=16*t2+15;t9++) {
              for (t10=0;t10<=15;t10++) {
                for (t11=max(max(ceild(16*t7-3,3),32*t5),16*t6-1);t11<=min(floord(16*t7+15,3),32*t5+31);t11++) {
                  for (t12=max(max(2*t11,32*t6),16*t7-t11-1);t12<=min(min(2*t11+2,32*t6+31),16*t7-t11+15);t12++) {
                    for (t13=max(32*t7,2*t11+2*t12);t13<=min(32*t7+31,2*t11+2*t12+2);t13++) {
                      lbv=0;
                      ubv=15;
#pragma ivdep
#pragma vector always
                      for (t14=lbv;t14<=ubv;t14++) {
                        O[t8][t9][t10][t14] += (I[t8][t11][t10 + (-2*t11+t12)][t14 + (-2*t11-2*t12+t13)] * W[t9][t11][(-2*t11+t12)][(-2*t11-2*t12+t13)]);;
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
}
