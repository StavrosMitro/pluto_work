#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][1158];
float W[32][32][3][3];
float bias[32];
float O[1024][1088];

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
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
    for (t4=0;t4<=11;t4++) {
      for (t5=2*t4;t5<=2*t4+2;t5++) {
        for (t6=32*t2;t6<=32*t2+31;t6++) {
          for (t7=max(8*t4,4*t5-1);t7<=min(8*t4+7,4*t5+3);t7++) {
            for (t8=max(8*t5,2*t7);t8<=min(8*t5+7,2*t7+2);t8++) {
              lbv=512*t3;
              ubv=min(1087,512*t3+511);
#pragma ivdep
#pragma vector always
              for (t9=lbv;t9<=ubv;t9++) {
                O[t6][t9] += (I[t6 / 32][t7 / 3][34 * (t7 % 3) + t9 + (-2*t7+t8)] * W[t6 % 32][t7 / 3][t7 % 3][(-2*t7+t8)]);;
              }
            }
          }
        }
      }
    }
  }
}
}
