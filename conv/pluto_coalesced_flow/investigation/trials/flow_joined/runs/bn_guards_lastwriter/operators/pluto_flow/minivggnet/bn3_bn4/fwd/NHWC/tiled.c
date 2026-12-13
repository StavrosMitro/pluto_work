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

void kernel(const float input[restrict N][S][C], float output[restrict N][S][C], float x_norm[restrict N][S][C],
            const float gamma[restrict C], const float beta[restrict C],
            float mean[restrict C], float variance[restrict C],
            float running_mean[restrict C], float running_var[restrict C],
            float sum[restrict C], float sq[restrict C], float inv[restrict C])
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t8=32*t1;t8<=32*t1+31;t8++) {
    sq[t8] = 0.0f;;
  }
  for (t8=32*t1;t8<=32*t1+31;t8++) {
    sum[t8] = 0.0f;;
  }
  for (t7=0;t7<=1023;t7++) {
    for (t13=8*t7;t13<=8*t7+7;t13++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t14=lbv;t14<=ubv;t14++) {
        sum[t14] += input[t13 / 256][t13 % 256][t14];;
      }
    }
  }
  for (t8=32*t1;t8<=32*t1+31;t8++) {
    mean[t8] = (sum[t8] * (1.0f / (32 * 256)));;
  }
  for (t8=32*t1;t8<=32*t1+31;t8++) {
    running_mean[t8] = (((1.0f - 0.1f) * running_mean[t8]) + (0.1f * mean[t8]));;
  }
  for (t7=0;t7<=1023;t7++) {
    for (t8=32*t1;t8<=32*t1+31;t8++) {
      for (t14=8*t7;t14<=8*t7+7;t14++) {
        sq[t8] += ((input[t14 / 256][t14 % 256][t8] - mean[t8]) * (input[t14 / 256][t14 % 256][t8] - mean[t8]));;
      }
    }
  }
  for (t8=32*t1;t8<=32*t1+31;t8++) {
    variance[t8] = (sq[t8] * (1.0f / (32 * 256)));;
  }
  for (t8=32*t1;t8<=32*t1+31;t8++) {
    inv[t8] = (1.0f / sqrtf(variance[t8] + 1.0e-5f));;
  }
  for (t7=0;t7<=1023;t7++) {
    for (t8=32*t1;t8<=32*t1+31;t8++) {
      lbv=8*t7;
      ubv=8*t7+7;
#pragma ivdep
#pragma vector always
      for (t14=lbv;t14<=ubv;t14++) {
        x_norm[t14 / 256][t14 % 256][t8] = ((input[t14 / 256][t14 % 256][t8] - mean[t8]) * inv[t8]);;
      }
    }
  }
  for (t7=0;t7<=1023;t7++) {
    for (t8=32*t1;t8<=32*t1+31;t8++) {
      lbv=8*t7;
      ubv=8*t7+7;
#pragma ivdep
#pragma vector always
      for (t14=lbv;t14<=ubv;t14++) {
        output[t14 / 256][t14 % 256][t8] = ((gamma[t8] * x_norm[t14 / 256][t14 % 256][t8]) + beta[t8]);;
      }
    }
  }
  for (t8=32*t1;t8<=32*t1+31;t8++) {
    running_var[t8] = (((1.0f - 0.1f) * running_var[t8]) + (0.1f * (variance[t8] * (((float) (32 * 256)) / ((32 * 256) - 1)))));;
  }
}
}
