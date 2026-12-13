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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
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
  for (t5=0;t5<=3;t5++) {
    for (t6=32*t2;t6<=32*t2+31;t6++) {
      for (t7=0;t7<=191;t7++) {
        for (t8=2048*t5;t8<=2048*t5+2047;t8++) {
          lbv=0;
          ubv=2;
#pragma ivdep
#pragma vector always
          for (t9=lbv;t9<=ubv;t9++) {
            dW[t6][t7][t9] += (I[t8 / 256][t7 / 3][(t7 % 3) + t8 / 16 - 16 * (t8 / 256)][(t8 % 16) + t9] * dO[t8 / 256][t6][t8 / 16 - 16 * (t8 / 256)][t8 % 16]);;
          }
        }
      }
    }
  }
}
}
