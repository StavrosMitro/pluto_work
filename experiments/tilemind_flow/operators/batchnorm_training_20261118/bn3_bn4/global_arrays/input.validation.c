#include <string.h>
#include <math.h>
#include <stddef.h>
/* NCHW, batch32, FP32 accumulation; supplied two-pass variance algorithm.
 * EPSILON preserves the original unsuffixed 0.00001 constant. */
/* GLOBAL_ARRAY_PROBE */
float input[524288];
float output[524288];
float x_norm[524288];
float bn_gamma[64];
float beta[64];
float mean[64];
float variance[64];
float running_mean[64];
float running_var[64];
float sum[64];
float sq[64];
float inv[64];
void generated(void) {
#pragma scop
    for (int c = 0; c < 64; c++) {
        sum[c] = 0.0f;
        for (int p = 0; p < 32; p++) {
            for (int i = 0; i < 256; i++) {
                sum[c] = sum[c] + input[(p * 64 + c) * 256 + i];
            }
        }
        mean[c] = sum[c] * (1.0f / (32 * 256));
        sq[c] = 0.0f;
        for (int p = 0; p < 32; p++) {
            for (int i = 0; i < 256; i++) {
                sq[c] = sq[c] + (input[(p * 64 + c) * 256 + i] - mean[c]) * (input[(p * 64 + c) * 256 + i] - mean[c]);
            }
        }
        variance[c] = sq[c] * (1.0f / (32 * 256));
    }
    for (int c = 0; c < 64; c++) {
        running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
        running_var[c] = (1.0f - 0.1f) * running_var[c]
                       + 0.1f * (variance[c] * ((float)(32 * 256) / ((float)(32 * 256) - 1.0f)));
    }
    for (int n = 0; n < 32; n++) {
        for (int cc = 0; cc < 64; cc++) {
            inv[cc] = 1.0f / sqrtf(variance[cc] + 0.00001);
            for (int s = 0; s < 256; s++) {
                x_norm[(n * 64 + cc) * 256 + s] =
                    (input[(n * 64 + cc) * 256 + s] - mean[cc]) * inv[cc];
                output[(n * 64 + cc) * 256 + s] =
                    bn_gamma[cc] * x_norm[(n * 64 + cc) * 256 + s] + beta[cc];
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
