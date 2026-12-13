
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
extern float ref_dO_raw[32][32][32][32];
extern float out_dO_raw[32][32][32][32];
extern float ref_dO[32][34][34][32];
extern float out_dO[32][34][34][32];
extern float ref_W[3][3][32][32];
extern float out_W[3][3][32][32];
extern float ref_dI[32][32][32][32];
extern float out_dI[32][32][32][32];
void ref_pad_dO_NHWC(void);
void out_pad_dO_NHWC(void);
void ref_dInput_NHWC(void);
void out_dInput_NHWC(void);
int main(void) {
    int bad = 0;
    for (int dataset = 0; dataset < 3; ++dataset) {
        fill(ref_dO_raw, 1048576, 0, 0, 24707 + 71u * dataset, dataset);
        fill(out_dO_raw, 1048576, 0, 0, 24707 + 71u * dataset, dataset);
        fill(ref_dO, 1183744, 0, 0, 49397 + 71u * dataset, dataset);
        fill(out_dO, 1183744, 0, 0, 49397 + 71u * dataset, dataset);
        fill(ref_W, 9216, 0, 0, 74087 + 71u * dataset, dataset);
        fill(out_W, 9216, 0, 0, 74087 + 71u * dataset, dataset);
        fill(ref_dI, 1048576, 0, 0, 98777 + 71u * dataset, dataset);
        fill(out_dI, 1048576, 0, 0, 98777 + 71u * dataset, dataset);
        ref_pad_dO_NHWC();
        out_pad_dO_NHWC();
        ref_dInput_NHWC();
        out_dInput_NHWC();
        if (memcmp(ref_dO_raw, out_dO_raw, sizeof ref_dO_raw) != 0) { printf("FAIL dataset=%d array=dO_raw\n", dataset); bad = 1; }
        if (memcmp(ref_dO, out_dO, sizeof ref_dO) != 0) { printf("FAIL dataset=%d array=dO\n", dataset); bad = 1; }
        if (memcmp(ref_W, out_W, sizeof ref_W) != 0) { printf("FAIL dataset=%d array=W\n", dataset); bad = 1; }
        if (memcmp(ref_dI, out_dI, sizeof ref_dI) != 0) { printf("FAIL dataset=%d array=dI\n", dataset); bad = 1; }
    }
    if (!bad) puts("PASS bitwise on 3 datasets");
    return bad;
}
