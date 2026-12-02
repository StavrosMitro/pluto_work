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
void kernel(void) {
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
