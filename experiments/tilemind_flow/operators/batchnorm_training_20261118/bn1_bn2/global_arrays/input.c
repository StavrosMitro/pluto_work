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
void kernel(void) {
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
