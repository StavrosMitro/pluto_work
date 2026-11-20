#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[64][32][((32 +2)*(32 +2)+2)];
extern float W[32][32][3][3];
extern float O[64][32][(32*(32 +2))];
void dinput(void);
float I[64][32][((32 +2)*(32 +2)+2)];
float W[32][32][3][3];
float O[64][32][(32*(32 +2))];
void dinput(void) {
  int n,c,t,k,r,s;
  for(n=0;n<64;n++) for(c=0;c<32;c++)
    for(t=0;t<(32*(32 +2));t++) O[n][c][t]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t3=0;t3<=2;t3++) {
      for (t5=0;t5<=2;t5++) {
        for (t6=max(2*t5,3*t5-1);t6<=min(6,3*t5+2);t6++) {
          for (t7=32*t1;t7<=32*t1+31;t7++) {
            for (t8=16*t2;t8<=16*t2+15;t8++) {
              for (t9=max(max(0,ceild(16*t6-3,3)),16*t5-1);t9<=min(31,floord(16*t6+15,3));t9++) {
                for (t10=max(max(32*t5,2*t9),16*t6-t9-1);t10<=min(min(32*t5+31,2*t9+2),16*t6-t9+15);t10++) {
                  for (t11=max(32*t6,2*t9+2*t10);t11<=min(32*t6+31,2*t9+2*t10+2);t11++) {
                    lbv=512*t3;
                    ubv=min(1087,512*t3+511);
#pragma ivdep
#pragma vector always
                    for (t12=lbv;t12<=ubv;t12++) {
                      O[t7][t8][t12] += (I[t7][t9][t12 + 34 * (-2*t9+t10) + (-2*t9-2*t10+t11)] * W[t8][t9][(-2*t9+t10)][(-2*t9-2*t10+t11)]);;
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
