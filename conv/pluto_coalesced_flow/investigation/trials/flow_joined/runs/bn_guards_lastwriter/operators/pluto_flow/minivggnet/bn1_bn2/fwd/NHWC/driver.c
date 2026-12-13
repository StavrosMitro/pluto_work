
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
static void fill(void *buffer, size_t count, int integral, int positive, uint32_t seed, int dataset) {
    for (size_t i = 0; i < count; ++i) {
        seed = 1664525u * seed + 1013904223u;
        if (integral) {
            ((int *)buffer)[i] = (seed >> 30) & 3;
        } else {
            float value = ((int)(seed >> 8) - 8388608) * 0x1p-24f;
            if (dataset == 1 && (i & 1)) value *= 64.0f;
            if (dataset == 2) value = ((int)(seed >> 28) % 4 - 2) * 0.125f;
            if (positive && value < 0.0f) value = -value;
            ((float *)buffer)[i] = value;
        }
    }
}
static float ref_kernel_input[32][1024][32];
static float out_kernel_input[32][1024][32];
static float ref_kernel_output[32][1024][32];
static float out_kernel_output[32][1024][32];
static float ref_kernel_x_norm[32][1024][32];
static float out_kernel_x_norm[32][1024][32];
static float ref_kernel_gamma[32];
static float out_kernel_gamma[32];
static float ref_kernel_beta[32];
static float out_kernel_beta[32];
static float ref_kernel_mean[32];
static float out_kernel_mean[32];
static float ref_kernel_variance[32];
static float out_kernel_variance[32];
static float ref_kernel_running_mean[32];
static float out_kernel_running_mean[32];
static float ref_kernel_running_var[32];
static float out_kernel_running_var[32];
static float ref_kernel_sum[32];
static float out_kernel_sum[32];
static float ref_kernel_sq[32];
static float out_kernel_sq[32];
static float ref_kernel_inv[32];
static float out_kernel_inv[32];
void ref_kernel(const float input[restrict 32][1024][32], float output[restrict 32][1024][32], float x_norm[restrict 32][1024][32], const float gamma[restrict 32], const float beta[restrict 32], float mean[restrict 32], float variance[restrict 32], float running_mean[restrict 32], float running_var[restrict 32], float sum[restrict 32], float sq[restrict 32], float inv[restrict 32]);
void out_kernel(const float input[restrict 32][1024][32], float output[restrict 32][1024][32], float x_norm[restrict 32][1024][32], const float gamma[restrict 32], const float beta[restrict 32], float mean[restrict 32], float variance[restrict 32], float running_mean[restrict 32], float running_var[restrict 32], float sum[restrict 32], float sq[restrict 32], float inv[restrict 32]);
int main(void) {
    int bad = 0;
    for (int dataset = 0; dataset < 3; ++dataset) {
        fill(ref_kernel_input, 1048576, 0, 0, 24707 + 71u * dataset, dataset);
        fill(out_kernel_input, 1048576, 0, 0, 24707 + 71u * dataset, dataset);
        fill(ref_kernel_output, 1048576, 0, 0, 49397 + 71u * dataset, dataset);
        fill(out_kernel_output, 1048576, 0, 0, 49397 + 71u * dataset, dataset);
        fill(ref_kernel_x_norm, 1048576, 0, 0, 74087 + 71u * dataset, dataset);
        fill(out_kernel_x_norm, 1048576, 0, 0, 74087 + 71u * dataset, dataset);
        fill(ref_kernel_gamma, 32, 0, 0, 98777 + 71u * dataset, dataset);
        fill(out_kernel_gamma, 32, 0, 0, 98777 + 71u * dataset, dataset);
        fill(ref_kernel_beta, 32, 0, 0, 123467 + 71u * dataset, dataset);
        fill(out_kernel_beta, 32, 0, 0, 123467 + 71u * dataset, dataset);
        fill(ref_kernel_mean, 32, 0, 0, 148157 + 71u * dataset, dataset);
        fill(out_kernel_mean, 32, 0, 0, 148157 + 71u * dataset, dataset);
        fill(ref_kernel_variance, 32, 0, 1, 172847 + 71u * dataset, dataset);
        fill(out_kernel_variance, 32, 0, 1, 172847 + 71u * dataset, dataset);
        fill(ref_kernel_running_mean, 32, 0, 0, 197537 + 71u * dataset, dataset);
        fill(out_kernel_running_mean, 32, 0, 0, 197537 + 71u * dataset, dataset);
        fill(ref_kernel_running_var, 32, 0, 0, 222227 + 71u * dataset, dataset);
        fill(out_kernel_running_var, 32, 0, 0, 222227 + 71u * dataset, dataset);
        fill(ref_kernel_sum, 32, 0, 0, 246917 + 71u * dataset, dataset);
        fill(out_kernel_sum, 32, 0, 0, 246917 + 71u * dataset, dataset);
        fill(ref_kernel_sq, 32, 0, 0, 271607 + 71u * dataset, dataset);
        fill(out_kernel_sq, 32, 0, 0, 271607 + 71u * dataset, dataset);
        fill(ref_kernel_inv, 32, 0, 0, 296297 + 71u * dataset, dataset);
        fill(out_kernel_inv, 32, 0, 0, 296297 + 71u * dataset, dataset);
        ref_kernel(ref_kernel_input, ref_kernel_output, ref_kernel_x_norm, ref_kernel_gamma, ref_kernel_beta, ref_kernel_mean, ref_kernel_variance, ref_kernel_running_mean, ref_kernel_running_var, ref_kernel_sum, ref_kernel_sq, ref_kernel_inv);
        out_kernel(out_kernel_input, out_kernel_output, out_kernel_x_norm, out_kernel_gamma, out_kernel_beta, out_kernel_mean, out_kernel_variance, out_kernel_running_mean, out_kernel_running_var, out_kernel_sum, out_kernel_sq, out_kernel_inv);
        if (memcmp(ref_kernel_input, out_kernel_input, sizeof ref_kernel_input) != 0) { printf("FAIL dataset=%d array=kernel_input\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_output, out_kernel_output, sizeof ref_kernel_output) != 0) { printf("FAIL dataset=%d array=kernel_output\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_x_norm, out_kernel_x_norm, sizeof ref_kernel_x_norm) != 0) { printf("FAIL dataset=%d array=kernel_x_norm\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_gamma, out_kernel_gamma, sizeof ref_kernel_gamma) != 0) { printf("FAIL dataset=%d array=kernel_gamma\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_beta, out_kernel_beta, sizeof ref_kernel_beta) != 0) { printf("FAIL dataset=%d array=kernel_beta\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_mean, out_kernel_mean, sizeof ref_kernel_mean) != 0) { printf("FAIL dataset=%d array=kernel_mean\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_variance, out_kernel_variance, sizeof ref_kernel_variance) != 0) { printf("FAIL dataset=%d array=kernel_variance\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_running_mean, out_kernel_running_mean, sizeof ref_kernel_running_mean) != 0) { printf("FAIL dataset=%d array=kernel_running_mean\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_running_var, out_kernel_running_var, sizeof ref_kernel_running_var) != 0) { printf("FAIL dataset=%d array=kernel_running_var\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_sum, out_kernel_sum, sizeof ref_kernel_sum) != 0) { printf("FAIL dataset=%d array=kernel_sum\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_sq, out_kernel_sq, sizeof ref_kernel_sq) != 0) { printf("FAIL dataset=%d array=kernel_sq\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_inv, out_kernel_inv, sizeof ref_kernel_inv) != 0) { printf("FAIL dataset=%d array=kernel_inv\n", dataset); bad = 1; }
    }
    if (!bad) puts("PASS bitwise on 3 datasets");
    return bad;
}
