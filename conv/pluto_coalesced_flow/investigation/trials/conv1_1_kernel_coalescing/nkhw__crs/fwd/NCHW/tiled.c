#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][3][34][34];
float W[32][3][3][3];
float bias[32];
float O[1048576];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=32767;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    O[t3] = bias[t3 / 1024 - 32 * (t3 / 32768)];;
  }
}
for (t2=0;t2<=32767;t2++) {
  for (t3=0;t3<=3;t3++) {
    for (t4=8*t3;t4<=min(26,8*t3+7);t4++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[t5] += (I[t5 / 32768][t4 / 9][t5 / 32 - 32 * (t5 / 1024) + t4 / 3 - 3 * (t4 / 9)][(t5 % 32) + (t4 % 3)] * W[t5 / 1024 - 32 * (t5 / 32768)][t4 / 9][t4 / 3 - 3 * (t4 / 9)][t4 % 3]);;
      }
    }
  }
}
}
