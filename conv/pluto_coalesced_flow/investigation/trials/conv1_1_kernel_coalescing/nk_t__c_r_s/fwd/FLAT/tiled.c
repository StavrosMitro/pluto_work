#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][3][1158];
float W[32][3][3][3];
float bias[32];
float O[1024][1088];

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=2;t3++) {
    for (t4=32*t2;t4<=32*t2+31;t4++) {
      lbv=512*t3;
      ubv=min(1087,512*t3+511);
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[t4][t5] = bias[t4 % 32];;
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=2;t3++) {
    for (t6=0;t6<=2;t6++) {
      for (t7=32*t2;t7<=32*t2+31;t7++) {
        for (t8=max(0,ceild(4*t6-3,3));t8<=min(2,floord(4*t6+3,3));t8++) {
          for (t9=max(2*t8,4*t6-t8-1);t9<=min(2*t8+2,4*t6-t8+3);t9++) {
            for (t10=max(8*t6,2*t8+2*t9);t10<=min(8*t6+7,2*t8+2*t9+2);t10++) {
              lbv=512*t3;
              ubv=min(1087,512*t3+511);
#pragma ivdep
#pragma vector always
              for (t11=lbv;t11<=ubv;t11++) {
                O[t7][t11] += (I[t7 / 32][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[t7 % 32][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
              }
            }
          }
        }
      }
    }
  }
}
}
