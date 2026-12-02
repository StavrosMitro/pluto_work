#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

void mp_pool1_nhwc_to_nchw_backward_batch32_reference(const float *, const int *, float *);
void mp_pool1_nhwc_to_nchw_backward_batch32(const float *, const int *, float *);
static float grad[NO];
static int indices[NO];
static float result[NI], reference[NI], expected[NI];

static uint32_t bits(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}

int main(void) {
    int failed = 0;
    for (int data = 0; data < 8; data++) {
        for (int i = 0; i < NO; i++) {
            uint32_t value = data == 1 ? 0x80000000u :
                             data == 2 ? 0x7fc12345u :
                             data == 3 ? 0x7f800000u :
                             data == 4 ? 0xff800000u :
                             0x3f800000u + (i % 255) * 1024;
            memcpy(grad + i, &value, 4);
            indices[i] = (i + data) % 6 - 1;
        }
        memset(result, 0x55, sizeof(result));
        memset(reference, 0xaa, sizeof(reference));
        memset(expected, 0, sizeof(expected));
        /* Independent scatter oracle, rather than the four select expressions. */
        for (int n = 0; n < 32; n++)
            for (int c = 0; c < C; c++)
                for (int y = 0; y < OH; y++)
                    for (int x = 0; x < OH; x++) {
                        size_t src = SOURCE_NHWC ? (((size_t)n * OH + y) * OH + x) * C + c :
                                                   (((size_t)n * C + c) * OH + y) * OH + x;
                        int k = indices[src];
                        if (k < 0 || k > 3)
                            continue;
                        int iy = 2 * y + k / 2, ix = 2 * x + k % 2;
                        size_t dst = DEST_NHWC ? (((size_t)n * H + iy) * H + ix) * C + c :
                                               (((size_t)n * C + c) * H + iy) * H + ix;
                        expected[dst] = grad[src];
                    }
        mp_pool1_nhwc_to_nchw_backward_batch32_reference(grad, indices, reference);
        mp_pool1_nhwc_to_nchw_backward_batch32(grad, indices, result);
        int bad = 0;
        for (int i = 0; i < NI; i++) {
            bad += bits(result[i]) != bits(expected[i]);
            bad += bits(reference[i]) != bits(expected[i]);
        }
        printf("CHECK data=%d bad=%d\n", data, bad);
        failed += bad;
    }
    printf("BACKWARD %s\n", failed ? "FAIL" : "PASS");
    return failed != 0;
}
