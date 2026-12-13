#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

#define N 32
#define C 64
#define S 256
#define M (N * S)

void kernel(const float d_output[restrict (M*C)], const float x_norm[restrict (M*C)],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict (M*C)], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict (M*C)],
            float inv[restrict C])
{
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    inv[t5] = (1.0f / sqrtf(variance[t5] + 1.0e-5f));;
  }
  for (t4=0;t4<=1023;t4++) {
    for (t5=32*t1;t5<=32*t1+31;t5++) {
      lbv=8*t4;
      ubv=8*t4+7;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        dxnorm[-(63 * (t8 % 256)) + 256 * t5 + 64 * t8] = (d_output[-(63 * (t8 % 256)) + 256 * t5 + 64 * t8] * gamma[t5]);;
      }
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    S2[t5] = 0.0f;;
  }
  for (t4=0;t4<=1023;t4++) {
    for (t7=8*t4;t7<=8*t4+7;t7++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        S2[t8] += (dxnorm[-(63 * (t7 % 256)) + 256 * t8 + 64 * t7] * x_norm[-(63 * (t7 % 256)) + 256 * t8 + 64 * t7]);;
      }
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    S1[t5] = 0.0f;;
  }
  for (t4=0;t4<=1023;t4++) {
    for (t7=8*t4;t7<=8*t4+7;t7++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        S1[t8] += dxnorm[-(63 * (t7 % 256)) + 256 * t8 + 64 * t7];;
      }
    }
  }
  for (t4=0;t4<=1023;t4++) {
    for (t5=32*t1;t5<=32*t1+31;t5++) {
      lbv=8*t4;
      ubv=8*t4+7;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        d_input[-(63 * (t8 % 256)) + 256 * t5 + 64 * t8] = (inv[t5] * (dxnorm[-(63 * (t8 % 256)) + 256 * t5 + 64 * t8] - ((S1[t5] + (x_norm[-(63 * (t8 % 256)) + 256 * t5 + 64 * t8] * S2[t5])) * (1.0f / (32 * 256)))));;
      }
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    d_beta[t5] = 0.0f;;
  }
  for (t4=0;t4<=1023;t4++) {
    for (t7=8*t4;t7<=8*t4+7;t7++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        d_beta[t8] += d_output[-(63 * (t7 % 256)) + 256 * t8 + 64 * t7];;
      }
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    d_gamma[t5] = 0.0f;;
  }
  for (t4=0;t4<=1023;t4++) {
    for (t7=8*t4;t7<=8*t4+7;t7++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        d_gamma[t8] += (x_norm[-(63 * (t7 % 256)) + 256 * t8 + 64 * t7] * d_output[-(63 * (t7 % 256)) + 256 * t8 + 64 * t7]);;
      }
    }
  }
}
}
