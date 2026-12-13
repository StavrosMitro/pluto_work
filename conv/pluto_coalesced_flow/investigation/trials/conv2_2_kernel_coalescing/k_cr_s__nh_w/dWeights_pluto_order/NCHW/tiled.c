#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[64][192][3];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=5;t3++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t6=32*t3;t6<=32*t3+31;t6++) {
        lbv=0;
        ubv=2;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          dW[t5][t6][t7] = 0;;
        }
      }
    }
  }
}
for (t2=0;t2<=1;t2++) {
  for (t6=0;t6<=7;t6++) {
    for (t7=32*t2;t7<=32*t2+31;t7++) {
      for (t8=0;t8<=191;t8++) {
        for (t9=max(0,ceild(1024*t6-15,15));t9<=min(511,floord(1024*t6+1023,15));t9++) {
          for (t10=max(1024*t6,15*t9);t10<=min(1024*t6+1023,15*t9+15);t10++) {
            lbv=0;
            ubv=2;
#pragma ivdep
#pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              dW[t7][t8][t11] += (I[t9 / 16][t8 / 3][(t8 % 3) + (t9 % 16)][t11 + (-15*t9+t10)] * dO[t9 / 16][t7][t9 % 16][(-15*t9+t10)]);;
            }
          }
        }
      }
    }
  }
}
}
