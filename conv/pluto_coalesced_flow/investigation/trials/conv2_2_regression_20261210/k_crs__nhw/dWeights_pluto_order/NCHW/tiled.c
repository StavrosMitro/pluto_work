#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[64][576];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t4=32*t2;t4<=32*t2+31;t4++) {
      lbv=512*t3;
      ubv=min(575,512*t3+511);
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        dW[t4][t5] = 0;;
      }
    }
  }
}
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=1;t3++) {
    for (t4=0;t4<=1023;t4++) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t6=8*t4;t6<=8*t4+7;t6++) {
          lbv=512*t3;
          ubv=min(575,512*t3+511);
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            dW[t5][t7] += (I[t6 / 256][t7 / 9][t7 / 3 - 3 * (t7 / 9) + t6 / 16 - 16 * (t6 / 256)][(t7 % 3) + (t6 % 16)] * dO[t6 / 256][t5][t6 / 16 - 16 * (t6 / 256)][t6 % 16]);;
          }
        }
      }
    }
  }
}
}
