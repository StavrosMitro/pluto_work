#include <string.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
#include <stddef.h>
/* NCHW, batch32, FP32 accumulation; supplied two-pass variance algorithm.
 * EPSILON preserves the original unsuffixed 0.00001 constant. */
/* GLOBAL_ARRAY_PROBE */
float input[1048576];
float output[1048576];
float x_norm[1048576];
float bn_gamma[32];
float beta[32];
float mean[32];
float variance[32];
float running_mean[32];
float running_var[32];
float sum[32];
float sq[32];
float inv[32];
void generated(void) {
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=2;t2++) {
  if (t2 == 0) {
    for (t3=0;t3<=31;t3++) {
      sq[t3] = 0.0f;;
      sum[t3] = 0.0f;;
      for (t4=0;t4<=31;t4++) {
        for (t6=0;t6<=1023;t6++) {
          sum[t3] = (sum[t3] + input[1024 * t3 + 32768 * t4 + t6]);;
        }
      }
      for (t6=0;t6<=1023;t6++) {
        sq[t3] = (sq[t3] + ((input[1024 * t3 + 32768 * 0 + t6] - mean[t3]) * (input[1024 * t3 + 32768 * 0 + t6] - mean[t3])));;
      }
    }
  }
  if (t2 == 1) {
    for (t3=0;t3<=31;t3++) {
      for (t4=32;t4<=62;t4++) {
        for (t6=0;t6<=1023;t6++) {
          sq[t3] = (sq[t3] + ((input[1024 * t3 + 32768 * (t4-31) + t6] - mean[t3]) * (input[1024 * t3 + 32768 * (t4-31) + t6] - mean[t3])));;
        }
      }
      for (t4=62;t4<=63;t4++) {
        inv[t3] = (1.0f / sqrtf(variance[t3] + 0.00001));;
        lbv=0;
        ubv=1023;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          x_norm[32768 * (t4-62) + 1024 * t3 + t6] = ((input[32768 * (t4-62) + 1024 * t3 + t6] - mean[t3]) * inv[t3]);;
          output[32768 * (t4-62) + 1024 * t3 + t6] = ((bn_gamma[t3] * x_norm[32768 * (t4-62) + 1024 * t3 + t6]) + beta[t3]);;
        }
      }
    }
  }
  if (t2 == 2) {
    for (t3=0;t3<=31;t3++) {
      for (t4=64;t4<=93;t4++) {
        inv[t3] = (1.0f / sqrtf(variance[t3] + 0.00001));;
        lbv=0;
        ubv=1023;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          x_norm[32768 * (t4-62) + 1024 * t3 + t6] = ((input[32768 * (t4-62) + 1024 * t3 + t6] - mean[t3]) * inv[t3]);;
          output[32768 * (t4-62) + 1024 * t3 + t6] = ((bn_gamma[t3] * x_norm[32768 * (t4-62) + 1024 * t3 + t6]) + beta[t3]);;
        }
      }
    }
  }
}
for (t3=0;t3<=31;t3++) {
  mean[t3] = (sum[t3] * (1.0f / (32 * 1024)));;
  running_mean[t3] = (((1.0f - 0.1f) * running_mean[t3]) + (0.1f * mean[t3]));;
}
for (t3=0;t3<=31;t3++) {
  variance[t3] = (sq[t3] * (1.0f / (32 * 1024)));;
  running_var[t3] = (((1.0f - 0.1f) * running_var[t3]) + (0.1f * (variance[t3] * (((float) (32 * 1024)) / (((float) (32 * 1024)) - 1.0f)))));;
}
}

void kernel(float *a0,float *a1,float *a2,float *a3,float *a4,float *a5,float *a6,float *a7,float *a8,float *a9,float *a10,float *a11) {
memcpy(input,a0,sizeof(input));
memcpy(output,a1,sizeof(output));
memcpy(x_norm,a2,sizeof(x_norm));
memcpy(bn_gamma,a3,sizeof(bn_gamma));
memcpy(beta,a4,sizeof(beta));
memcpy(mean,a5,sizeof(mean));
memcpy(variance,a6,sizeof(variance));
memcpy(running_mean,a7,sizeof(running_mean));
memcpy(running_var,a8,sizeof(running_var));
memcpy(sum,a9,sizeof(sum));
memcpy(sq,a10,sizeof(sq));
memcpy(inv,a11,sizeof(inv));
generated();
memcpy(a0,input,sizeof(input));
memcpy(a1,output,sizeof(output));
memcpy(a2,x_norm,sizeof(x_norm));
memcpy(a3,bn_gamma,sizeof(bn_gamma));
memcpy(a4,beta,sizeof(beta));
memcpy(a5,mean,sizeof(mean));
memcpy(a6,variance,sizeof(variance));
memcpy(a7,running_mean,sizeof(running_mean));
memcpy(a8,running_var,sizeof(running_var));
memcpy(a9,sum,sizeof(sum));
memcpy(a10,sq,sizeof(sq));
memcpy(a11,inv,sizeof(inv));
}
