#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Depthwise 3x3 FORWARD, stride 1, N=32, C=64, out 16x16, input pre-padded to 18x18.
   Layout: I, O = NHWC.  W = RSCK with K = channel multiplier = 1 -> [3][3][64][1].
   O[n][h][w][c] = sum_{r,s} I[n][h+r][w+s][c] * W[r][s][c][0] */
extern float I[32][16 +2][16 +2][64];
extern float W[3][3][64][1];
extern float O[32][16][16][64];
void fwd(void);
float I[32][16 +2][16 +2][64];
float W[3][3][64][1];
float O[32][16][16][64];
void fwd(void) {
  int n,c,h,w,r,s;
  for(n=0;n<32;n++) for(h=0;h<16;h++)
    for(w=0;w<16;w++) for(c=0;c<64;c++) O[n][h][w][c]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=8*t2;t8<=8*t2+7;t8++) {
        for (t9=8*t3;t9<=8*t3+7;t9++) {
          for (t10=0;t10<=2;t10++) {
            for (t11=2*t10;t11<=2*t10+2;t11++) {
              lbv=0;
              ubv=63;
#pragma ivdep
#pragma vector always
              for (t12=lbv;t12<=ubv;t12++) {
                O[t7][t8][t9][t12] += (I[t7][t8 + t10][t9 + (-2*t10+t11)][t12] * W[t10][(-2*t10+t11)][t12][0]);;
              }
            }
          }
        }
      }
    }
  }
}
}
