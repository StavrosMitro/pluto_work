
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
extern float ref_I_raw[32][32][32][32];
extern float out_I_raw[32][32][32][32];
extern float ref_dO_raw[32][32][32][32];
extern float out_dO_raw[32][32][32][32];
extern float ref_I[32][32][1158];
extern float out_I[32][32][1158];
extern float ref_dO[32][32][1088];
extern float out_dO[32][32][1088];
extern float ref_dW[32][32][3][3];
extern float out_dW[32][32][3][3];
void ref_pad_dWeights_FLAT(void);
void out_pad_dWeights_FLAT(void);
void ref_dWeights_FLAT(void);
void out_dWeights_FLAT(void);
int main(void) {
    int bad = 0;
    for (int dataset = 0; dataset < 3; ++dataset) {
        fill(ref_I_raw, 1048576, 0, 0, 24707 + 71u * dataset, dataset);
        fill(out_I_raw, 1048576, 0, 0, 24707 + 71u * dataset, dataset);
        fill(ref_dO_raw, 1048576, 0, 0, 49397 + 71u * dataset, dataset);
        fill(out_dO_raw, 1048576, 0, 0, 49397 + 71u * dataset, dataset);
        fill(ref_I, 1185792, 0, 0, 74087 + 71u * dataset, dataset);
        fill(out_I, 1185792, 0, 0, 74087 + 71u * dataset, dataset);
        fill(ref_dO, 1114112, 0, 0, 98777 + 71u * dataset, dataset);
        fill(out_dO, 1114112, 0, 0, 98777 + 71u * dataset, dataset);
        fill(ref_dW, 9216, 0, 0, 123467 + 71u * dataset, dataset);
        fill(out_dW, 9216, 0, 0, 123467 + 71u * dataset, dataset);
        ref_pad_dWeights_FLAT();
        out_pad_dWeights_FLAT();
        ref_dWeights_FLAT();
        out_dWeights_FLAT();
        if (memcmp(ref_I_raw, out_I_raw, sizeof ref_I_raw) != 0) { printf("FAIL dataset=%d array=I_raw\n", dataset); bad = 1; }
        if (memcmp(ref_dO_raw, out_dO_raw, sizeof ref_dO_raw) != 0) { printf("FAIL dataset=%d array=dO_raw\n", dataset); bad = 1; }
        if (memcmp(ref_I, out_I, sizeof ref_I) != 0) { printf("FAIL dataset=%d array=I\n", dataset); bad = 1; }
        if (memcmp(ref_dO, out_dO, sizeof ref_dO) != 0) { printf("FAIL dataset=%d array=dO\n", dataset); bad = 1; }
        if (memcmp(ref_dW, out_dW, sizeof ref_dW) != 0) { printf("FAIL dataset=%d array=dW\n", dataset); bad = 1; }
    }
    if (!bad) puts("PASS bitwise on 3 datasets");
    return bad;
}
