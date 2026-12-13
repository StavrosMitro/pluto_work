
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
static float ref_kernel_d_output[32][32][1024];
static float out_kernel_d_output[32][32][1024];
static float ref_kernel_x_norm[32][32][1024];
static float out_kernel_x_norm[32][32][1024];
static float ref_kernel_gamma[32];
static float out_kernel_gamma[32];
static float ref_kernel_variance[32];
static float out_kernel_variance[32];
static float ref_kernel_dxnorm[32][32][1024];
static float out_kernel_dxnorm[32][32][1024];
static float ref_kernel_d_gamma[32];
static float out_kernel_d_gamma[32];
static float ref_kernel_d_beta[32];
static float out_kernel_d_beta[32];
static float ref_kernel_S1[32];
static float out_kernel_S1[32];
static float ref_kernel_S2[32];
static float out_kernel_S2[32];
static float ref_kernel_d_input[32][32][1024];
static float out_kernel_d_input[32][32][1024];
static float ref_kernel_inv[32];
static float out_kernel_inv[32];
void ref_kernel(const float d_output[restrict 32][32][1024], const float x_norm[restrict 32][32][1024], const float gamma[restrict 32], const float variance[restrict 32], float dxnorm[restrict 32][32][1024], float d_gamma[restrict 32], float d_beta[restrict 32], float S1[restrict 32], float S2[restrict 32], float d_input[restrict 32][32][1024], float inv[restrict 32]);
void out_kernel(const float d_output[restrict 32][32][1024], const float x_norm[restrict 32][32][1024], const float gamma[restrict 32], const float variance[restrict 32], float dxnorm[restrict 32][32][1024], float d_gamma[restrict 32], float d_beta[restrict 32], float S1[restrict 32], float S2[restrict 32], float d_input[restrict 32][32][1024], float inv[restrict 32]);
int main(void) {
    int bad = 0;
    for (int dataset = 0; dataset < 3; ++dataset) {
        fill(ref_kernel_d_output, 1048576, 0, 0, 24707 + 71u * dataset, dataset);
        fill(out_kernel_d_output, 1048576, 0, 0, 24707 + 71u * dataset, dataset);
        fill(ref_kernel_x_norm, 1048576, 0, 0, 49397 + 71u * dataset, dataset);
        fill(out_kernel_x_norm, 1048576, 0, 0, 49397 + 71u * dataset, dataset);
        fill(ref_kernel_gamma, 32, 0, 0, 74087 + 71u * dataset, dataset);
        fill(out_kernel_gamma, 32, 0, 0, 74087 + 71u * dataset, dataset);
        fill(ref_kernel_variance, 32, 0, 1, 98777 + 71u * dataset, dataset);
        fill(out_kernel_variance, 32, 0, 1, 98777 + 71u * dataset, dataset);
        fill(ref_kernel_dxnorm, 1048576, 0, 0, 123467 + 71u * dataset, dataset);
        fill(out_kernel_dxnorm, 1048576, 0, 0, 123467 + 71u * dataset, dataset);
        fill(ref_kernel_d_gamma, 32, 0, 0, 148157 + 71u * dataset, dataset);
        fill(out_kernel_d_gamma, 32, 0, 0, 148157 + 71u * dataset, dataset);
        fill(ref_kernel_d_beta, 32, 0, 0, 172847 + 71u * dataset, dataset);
        fill(out_kernel_d_beta, 32, 0, 0, 172847 + 71u * dataset, dataset);
        fill(ref_kernel_S1, 32, 0, 0, 197537 + 71u * dataset, dataset);
        fill(out_kernel_S1, 32, 0, 0, 197537 + 71u * dataset, dataset);
        fill(ref_kernel_S2, 32, 0, 0, 222227 + 71u * dataset, dataset);
        fill(out_kernel_S2, 32, 0, 0, 222227 + 71u * dataset, dataset);
        fill(ref_kernel_d_input, 1048576, 0, 0, 246917 + 71u * dataset, dataset);
        fill(out_kernel_d_input, 1048576, 0, 0, 246917 + 71u * dataset, dataset);
        fill(ref_kernel_inv, 32, 0, 0, 271607 + 71u * dataset, dataset);
        fill(out_kernel_inv, 32, 0, 0, 271607 + 71u * dataset, dataset);
        ref_kernel(ref_kernel_d_output, ref_kernel_x_norm, ref_kernel_gamma, ref_kernel_variance, ref_kernel_dxnorm, ref_kernel_d_gamma, ref_kernel_d_beta, ref_kernel_S1, ref_kernel_S2, ref_kernel_d_input, ref_kernel_inv);
        out_kernel(out_kernel_d_output, out_kernel_x_norm, out_kernel_gamma, out_kernel_variance, out_kernel_dxnorm, out_kernel_d_gamma, out_kernel_d_beta, out_kernel_S1, out_kernel_S2, out_kernel_d_input, out_kernel_inv);
        if (memcmp(ref_kernel_d_output, out_kernel_d_output, sizeof ref_kernel_d_output) != 0) { printf("FAIL dataset=%d array=kernel_d_output\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_x_norm, out_kernel_x_norm, sizeof ref_kernel_x_norm) != 0) { printf("FAIL dataset=%d array=kernel_x_norm\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_gamma, out_kernel_gamma, sizeof ref_kernel_gamma) != 0) { printf("FAIL dataset=%d array=kernel_gamma\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_variance, out_kernel_variance, sizeof ref_kernel_variance) != 0) { printf("FAIL dataset=%d array=kernel_variance\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_dxnorm, out_kernel_dxnorm, sizeof ref_kernel_dxnorm) != 0) { printf("FAIL dataset=%d array=kernel_dxnorm\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_d_gamma, out_kernel_d_gamma, sizeof ref_kernel_d_gamma) != 0) { printf("FAIL dataset=%d array=kernel_d_gamma\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_d_beta, out_kernel_d_beta, sizeof ref_kernel_d_beta) != 0) { printf("FAIL dataset=%d array=kernel_d_beta\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_S1, out_kernel_S1, sizeof ref_kernel_S1) != 0) { printf("FAIL dataset=%d array=kernel_S1\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_S2, out_kernel_S2, sizeof ref_kernel_S2) != 0) { printf("FAIL dataset=%d array=kernel_S2\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_d_input, out_kernel_d_input, sizeof ref_kernel_d_input) != 0) { printf("FAIL dataset=%d array=kernel_d_input\n", dataset); bad = 1; }
        if (memcmp(ref_kernel_inv, out_kernel_inv, sizeof ref_kernel_inv) != 0) { printf("FAIL dataset=%d array=kernel_inv\n", dataset); bad = 1; }
    }
    if (!bad) puts("PASS bitwise on 3 datasets");
    return bad;
}
