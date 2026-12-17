#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[64][64][((16 +2)*(16 +2)+2)];
extern float W[64][64][3][3];
extern float O[64][64][(16*(16 +2))];
void dinput(void);
float I[64][64][((16 +2)*(16 +2)+2)];
float W[64][64][3][3];
float O[64][64][(16*(16 +2))];
void dinput(void) {
  int n,c,t,k,r,s;
  for(n=0;n<64;n++) for(c=0;c<64;c++)
    for(t=0;t<(16*(16 +2));t++) O[n][c][t]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=3;t2++) {
    for (t4=0;t4<=1;t4++) {
      for (t5=2*t4;t5<=2*t4+2;t5++) {
        for (t6=max(6*t4,3*t5-1);t6<=min(6*t4+6,3*t5+2);t6++) {
          for (t7=32*t1;t7<=32*t1+31;t7++) {
            for (t8=16*t2;t8<=16*t2+15;t8++) {
              for (t9=max(max(ceild(16*t6-3,3),32*t4),16*t5-1);t9<=min(floord(16*t6+15,3),32*t4+31);t9++) {
                for (t10=max(max(32*t5,2*t9),16*t6-t9-1);t10<=min(min(32*t5+31,2*t9+2),16*t6-t9+15);t10++) {
                  for (t11=max(32*t6,2*t9+2*t10);t11<=min(32*t6+31,2*t9+2*t10+2);t11++) {
                    lbv=0;
                    ubv=287;
#pragma ivdep
#pragma vector always
                    for (t12=lbv;t12<=ubv;t12++) {
                      O[t7][t8][t12] += (I[t7][t9][t12 + 18 * (-2*t9+t10) + (-2*t9-2*t10+t11)] * W[t8][t9][(-2*t9+t10)][(-2*t9-2*t10+t11)]);;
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
