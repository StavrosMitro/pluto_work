#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32768][32];
float R[32768][32];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=1023;t1++) {
  for (t5=32*t1;t5<=32*t1+31;t5++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t8=lbv;t8<=ubv;t8++) {
      O[t5][t8] = bias[t8];;
      O[t5][t8] += (I[t5 / 1024][0 + t5 / 32 - 32 * (t5 / 1024)][(t5 % 32) + 0 / 32][0 % 32] * W[0][0 / 32][0 % 32][t8]);;
    }
    for (t7=1;t7<=95;t7++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t8] += (I[t5 / 1024][0 + t5 / 32 - 32 * (t5 / 1024)][(t5 % 32) + t7 / 32][t7 % 32] * W[0][t7 / 32][t7 % 32][t8]);;
      }
    }
    for (t7=95;t7<=190;t7++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t8] += (I[t5 / 1024][1 + t5 / 32 - 32 * (t5 / 1024)][(t5 % 32) + (t7-95) / 32][(t7-95) % 32] * W[1][(t7-95) / 32][(t7-95) % 32][t8]);;
      }
    }
    for (t7=190;t7<=284;t7++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t5][t8] += (I[t5 / 1024][2 + t5 / 32 - 32 * (t5 / 1024)][(t5 % 32) + (t7-190) / 32][(t7-190) % 32] * W[2][(t7-190) / 32][(t7-190) % 32][t8]);;
      }
    }
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t8=lbv;t8<=ubv;t8++) {
      O[t5][t8] += (I[t5 / 1024][2 + t5 / 32 - 32 * (t5 / 1024)][(t5 % 32) + 95 / 32][95 % 32] * W[2][95 / 32][95 % 32][t8]);;
      R[t5][t8] = ((O[t5][t8] > 0.0f) ? O[t5][t8] : 0.0f);;
    }
  }
}
}
