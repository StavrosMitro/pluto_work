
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
extern float ref_I[32][18][18][64];
extern float out_I[32][18][18][64];
extern float ref_W[3][3][64][64];
extern float out_W[3][3][64][64];
extern float ref_bias[64];
extern float out_bias[64];
extern float ref_bn_gamma[64];
extern float out_bn_gamma[64];
extern float ref_bn_beta[64];
extern float out_bn_beta[64];
extern float ref_O[512][16][64];
extern float out_O[512][16][64];
extern float ref_R[8192][64];
extern float out_R[512][16][64];
extern float ref_Y[8192][64];
extern float out_Y[8192][64];
extern float ref_XN[8192][64];
extern float out_XN[8192][64];
extern float ref_mean[64];
extern float out_mean[64];
extern float ref_variance[64];
extern float out_variance[64];
extern float ref_running_mean[64];
extern float out_running_mean[64];
extern float ref_running_var[64];
extern float out_running_var[64];
extern float ref_sum[64];
extern float out_sum[64];
extern float ref_sq[64];
extern float out_sq[64];
extern float ref_inv[64];
extern float out_inv[64];
extern float ref_P[256][8][64];
extern float out_P[256][8][64];
extern int ref_PI[256][8][64];
extern int out_PI[256][8][64];
void ref_forward_block(void);
void out_forward_block(void);
int main(void) {
    int bad = 0;
    for (int dataset = 0; dataset < 3; ++dataset) {
        fill(ref_I, 663552, 0, 0, 24707 + 71u * dataset, dataset);
        fill(out_I, 663552, 0, 0, 24707 + 71u * dataset, dataset);
        fill(ref_W, 36864, 0, 0, 49397 + 71u * dataset, dataset);
        fill(out_W, 36864, 0, 0, 49397 + 71u * dataset, dataset);
        fill(ref_bias, 64, 0, 0, 74087 + 71u * dataset, dataset);
        fill(out_bias, 64, 0, 0, 74087 + 71u * dataset, dataset);
        fill(ref_bn_gamma, 64, 0, 0, 98777 + 71u * dataset, dataset);
        fill(out_bn_gamma, 64, 0, 0, 98777 + 71u * dataset, dataset);
        fill(ref_bn_beta, 64, 0, 0, 123467 + 71u * dataset, dataset);
        fill(out_bn_beta, 64, 0, 0, 123467 + 71u * dataset, dataset);
        fill(ref_O, 524288, 0, 0, 148157 + 71u * dataset, dataset);
        fill(out_O, 524288, 0, 0, 148157 + 71u * dataset, dataset);
        fill(ref_R, 524288, 0, 0, 172847 + 71u * dataset, dataset);
        fill(out_R, 524288, 0, 0, 172847 + 71u * dataset, dataset);
        fill(ref_Y, 524288, 0, 0, 197537 + 71u * dataset, dataset);
        fill(out_Y, 524288, 0, 0, 197537 + 71u * dataset, dataset);
        fill(ref_XN, 524288, 0, 0, 222227 + 71u * dataset, dataset);
        fill(out_XN, 524288, 0, 0, 222227 + 71u * dataset, dataset);
        fill(ref_mean, 64, 0, 0, 246917 + 71u * dataset, dataset);
        fill(out_mean, 64, 0, 0, 246917 + 71u * dataset, dataset);
        fill(ref_variance, 64, 0, 1, 271607 + 71u * dataset, dataset);
        fill(out_variance, 64, 0, 1, 271607 + 71u * dataset, dataset);
        fill(ref_running_mean, 64, 0, 0, 296297 + 71u * dataset, dataset);
        fill(out_running_mean, 64, 0, 0, 296297 + 71u * dataset, dataset);
        fill(ref_running_var, 64, 0, 0, 320987 + 71u * dataset, dataset);
        fill(out_running_var, 64, 0, 0, 320987 + 71u * dataset, dataset);
        fill(ref_sum, 64, 0, 0, 345677 + 71u * dataset, dataset);
        fill(out_sum, 64, 0, 0, 345677 + 71u * dataset, dataset);
        fill(ref_sq, 64, 0, 0, 370367 + 71u * dataset, dataset);
        fill(out_sq, 64, 0, 0, 370367 + 71u * dataset, dataset);
        fill(ref_inv, 64, 0, 0, 395057 + 71u * dataset, dataset);
        fill(out_inv, 64, 0, 0, 395057 + 71u * dataset, dataset);
        fill(ref_P, 131072, 0, 0, 419747 + 71u * dataset, dataset);
        fill(out_P, 131072, 0, 0, 419747 + 71u * dataset, dataset);
        fill(ref_PI, 131072, 1, 0, 444437 + 71u * dataset, dataset);
        fill(out_PI, 131072, 1, 0, 444437 + 71u * dataset, dataset);
        /* Dataset 2 produces constant features over every 2x2 window. */
        if (dataset == 2) {
            memset(ref_W, 0, sizeof ref_W);
            memset(out_W, 0, sizeof out_W);
        }
        ref_forward_block();
        out_forward_block();
        if (dataset == 2)
            for (int p = 0; p < 256; ++p)
                for (int x = 0; x < 8; ++x)
                    for (int k = 0; k < 64; ++k)
                        if (out_PI[p][x][k] != 0) {
                            puts("FAIL first-maximum tie rule");
                            return 1;
                        }

        if (memcmp(ref_I, out_I, sizeof ref_I) != 0) { printf("FAIL dataset=%d array=I\n", dataset); bad = 1; }
        if (memcmp(ref_W, out_W, sizeof ref_W) != 0) { printf("FAIL dataset=%d array=W\n", dataset); bad = 1; }
        if (memcmp(ref_bias, out_bias, sizeof ref_bias) != 0) { printf("FAIL dataset=%d array=bias\n", dataset); bad = 1; }
        if (memcmp(ref_bn_gamma, out_bn_gamma, sizeof ref_bn_gamma) != 0) { printf("FAIL dataset=%d array=bn_gamma\n", dataset); bad = 1; }
        if (memcmp(ref_bn_beta, out_bn_beta, sizeof ref_bn_beta) != 0) { printf("FAIL dataset=%d array=bn_beta\n", dataset); bad = 1; }
        if (memcmp(ref_O, out_O, sizeof ref_O) != 0) { printf("FAIL dataset=%d array=O\n", dataset); bad = 1; }
        if (memcmp(ref_R, out_R, sizeof ref_R) != 0) { printf("FAIL dataset=%d array=R\n", dataset); bad = 1; }
        if (memcmp(ref_Y, out_Y, sizeof ref_Y) != 0) { printf("FAIL dataset=%d array=Y\n", dataset); bad = 1; }
        if (memcmp(ref_XN, out_XN, sizeof ref_XN) != 0) { printf("FAIL dataset=%d array=XN\n", dataset); bad = 1; }
        if (memcmp(ref_mean, out_mean, sizeof ref_mean) != 0) { printf("FAIL dataset=%d array=mean\n", dataset); bad = 1; }
        if (memcmp(ref_variance, out_variance, sizeof ref_variance) != 0) { printf("FAIL dataset=%d array=variance\n", dataset); bad = 1; }
        if (memcmp(ref_running_mean, out_running_mean, sizeof ref_running_mean) != 0) { printf("FAIL dataset=%d array=running_mean\n", dataset); bad = 1; }
        if (memcmp(ref_running_var, out_running_var, sizeof ref_running_var) != 0) { printf("FAIL dataset=%d array=running_var\n", dataset); bad = 1; }
        if (memcmp(ref_sum, out_sum, sizeof ref_sum) != 0) { printf("FAIL dataset=%d array=sum\n", dataset); bad = 1; }
        if (memcmp(ref_sq, out_sq, sizeof ref_sq) != 0) { printf("FAIL dataset=%d array=sq\n", dataset); bad = 1; }
        if (memcmp(ref_inv, out_inv, sizeof ref_inv) != 0) { printf("FAIL dataset=%d array=inv\n", dataset); bad = 1; }
        if (memcmp(ref_P, out_P, sizeof ref_P) != 0) { printf("FAIL dataset=%d array=P\n", dataset); bad = 1; }
        if (memcmp(ref_PI, out_PI, sizeof ref_PI) != 0) { printf("FAIL dataset=%d array=PI\n", dataset); bad = 1; }
    }
    if (!bad) puts("PASS bitwise on 3 datasets");
    return bad;
}
