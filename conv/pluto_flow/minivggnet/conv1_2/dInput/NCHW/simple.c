/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>
#include "../../memcpy_vec.h"
#include "../../memset_vec.h"

#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float dO_raw[32][32][32][32];
float dO[32][32][34][34];
float W[32][32][3][3];
float dI[32][32][32][32];

void pad_dO_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&dO[n][k][h + 1][1], dO_raw[n][k][h], 32);
}

void dInput_NCHW(void)
{
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 32; ++h) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t w = 32 - avl;
                    size_t vl;
                    asm volatile(
                        "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        : [vl] "=&r"(vl)
                        : [avl] "r"(avl), [output] "r"(&dI[n][c][h][w])
                        : "v0", "v1", "v2", "v3", "memory");
                    avl -= vl;
                }
            }

    for (int c_tile = 0; c_tile < 2; ++c_tile)
        for (int h_tile = 0; h_tile < 2; ++h_tile)
            for (int t6 = 0; t6 <= 1; ++t6)
                for (int t7 = 2 * t6; t7 <= 2; ++t7)
                    for (int t8 = max(6 * t6, 3 * t7 - 1); t8 <= min(6 * t6 + 6, 3 * t7 + 2); ++t8) {
                        const int k_lo = max(max(24 * t6, 12 * t7 - 1), 4 * t8 - 1);
                        const int k_hi = min(min(31, 24 * t6 + 23), 4 * t8 + 3);
                        for (int n = 0; n < 32; ++n)
                            for (int c = 16 * c_tile; c < 16 * c_tile + 16; ++c)
                                for (int h = 16 * h_tile; h < 16 * h_tile + 16; ++h) {
                                    size_t avl = 32;
                                    while (avl > 0) {
                                        const size_t w = 32 - avl;
                                        float *output = &dI[n][c][h][w];
                                        size_t vl;
                                        asm volatile(
                                            "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                                            "vle32.v v0, (%[output])"
                                            : [vl] "=&r"(vl)
                                            : [avl] "r"(avl), [output] "r"(output)
                                            : "v0", "v1", "v2", "v3", "memory");

                                        for (int k = k_lo; k <= k_hi; ++k)
                                            for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                 t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13)
                                                for (int t14 = max(24 * t8, 2 * k + 2 * t13);
                                                     t14 <= min(24 * t8 + 23, 2 * k + 2 * t13 + 2); ++t14) {
                                                    const int r = t13 - 2 * k;
                                                    const int s = t14 - 2 * k - 2 * t13;
                                                    asm volatile(
                                                        "vle32.v v4, (%[grad])\n\t"
                                                        "vfmacc.vf v0, %[weight], v4"
                                                        :: [grad] "r"(&dO[n][k][h + r][w + s]),
                                                           [weight] "f"(W[k][c][2 - r][2 - s])
                                                        : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                                                }

                                        asm volatile("vse32.v v0, (%0)" :: "r"(output) : "memory");
                                        avl -= vl;
                                    }
                                }
                    }
}
