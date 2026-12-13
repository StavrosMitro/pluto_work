#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[2048][288];

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=35;t3++) {
    for (t4=8*t3;t4<=8*t3+7;t4++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[64 * t5 - 2047 * (t5 / 32)][t4] = bias[t5 / 32];;
      }
    }
  }
}
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=35;t3++) {
    for (t4=0;t4<=7;t4++) {
      for (t5=8*t4;t5<=8*t4+8;t5++) {
        for (t6=8*t3;t6<=8*t3+7;t6++) {
          for (t7=max(8*t4,t5-1);t7<=min(t5,8*t4+7);t7++) {
            for (t8=8*t5;t8<=min(8*t5+7,8*t7+8);t8++) {
              lbv=32*t2;
              ubv=32*t2+31;
#pragma ivdep
#pragma vector always
              for (t9=lbv;t9<=ubv;t9++) {
                O[64 * t9 - 2047 * (t9 / 32)][t6] += (I[t9 % 32][t7][-(5 * ((-8*t7+t8) % 3)) + t6 + 6 * (-8*t7+t8)] * W[t9 / 32][t7][(-8*t7+t8) / 3][(-8*t7+t8) % 3]);;
              }
            }
          }
        }
      }
    }
  }
}
}
