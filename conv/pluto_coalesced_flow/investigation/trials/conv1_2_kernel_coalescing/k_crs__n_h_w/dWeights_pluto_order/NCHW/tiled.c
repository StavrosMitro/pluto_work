#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][288];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t4=0;t4<=31;t4++) {
  lbv=0;
  ubv=287;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    dW[t4][t5] = 0;;
  }
}
for (t4=0;t4<=1;t4++) {
  for (t5=ceild(62*t4-2,3);t5<=floord(62*t4+62,3);t5++) {
    for (t6=max(max(ceild(1984*t4-2,3),ceild(62*t4+93*t5-2,3)),32*t5-2);t6<=min(floord(1984*t4+1984,3),32*t5+31);t6++) {
      for (t7=0;t7<=31;t7++) {
        for (t8=max(max(max(ceild(24*t5-31,31),ceild(-744*t5+24*t6-744,31)),ceild(3*t6-124,124)),16*t4);t8<=min(min(floord(-744*t5+24*t6+23,31),floord(3*t6+2,124)),16*t4+15);t8++) {
          for (t9=max(max(ceild(24*t6-31*t8-31,31),24*t5),31*t8);t9<=min(min(floord(24*t6-31*t8+23,31),24*t5+23),31*t8+31);t9++) {
            for (t10=max(24*t6,31*t8+31*t9);t10<=min(24*t6+23,31*t8+31*t9+31);t10++) {
              lbv=0;
              ubv=287;
#pragma ivdep
#pragma vector always
              for (t11=lbv;t11<=ubv;t11++) {
                dW[t7][t11] += (I[t8][t11 / 9][(-31*t8+t9) + t11 / 3 - 3 * (t11 / 9)][(t11 % 3) + (-31*t8-31*t9+t10)] * dO[t8][t7][(-31*t8+t9)][(-31*t8-31*t9+t10)]);;
              }
            }
          }
        }
      }
    }
  }
}
}
