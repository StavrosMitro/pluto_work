/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][16][16][64];

void fwd_NHWC(void)
{
    /* Pluto emits the bias initialization before the tiled MAC phase. */
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w) {
                size_t avl = 64;
                while (avl > 0) {
                    const size_t k = 64 - avl;
                    size_t vl;
                    asm volatile(
                        "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                        "vle32.v v0, (%[bias])\n\t"
                        "vse32.v v0, (%[output])"
                        : [vl] "=&r"(vl)
                        : [avl] "r"(avl), [bias] "r"(&bias[k]),
                          [output] "r"(&O[n][h][w][k])
                        : "v0", "v1", "v2", "v3", "memory");
                    avl -= vl;
                }
            }

    for (int h_tile = 0; h_tile < 2; ++h_tile)
        for (int w_tile = 0; w_tile < 2; ++w_tile)
            for (int t8 = 0; t8 <= 70; ++t8) {
                const int t12_lo = max(0, ceild(8 * t8 - 189, 189));
                const int t12_hi = min(2, floord(8 * t8 + 7, 189));
                for (int n = 0; n < 32; ++n)
                    for (int h = 8 * h_tile; h < 8 * h_tile + 8; ++h)
                        for (int w = 8 * w_tile; w < 8 * w_tile + 8; ++w) {
                            size_t avl = 64;
                            while (avl > 0) {
                                const size_t k = 64 - avl;
                                float *output = &O[n][h][w][k];
                                size_t vl;
                                asm volatile(
                                    "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                                    "vle32.v v0, (%[output])"
                                    : [vl] "=&r"(vl)
                                    : [avl] "r"(avl), [output] "r"(output)
                                    : "v0", "v1", "v2", "v3", "memory");

                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); ++t14) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const float input = I[n][h + r][w + s][c];
                                            asm volatile(
                                                "vle32.v v4, (%[weight])\n\t"
                                                "vfmacc.vf v0, %[input], v4"
                                                :: [weight] "r"(&W[r][s][c][k]), [input] "f"(input)
                                                : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                                        }

                                asm volatile("vse32.v v0, (%0)" :: "r"(output) : "memory");
                                avl -= vl;
                            }
                        }
            }
}
