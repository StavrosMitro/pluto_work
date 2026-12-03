/* Handwritten lowering of tiled.c. Pluto marks the zero pass for RVV. */
#include "../../memset_vec.h"
#include "../../memcpy_vec.h"
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float dO_raw[32][16][16][64];
float dO[32][18][18][64];
float W[3][3][64][64];
float dI[32][16][16][64];

void pad_dO_NHWC(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            memcpy_vectorized_f32(&dO[n][h + 1][1][0], &dO_raw[n][h][0][0], 16 * 64);
}

void dInput_NHWC(void)
{
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w) {
                size_t avl = 64;
                while (avl > 0) {
                    const size_t c = 64 - avl;
                    size_t vl;
                    asm volatile(
                        "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        : [vl] "=&r"(vl)
                        : [avl] "r"(avl), [output] "r"(&dI[n][h][w][c])
                        : "v0", "v1", "v2", "v3", "memory");
                    avl -= vl;
                }
            }

    /* Pluto leaves k innermost and emits the reduction without a vector pragma. */
    for (int t8 = 0; t8 <= 1; ++t8) {
        const int r_lo = max(0, ceild(512 * t8 - 189, 189));
        for (int n = 0; n < 32; ++n)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w)
                    for (int c = 0; c < 64; ++c) {
                        float acc = dI[n][h][w][c];
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); ++t15) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    acc += dO[n][h + r][w + s][k] * W[2 - r][2 - s][c][k];
                                }
                        dI[n][h][w][c] = acc;
                    }
    }
}
