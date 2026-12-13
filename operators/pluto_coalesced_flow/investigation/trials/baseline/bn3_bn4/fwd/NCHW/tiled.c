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

void kernel(const float input[restrict N][C][S], float output[restrict N][C][S], float x_norm[restrict N][C][S],
            const float gamma[restrict C], const float beta[restrict C],
            float mean[restrict C], float variance[restrict C],
            float running_mean[restrict C], float running_var[restrict C],
            float sum[restrict C], float sq[restrict C], float inv[restrict C])
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=11;t2++) {
    if (t2 == 0) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        sq[t5] = 0.0f;;
        sum[t5] = 0.0f;;
        sum[t5] += input[0][t5][0];;
      }
      for (t4=1;t4<=255;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sum[t5] += input[0][t5][t4];;
        }
      }
    }
    for (t3=max(1,8*t2);t3<=min(30,8*t2+7);t3++) {
      for (t4=0;t4<=255;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sum[t5] += input[t3][t5][t4];;
        }
      }
    }
    for (t3=max(32,8*t2);t3<=min(61,8*t2+7);t3++) {
      for (t4=255;t4<=510;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((input[(t3-31)][t5][(t4-255)] - mean[t5]) * (input[(t3-31)][t5][(t4-255)] - mean[t5]));;
        }
      }
    }
    if (t2 == 3) {
      for (t4=0;t4<=254;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sum[t5] += input[31][t5][t4];;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        sum[t5] += input[31][t5][255];;
        mean[t5] = (sum[t5] * (1.0f / (32 * 256)));;
        running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * mean[t5]));;
        sq[t5] += ((input[0][t5][0] - mean[t5]) * (input[0][t5][0] - mean[t5]));;
      }
      for (t4=256;t4<=510;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((input[0][t5][(t4-255)] - mean[t5]) * (input[0][t5][(t4-255)] - mean[t5]));;
        }
      }
    }
    if (t2 == 7) {
      for (t4=255;t4<=509;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((input[31][t5][(t4-255)] - mean[t5]) * (input[31][t5][(t4-255)] - mean[t5]));;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        sq[t5] += ((input[31][t5][255] - mean[t5]) * (input[31][t5][255] - mean[t5]));;
        variance[t5] = (sq[t5] * (1.0f / (32 * 256)));;
        inv[t5] = (1.0f / sqrtf(variance[t5] + 1.0e-5f));;
        x_norm[0][t5][0] = ((input[0][t5][0] - mean[t5]) * inv[t5]);;
        output[0][t5][0] = ((gamma[t5] * x_norm[0][t5][0]) + beta[t5]);;
        running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) + (0.1f * (variance[t5] * (((float) (32 * 256)) / ((32 * 256) - 1)))));;
      }
      for (t4=511;t4<=765;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          x_norm[0][t5][(t4-510)] = ((input[0][t5][(t4-510)] - mean[t5]) * inv[t5]);;
          output[0][t5][(t4-510)] = ((gamma[t5] * x_norm[0][t5][(t4-510)]) + beta[t5]);;
        }
      }
    }
    for (t3=max(63,8*t2);t3<=min(93,8*t2+7);t3++) {
      for (t4=510;t4<=765;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          x_norm[(t3-62)][t5][(t4-510)] = ((input[(t3-62)][t5][(t4-510)] - mean[t5]) * inv[t5]);;
          output[(t3-62)][t5][(t4-510)] = ((gamma[t5] * x_norm[(t3-62)][t5][(t4-510)]) + beta[t5]);;
        }
      }
    }
  }
}
}
