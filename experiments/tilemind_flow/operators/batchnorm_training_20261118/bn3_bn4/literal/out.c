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
            float running_var[restrict 64]) {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t3=0;t3<=7;t3++) {
    if (t3 == 0) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        variance[t4] = (var * factor);;
        mean[t4] = avg;;
        running_var[t4] = (((1.0f - 0.1f) * running_var[t4]) + (0.1f * (variance[t4] * (((float) (32 * 256)) / (((float) (32 * 256)) - 1.0f)))));;
        x_norm[16384 * 0 + 256 * t4 + 0] = ((input[16384 * 0 + 256 * t4 + 0] - mean[t4]) * inv_std);;
        output[16384 * 0 + 256 * t4 + 0] = ((gamma[t4] * x_norm[16384 * 0 + 256 * t4 + 0]) + beta[t4]);;
        running_mean[t4] = (((1.0f - 0.1f) * running_mean[t4]) + (0.1f * mean[t4]));;
        lbv=1;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          x_norm[16384 * 0 + 256 * t4 + t6] = ((input[16384 * 0 + 256 * t4 + t6] - mean[t4]) * inv_std);;
          output[16384 * 0 + 256 * t4 + t6] = ((gamma[t4] * x_norm[16384 * 0 + 256 * t4 + t6]) + beta[t4]);;
        }
        for (t5=1;t5<=31;t5++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            x_norm[16384 * t5 + 256 * t4 + t6] = ((input[16384 * t5 + 256 * t4 + t6] - mean[t4]) * inv_std);;
            output[16384 * t5 + 256 * t4 + t6] = ((gamma[t4] * x_norm[16384 * t5 + 256 * t4 + t6]) + beta[t4]);;
          }
        }
      }
    }
    if (t3 >= 1) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        for (t5=0;t5<=31;t5++) {
          lbv=32*t3;
          ubv=32*t3+31;
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            x_norm[16384 * t5 + 256 * t4 + t6] = ((input[16384 * t5 + 256 * t4 + t6] - mean[t4]) * inv_std);;
            output[16384 * t5 + 256 * t4 + t6] = ((gamma[t4] * x_norm[16384 * t5 + 256 * t4 + t6]) + beta[t4]);;
          }
        }
      }
    }
  }
}
}
