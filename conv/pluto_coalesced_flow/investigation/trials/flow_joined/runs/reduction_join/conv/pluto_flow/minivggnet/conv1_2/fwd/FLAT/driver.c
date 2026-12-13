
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
extern float ref_I[32][32][1158];
extern float out_I[32][32][1158];
extern float ref_W[32][32][3][3];
extern float out_W[32][32][3][3];
extern float ref_bias[32];
extern float out_bias[32];
extern float ref_O[32][32][1088];
extern float out_O[32][32][1088];
void ref_fwd_FLAT(void);
void out_fwd_FLAT(void);
int main(void) {
    int bad = 0;
    for (int dataset = 0; dataset < 3; ++dataset) {
        fill(ref_I, 1185792, 0, 0, 24707 + 71u * dataset, dataset);
        fill(out_I, 1185792, 0, 0, 24707 + 71u * dataset, dataset);
        fill(ref_W, 9216, 0, 0, 49397 + 71u * dataset, dataset);
        fill(out_W, 9216, 0, 0, 49397 + 71u * dataset, dataset);
        fill(ref_bias, 32, 0, 0, 74087 + 71u * dataset, dataset);
        fill(out_bias, 32, 0, 0, 74087 + 71u * dataset, dataset);
        fill(ref_O, 1114112, 0, 0, 98777 + 71u * dataset, dataset);
        fill(out_O, 1114112, 0, 0, 98777 + 71u * dataset, dataset);
        ref_fwd_FLAT();
        out_fwd_FLAT();
        if (memcmp(ref_I, out_I, sizeof ref_I) != 0) { printf("FAIL dataset=%d array=I\n", dataset); bad = 1; }
        if (memcmp(ref_W, out_W, sizeof ref_W) != 0) { printf("FAIL dataset=%d array=W\n", dataset); bad = 1; }
        if (memcmp(ref_bias, out_bias, sizeof ref_bias) != 0) { printf("FAIL dataset=%d array=bias\n", dataset); bad = 1; }
        if (memcmp(ref_O, out_O, sizeof ref_O) != 0) { printf("FAIL dataset=%d array=O\n", dataset); bad = 1; }
    }
    if (!bad) puts("PASS bitwise on 3 datasets");
    return bad;
}
