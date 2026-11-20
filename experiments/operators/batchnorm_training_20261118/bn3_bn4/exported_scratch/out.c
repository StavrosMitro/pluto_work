#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
#include <stddef.h>
/* NCHW, batch32, FP32 accumulation; supplied two-pass variance algorithm.
 * EPSILON preserves the original unsuffixed 0.00001 constant. */
void kernel(const float input[restrict 524288], float output[restrict 524288],
            float x_norm[restrict 524288], const float gamma[restrict 64],
            const float beta[restrict 64], float mean[restrict 64],
            float variance[restrict 64], float running_mean[restrict 64],
            float running_var[restrict 64], float sum[restrict 64], float sq[restrict 64], float inv[restrict 64]) {
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    if (t2 == 0) {
      for (t3=32*t1;t3<=32*t1+31;t3++) {
        sq[t3] = 0.0f;;
        for (t6=0;t6<=255;t6++) {
          sq[t3] += (diff * diff);;
        }
        sum[t3] = 0.0f;;
        for (t6=0;t6<=255;t6++) {
          sum[t3] += input[256 * t3 + 16384 * 0 + t6];;
        }
        for (t4=1;t4<=30;t4++) {
          for (t6=0;t6<=255;t6++) {
            sq[t3] += (diff * diff);;
          }
          for (t6=0;t6<=255;t6++) {
            sum[t3] += input[256 * t3 + 16384 * t4 + t6];;
          }
        }
        for (t6=0;t6<=255;t6++) {
          sq[t3] += (diff * diff);;
        }
        inv[t3] = (1.0f / sqrtf(variance[t3] + 0.00001));;
        for (t6=0;t6<=255;t6++) {
          sum[t3] += input[256 * t3 + 16384 * 31 + t6];;
        }
        lbv=0;
        ubv=255;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          x_norm[16384 * 0 + 256 * t3 + t6] = ((input[16384 * 0 + 256 * t3 + t6] - mean[t3]) * inv[t3]);;
          output[16384 * 0 + 256 * t3 + t6] = ((gamma[t3] * x_norm[16384 * 0 + 256 * t3 + t6]) + beta[t3]);;
        }
      }
    }
    if (t2 == 1) {
      for (t3=32*t1;t3<=32*t1+31;t3++) {
        for (t4=32;t4<=62;t4++) {
          inv[t3] = (1.0f / sqrtf(variance[t3] + 0.00001));;
          lbv=0;
          ubv=255;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            x_norm[16384 * (t4-31) + 256 * t3 + t6] = ((input[16384 * (t4-31) + 256 * t3 + t6] - mean[t3]) * inv[t3]);;
            output[16384 * (t4-31) + 256 * t3 + t6] = ((gamma[t3] * x_norm[16384 * (t4-31) + 256 * t3 + t6]) + beta[t3]);;
          }
        }
      }
    }
  }
  for (t3=32*t1;t3<=32*t1+31;t3++) {
    variance[t3] = (sq[t3] * factor);;
    running_var[t3] = (((1.0f - 0.1f) * running_var[t3]) + (0.1f * (variance[t3] * (((float) (32 * 256)) / (((float) (32 * 256)) - 1.0f)))));;
    sum[t3] *= factor;;
    mean[t3] = sum[t3];;
    running_mean[t3] = (((1.0f - 0.1f) * running_mean[t3]) + (0.1f * mean[t3]));;
  }
}
}
