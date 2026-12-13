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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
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
    for (t4=0;t4<=1;t4++) {
      for (t5=10*t4;t5<=10*t4+10;t5++) {
        for (t6=max(160*t4,16*t5-1);t6<=min(160*t4+160,16*t5+15);t6++) {
          for (t7=32*t2;t7<=32*t2+31;t7++) {
            for (t8=max(ceild(t6-10,10),16*t4);t8<=min(floord(t6,10),16*t4+15);t8++) {
              for (t9=max(max(ceild(8*t6-5*t8-5,5),24*t5),15*t8);t9<=min(min(floord(8*t6-5*t8+7,5),24*t5+23),15*t8+15);t9++) {
                for (t10=max(24*t6,15*t8+15*t9);t10<=min(24*t6+23,15*t8+15*t9+15);t10++) {
                  lbv=512*t3;
                  ubv=min(575,512*t3+511);
#pragma ivdep
#pragma vector always
                  for (t11=lbv;t11<=ubv;t11++) {
                    dW[t7][t11] += (I[t8][t11 / 9][(-15*t8+t9) + t11 / 3 - 3 * (t11 / 9)][(t11 % 3) + (-15*t8-15*t9+t10)] * dO[t8][t7][(-15*t8+t9)][(-15*t8-15*t9+t10)]);;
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
