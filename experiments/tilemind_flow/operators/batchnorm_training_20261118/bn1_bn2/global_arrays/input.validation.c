#include <string.h>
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
#pragma scop
    for (int c = 0; c < 32; c++) {
        sum[c] = 0.0f;
        for (int p = 0; p < 32; p++) {
            for (int i = 0; i < 1024; i++) {
                sum[c] = sum[c] + input[(p * 32 + c) * 1024 + i];
            }
        }
        mean[c] = sum[c] * (1.0f / (32 * 1024));
        sq[c] = 0.0f;
        for (int p = 0; p < 32; p++) {
            for (int i = 0; i < 1024; i++) {
                sq[c] = sq[c] + (input[(p * 32 + c) * 1024 + i] - mean[c]) * (input[(p * 32 + c) * 1024 + i] - mean[c]);
            }
        }
        variance[c] = sq[c] * (1.0f / (32 * 1024));
    }
    for (int c = 0; c < 32; c++) {
        running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
        running_var[c] = (1.0f - 0.1f) * running_var[c]
                       + 0.1f * (variance[c] * ((float)(32 * 1024) / ((float)(32 * 1024) - 1.0f)));
    }
    for (int n = 0; n < 32; n++) {
        for (int cc = 0; cc < 32; cc++) {
            inv[cc] = 1.0f / sqrtf(variance[cc] + 0.00001);
            for (int s = 0; s < 1024; s++) {
                x_norm[(n * 32 + cc) * 1024 + s] =
                    (input[(n * 32 + cc) * 1024 + s] - mean[cc]) * inv[cc];
                output[(n * 32 + cc) * 1024 + s] =
                    bn_gamma[cc] * x_norm[(n * 32 + cc) * 1024 + s] + beta[cc];
            }
        }
    }
#pragma endscop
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
