#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][32][9];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=31;t6++) {
    lbv=0;
    ubv=8;
#pragma ivdep
#pragma vector always
    for (t7=lbv;t7<=ubv;t7++) {
      dW[t5][t6][t7] = 0;;
    }
  }
}
for (t3=0;t3<=3;t3++) {
  for (t5=0;t5<=1;t5++) {
    for (t6=ceild(62*t5-2,3);t6<=floord(62*t5+62,3);t6++) {
      for (t7=max(max(ceild(1984*t5-2,3),ceild(62*t5+93*t6-2,3)),32*t6-2);t7<=min(floord(1984*t5+1984,3),32*t6+31);t7++) {
        for (t8=0;t8<=31;t8++) {
          for (t9=8*t3;t9<=8*t3+7;t9++) {
            for (t10=max(max(max(ceild(24*t6-31,31),ceild(-744*t6+24*t7-744,31)),ceild(3*t7-124,124)),16*t5);t10<=min(min(floord(-744*t6+24*t7+23,31),floord(3*t7+2,124)),16*t5+15);t10++) {
              for (t11=max(max(ceild(24*t7-31*t10-31,31),31*t10),24*t6);t11<=min(min(floord(24*t7-31*t10+23,31),31*t10+31),24*t6+23);t11++) {
                for (t12=max(24*t7,31*t10+31*t11);t12<=min(24*t7+23,31*t10+31*t11+31);t12++) {
                  lbv=0;
                  ubv=8;
#pragma ivdep
#pragma vector always
                  for (t13=lbv;t13<=ubv;t13++) {
                    dW[t8][t9][t13] += (I[t10][t9][(-31*t10+t11) + t13 / 3][(t13 % 3) + (-31*t10-31*t11+t12)] * dO[t10][t8][(-31*t10+t11)][(-31*t10-31*t11+t12)]);;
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
