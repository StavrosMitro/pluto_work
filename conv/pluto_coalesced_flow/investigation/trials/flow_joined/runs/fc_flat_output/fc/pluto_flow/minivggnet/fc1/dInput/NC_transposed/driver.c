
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
extern float ref_dI_T[4096][32];
extern float out_dI_T[131072];
extern float ref_dO_T[512][32];
extern float out_dO_T[512][32];
extern float ref_W[4096][512];
extern float out_W[4096][512];
void ref_kernel(void);
void out_kernel(void);
int main(void) {
    int bad = 0;
    for (int dataset = 0; dataset < 3; ++dataset) {
        fill(ref_dI_T, 131072, 0, 0, 24707 + 71u * dataset, dataset);
        fill(out_dI_T, 131072, 0, 0, 24707 + 71u * dataset, dataset);
        fill(ref_dO_T, 16384, 0, 0, 49397 + 71u * dataset, dataset);
        fill(out_dO_T, 16384, 0, 0, 49397 + 71u * dataset, dataset);
        fill(ref_W, 2097152, 0, 0, 74087 + 71u * dataset, dataset);
        fill(out_W, 2097152, 0, 0, 74087 + 71u * dataset, dataset);
        ref_kernel();
        out_kernel();
        if (memcmp(ref_dI_T, out_dI_T, sizeof ref_dI_T) != 0) { printf("FAIL dataset=%d array=dI_T\n", dataset); bad = 1; }
        if (memcmp(ref_dO_T, out_dO_T, sizeof ref_dO_T) != 0) { printf("FAIL dataset=%d array=dO_T\n", dataset); bad = 1; }
        if (memcmp(ref_W, out_W, sizeof ref_W) != 0) { printf("FAIL dataset=%d array=W\n", dataset); bad = 1; }
    }
    if (!bad) puts("PASS bitwise on 3 datasets");
    return bad;
}
