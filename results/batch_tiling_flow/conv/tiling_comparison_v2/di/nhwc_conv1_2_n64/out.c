#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[64][32 +2][32 +2][32];
extern float W[3][3][32][32];
extern float O[64][32][32][32];
void dinput(void);
float I[64][32 +2][32 +2][32];
float W[3][3][32][32];
float O[64][32][32][32];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<64;n++) for(h=0;h<32;h++)
    for(w=0;w<32;w++) for(c=0;c<32;c++) O[n][h][w][c]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=6;t2++) {
    for (t3=0;t3<=6;t3++) {
      for (t5=0;t5<=3;t5++) {
        for (t6=2*t5;t6<=min(6,2*t5+2);t6++) {
          for (t7=max(6*t5,3*t6-1);t7<=min(min(19,6*t5+6),3*t6+2);t7++) {
            for (t8=32*t1;t8<=32*t1+31;t8++) {
              for (t9=5*t2;t9<=min(31,5*t2+4);t9++) {
                for (t10=5*t3;t10<=min(31,5*t3+4);t10++) {
                  for (t11=max(max(ceild(5*t7-3,3),10*t5),5*t6-1);t11<=min(min(31,floord(5*t7+4,3)),10*t5+9);t11++) {
                    for (t12=max(max(2*t11,10*t6),5*t7-t11-1);t12<=min(min(2*t11+2,10*t6+9),5*t7-t11+4);t12++) {
                      for (t13=max(10*t7,2*t11+2*t12);t13<=min(10*t7+9,2*t11+2*t12+2);t13++) {
                        lbv=0;
                        ubv=31;
#pragma ivdep
#pragma vector always
                        for (t14=lbv;t14<=ubv;t14++) {
                          O[t8][t9][t10][t14] += (I[t8][t9 + (-2*t11+t12)][t10 + (-2*t11-2*t12+t13)][t11] * W[(-2*t11+t12)][(-2*t11-2*t12+t13)][t11][t14]);;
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
}
