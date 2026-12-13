#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[1048576];

void fwd_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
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
    for (t4=2*t3;t4<=2*t3+2;t4++) {
      for (t5=max(6*t3,3*t4-1);t5<=min(6*t3+6,3*t4+2);t5++) {
        for (t6=max(max(ceild(4*t5-3,3),8*t3),4*t4-1);t6<=min(floord(4*t5+3,3),8*t3+7);t6++) {
          for (t7=max(max(8*t4,2*t6),4*t5-t6-1);t7<=min(min(8*t4+7,2*t6+2),4*t5-t6+3);t7++) {
            for (t8=max(8*t5,2*t6+2*t7);t8<=min(8*t5+7,2*t6+2*t7+2);t8++) {
              lbv=32*t2;
              ubv=32*t2+31;
#pragma ivdep
#pragma vector always
              for (t9=lbv;t9<=ubv;t9++) {
                O[t9] += (I[t9 / 32768][t6][(-2*t6+t7) + t9 / 32 - 32 * (t9 / 1024)][(t9 % 32) + (-2*t6-2*t7+t8)] * W[t9 / 1024 - 32 * (t9 / 32768)][t6][(-2*t6+t7)][(-2*t6-2*t7+t8)]);;
              }
            }
          }
        }
      }
    }
  }
}
}
